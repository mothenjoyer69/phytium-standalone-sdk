/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-09-16 10:52:18
 * @LastEditTime: 2021-09-24 13:56:59
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#include <string.h>
#include "ft_assert.h"
#include "parameters.h"
#include "sdio_app.h"
#include "f_sdio_hw.h"
#include "include/sdmmc_defs.h"
#include "include/sdmmc_cmd.h"

#define SDMMC_DMA_DESC_CNT      4
#define SDMMC_DMA_MAX_BUF_LEN   4096
static const char* TAG = "sdio_trans";

typedef enum {
    SDMMC_IDLE,
    SDMMC_SENDING_CMD,
    SDMMC_SENDING_DATA,
    SDMMC_BUSY,
} sdmmc_req_state_t;

typedef struct {
    uint8_t* ptr;
    size_t size_remaining;
    size_t next_desc;
    size_t desc_remaining;
} sdmmc_transfer_state_t;

typedef FSdioIdmaDesc sdmmc_desc_t;
static sdmmc_desc_t s_dma_desc[SDMMC_DMA_DESC_CNT];
static sdmmc_transfer_state_t s_cur_transfer = { 0 };

extern  sdmmc_host_t *sdio_host_get_ctrl();
extern  FSdioCtrl *sdio_drv_get_ctrl();
extern  bool s_is_app_cmd;

sdmmc_err_t sdmmc_host_wait_for_event(sdmmc_event_t *out_event)
{
    FSdioCtrl *ctrl_p = sdio_drv_get_ctrl();

    if (!out_event) {
        return SDMMC_ERR_INVALID_ARG;
    }
    
    do
    {
        /* block waiting for event to occurs */
    } while (SDMMC_NO_EVENT_OCCURS == s_wait_evt.wait_status);
    
    *out_event = s_wait_evt.evt_status;
    return SDMMC_OK;
}

static sdmmc_err_t handle_idle_state_events(u32 tick_cnt)
{
    /* Handle any events which have happened in between transfers.
     * Under current assumptions (no SDIO support) only card detect events
     * can happen in the idle state.
     */
    sdmmc_event_t evt;
    while (sdmmc_host_wait_for_event(&evt) == SDMMC_OK) {
        if (evt.sdmmc_status & FSDIO_INT_CD_BIT) {
            SDMMC_LOGV(TAG, "card detect event");
            evt.sdmmc_status &= ~FSDIO_INT_CD_BIT;
        }
        if (evt.sdmmc_status != 0 || evt.dma_status != 0) {
            SDMMC_LOGE(TAG, "handle_idle_state_events unhandled: %08x %08x",
                       evt.sdmmc_status, evt.dma_status);
        }

        if (!--tick_cnt)
            break;
    }
    return SDMMC_OK;        
}

static bool cmd_needs_auto_stop(const sdmmc_command_t* cmd)
{
    /* SDMMC host needs an "auto stop" flag for the following commands: */
    return cmd->datalen > 0 &&
           (cmd->opcode == MMC_WRITE_BLOCK_MULTIPLE ||
            cmd->opcode == MMC_READ_BLOCK_MULTIPLE ||
            cmd->opcode == MMC_WRITE_DAT_UNTIL_STOP ||
            cmd->opcode == MMC_READ_DAT_UNTIL_STOP);
}

static u32 make_hw_cmd(sdmmc_command_t* cmd)
{
    FT_ASSERTNONERETURN(cmd);
    u32 raw_cmd = 0;
    
    /* append cmd opcode */
    raw_cmd |= FSDIO_CMD_INDX(cmd->opcode);

    if (cmd->opcode == MMC_STOP_TRANSMISSION) 
    {
        raw_cmd |= FSDIO_CMD_STOP_ABORT; /* stop abort cmd */
    }
    else if (cmd->opcode == MMC_GO_IDLE_STATE) 
    {
        raw_cmd |= FSDIO_CMD_INIT;
    }
    /*else 
    {
        raw_cmd |= FSDIO_CMD_PRV_DAT_WAIT;
    }*/

    if (cmd->opcode == MMC_GO_IDLE_STATE) 
    {
        raw_cmd |= FSDIO_CMD_INIT; /* send initialization ，等待80cyc 初始时钟序列完成 */
    }
    
    if (cmd->flags & SCF_RSP_PRESENT) 
    {
        raw_cmd |= FSDIO_CMD_DAT_EXP;

        if (cmd->flags & SCF_RSP_136) 
        {
            raw_cmd |= FSDIO_CMD_RESP_LONG;
        }
    }
    
    if (cmd->flags & SCF_RSP_CRC) 
    {
        raw_cmd |= FSDIO_CMD_RESP_CRC;
    }

    raw_cmd |= FSDIO_CMD_USE_HOLD_REG;

    if (cmd->data) 
    {
        raw_cmd |= FSDIO_CMD_DAT_EXP;

        if ((cmd->flags & SCF_CMD_READ) == 0)
        {
            raw_cmd |= FSDIO_CMD_DAT_WR; /* write */
        }

        assert(cmd->datalen % cmd->blklen == 0);
        if (cmd_needs_auto_stop(cmd))
            raw_cmd |= FSDIO_CMD_SEND_AUTO_STOP;
    }

    SDMMC_LOGV(TAG, "%s: opcode=%d, rexp=%d, crc=%d, auto_stop=%d", __func__,
               FSDIO_CMD_INDX_MASK & raw_cmd, 
               (FSDIO_CMD_DAT_EXP == FSDIO_CMD_DAT_EXP & raw_cmd), 
               (FSDIO_CMD_RESP_CRC == FSDIO_CMD_RESP_CRC & raw_cmd),
               (FSDIO_CMD_SEND_AUTO_STOP == FSDIO_CMD_SEND_AUTO_STOP & raw_cmd));

    return raw_cmd;
}

static void fill_dma_descriptors(size_t num_desc)
{
    for (size_t i = 0; i < num_desc; ++i)
    {
        if (s_cur_transfer.size_remaining == 0)
            return;

        const size_t next = s_cur_transfer.next_desc;
        sdmmc_desc_t* desc = &s_dma_desc[next];
        assert(!(desc->attribute & FSDIO_IDMAC_DES0_OWN));

        size_t size_to_fill = (s_cur_transfer.size_remaining < SDMMC_DMA_MAX_BUF_LEN) ?
                               s_cur_transfer.size_remaining : SDMMC_DMA_MAX_BUF_LEN; 

        bool last = size_to_fill == s_cur_transfer.size_remaining;

        desc->attribute |= last ? FSDIO_IDMAC_DES0_LD :0;
        desc->attribute |= FSDIO_IDMAC_DES0_CH;
        desc->attribute |= FSDIO_IDMAC_DES0_OWN;
        desc->addr_lo = LOWER_32_BITS((uintptr)(s_cur_transfer.ptr));
        desc->addr_hi = UPPER_32_BITS((uintptr)(s_cur_transfer.ptr));
        desc->desc_lo = last ? 0 : LOWER_32_BITS((uintptr)(&s_dma_desc[(next + 1) % SDMMC_DMA_DESC_CNT]));
        desc->desc_hi = last ? 0 : UPPER_32_BITS((uintptr)(&s_dma_desc[(next + 1) % SDMMC_DMA_DESC_CNT]));
    
        assert(size_to_fill < 4 || size_to_fill % 4 == 0);
        desc->len = FSDIO_IDMAC_DES2_BUF1_SIZE((size_to_fill + 3) & (~3));

        s_cur_transfer.size_remaining -= size_to_fill;
        s_cur_transfer.ptr += size_to_fill;
        s_cur_transfer.next_desc = (s_cur_transfer.next_desc + 1) % SDMMC_DMA_DESC_CNT;
        SDMMC_LOGV(TAG, "fill %d desc=%d rem=%d next=%d last=%d sz=%d",
                    num_desc, next, s_cur_transfer.size_remaining,
                    s_cur_transfer.next_desc, 
                    desc->attribute & FSDIO_IDMAC_DES0_LD, 
                    FSDIO_IDMAC_DES2_BUF1_MASK & desc->len);        
    }

    return;
}

static void sdmmc_host_dma_resume(void)
{
    
}

static void sdmmc_host_dma_prepare(sdmmc_desc_t* desc, size_t block_size, size_t data_size)
{
    FSdioCtrl * ctrl_p = sdio_drv_get_ctrl();

    /* set size of data */
    FSDIO_WRITE_REG(ctrl_p, FSDIO_REG_BYTCNT_OFFSET, data_size);
    FSDIO_WRITE_REG(ctrl_p, FSDIO_REG_BLKSIZ_OFFSET, block_size);

    /* set DMA descriptor pointer */
    /* write desc list start addr lower 32 bit and upper 32 bits */
    FSDIO_WRITE_REG(ctrl_p, FSDIO_REG_DESC_LIST_ADDRL_OFFSET, LOWER_32_BITS((uintptr)desc));
    FSDIO_WRITE_REG(ctrl_p, FSDIO_REG_DESC_LIST_ADDRH_OFFSET, UPPER_32_BITS((uintptr)desc));


    // Enable everything needed to use DMA
    FSDIO_SET_BITS(ctrl_p, FSDIO_REG_CNTRL_OFFSET, FSDIO_CNTRL_DMA_ENABLE | FSDIO_CNTRL_USE_INTERNAL_DMAC |
                                                   FSDIO_CNTRL_INT_ENABLE);    
    FSDIO_SET_BITS(ctrl_p, FSDIO_REG_BUS_MODE_OFFSET, FSDIO_BUS_MODE_DE | FSDIO_BUS_MODE_FB);

    sdmmc_host_dma_resume();
}

static void sdmmc_host_dma_stop(void)
{
    FSdioCtrl * ctrl_p = sdio_drv_get_ctrl();

    FSDIO_CLR_BITS(ctrl_p, FSDIO_REG_CNTRL_OFFSET, FSDIO_CNTRL_USE_INTERNAL_DMAC);
    FSDIO_CLR_BITS(ctrl_p, FSDIO_REG_BUS_MODE_OFFSET, FSDIO_BUS_MODE_DE | FSDIO_BUS_MODE_FB);

    FSdioCtrlReset(ctrl_p, FSDIO_CNTRL_DMA_RESET);
}

static sdmmc_err_t sdmmc_host_start_command(int slot, u32 hw_cmd, sdmmc_command_t* cmdinfo)
{
    FT_ASSERTNONERETURN((cmdinfo) && (slot >= 0) && (slot < FSDIO_HOST_INSTANCE_NUM));
    FSdioCtrl *ctrl_p    = sdio_drv_get_ctrl();

    /* check if card exist */
    if (FALSE == FSdioCardExists(ctrl_p))
    {
        SDMMC_LOGE(TAG, "card not found");
        return SDMMC_ERR_NOT_FOUND;
    }

    /* check cmd state */
    if ((hw_cmd | FSDIO_CMD_DAT_EXP) && (hw_cmd | FSDIO_CMD_DAT_WR) && 
        (FSdioCardWriteProtected(ctrl_p)))
    {
        return SDMMC_ERR_INVALID_STATE;
    }

    if(FSDIO_SUCCESS != FSdioSendPrivateCmd(ctrl_p, hw_cmd, cmdinfo->arg))
    {
        return SDMMC_ERR_SEND_CMD_FAILED;
    }

    return SDMMC_OK;    
}

static inline bool mask_check_and_clear(uint32_t* state, uint32_t mask) 
{
    bool ret = ((*state) & mask) != 0;
    *state &= ~mask;
    return ret;
}

static void process_command_response(uint32_t status, sdmmc_command_t* cmd)
{
    FSdioCtrl *ctrl_p    = sdio_drv_get_ctrl();

    if (cmd->flags & SCF_RSP_PRESENT) {
        if (cmd->flags & SCF_RSP_136) {
            cmd->response[0] = FSDIO_READ_REG(ctrl_p, FSDIO_REG_RESP0_OFFSET);
            cmd->response[1] = FSDIO_READ_REG(ctrl_p, FSDIO_REG_RESP1_OFFSET);
            cmd->response[2] = FSDIO_READ_REG(ctrl_p, FSDIO_REG_RESP2_OFFSET);
            cmd->response[3] = FSDIO_READ_REG(ctrl_p, FSDIO_REG_RESP3_OFFSET); 
        } else {
            cmd->response[0] = FSDIO_READ_REG(ctrl_p, FSDIO_REG_RESP0_OFFSET);
            cmd->response[1] = 0;
            cmd->response[2] = 0;
            cmd->response[3] = 0;
        }
    }
    sdmmc_err_t err = SDMMC_OK;
    /* 处理错误中断 */
    if (status & FSDIO_INT_RTO_BIT) {
        // response timeout is only possible when response is expected
        assert(cmd->flags & SCF_RSP_PRESENT);
        err = SDMMC_ERR_TIMEOUT;
    } else if ((cmd->flags & SCF_RSP_CRC) && (status & FSDIO_INT_RCRC_BIT)) {
        err = SDMMC_ERR_INVALID_CRC;
    } else if (status & FSDIO_INT_RE_BIT) {
        err = SDMMC_ERR_INVALID_RESPONSE;
    }
    if (err != SDMMC_OK) {
        cmd->error = err;
        if (cmd->data) {
            sdmmc_host_dma_stop();
        }
        SDMMC_LOGD(TAG, "%s: error 0x%x  (status=%08x)", __func__, err, status);
    }
}

static size_t get_free_descriptors_count(void)
{
    const size_t next = s_cur_transfer.next_desc;
    size_t count = 0;
    /* Starting with the current DMA descriptor, count the number of
     * descriptors which have 'owned_by_idmac' set to 0. These are the
     * descriptors already processed by the DMA engine.
     */
    for (size_t i = 0; i < SDMMC_DMA_DESC_CNT; ++i) {
        sdmmc_desc_t* desc = &s_dma_desc[(next + i) % SDMMC_DMA_DESC_CNT];
        if (desc->attribute & FSDIO_IDMAC_DES0_OWN) {
            break;
        }
        ++count;
        if ((desc->desc_hi == 0) && (desc->desc_lo == 0)) {
            /* final descriptor in the chain */
            break;
        }
    }
    return count;    
}

static void process_data_status(uint32_t status, sdmmc_command_t* cmd)
{
    if (status & FSDIO_INT_DATA_ERR) {
        if (status & FSDIO_INT_DRTO_BIT) {
            cmd->error = SDMMC_ERR_TIMEOUT;
        } else if (status & FSDIO_INT_DCRC_BIT) {
            cmd->error = SDMMC_ERR_INVALID_CRC;
        } else if ((status & FSDIO_INT_EBE_BIT) &&
                (cmd->flags & SCF_CMD_READ) == 0) {
            cmd->error = SDMMC_ERR_TIMEOUT;
        } else {
            cmd->error = SDMMC_FAIL;
        }

        FSdioCtrlReset(sdio_drv_get_ctrl(), FSDIO_CNTRL_FIFO_RESET);
    }
    if (cmd->error != 0) {
        if (cmd->data) {
            sdmmc_host_dma_stop();
        }
        SDMMC_LOGD(TAG, "%s: error 0x%x (status=%08x)", __func__, cmd->error, status);
    }
}

static sdmmc_err_t process_events(sdmmc_event_t evt, sdmmc_command_t* cmd,
        sdmmc_req_state_t* pstate, sdmmc_event_t* unhandled_events)
{
    const char* const s_state_names[] __attribute__((unused)) = {
        "IDLE",
        "SENDING_CMD",
        "SENDIND_DATA",
        "BUSY"
    };
    sdmmc_event_t orig_evt = evt;
    SDMMC_LOGI(TAG, "%s: state=%s evt=%x dma=%x", __func__, s_state_names[*pstate],
                    evt.sdmmc_status, evt.dma_status);
    sdmmc_req_state_t next_state = *pstate;
    sdmmc_req_state_t state = (sdmmc_req_state_t) -1;
    while (next_state != state) {
        state = next_state;
        switch (state) {
        case SDMMC_IDLE:

            break;
        case SDMMC_SENDING_CMD:
            if (mask_check_and_clear(&evt.sdmmc_status, FSDIO_INT_ERR)){
                process_command_response(orig_evt.sdmmc_status, cmd);
                break;
            }

            if (mask_check_and_clear(&evt.sdmmc_status, FSDIO_INT_CMD_BIT)) {
                process_command_response(orig_evt.sdmmc_status, cmd);
                if (cmd->error != SDMMC_OK) {
                    next_state = SDMMC_IDLE; /* 完成处理进入idle状态 */
                    break;
                }

                if (cmd->data == NULL) {
                    next_state = SDMMC_IDLE;
                } else {
                    next_state = SDMMC_SENDING_DATA; /* 接下来发送数据 */
                }
            }
            break;
        case SDMMC_SENDING_DATA:
            if (mask_check_and_clear(&evt.sdmmc_status, FSDIO_INT_DATA_ERR)) {
                process_data_status(orig_evt.sdmmc_status, cmd);
                sdmmc_host_dma_stop();
            }

            if (mask_check_and_clear(&evt.dma_status, FSDIO_DMAC_DONE_MASK)) {
                s_cur_transfer.desc_remaining--;
                if (s_cur_transfer.size_remaining) {
                    int desc_to_fill = get_free_descriptors_count();
                    fill_dma_descriptors(desc_to_fill);
                    sdmmc_host_dma_resume();
                }
                if (s_cur_transfer.desc_remaining == 0) {
                    next_state = SDMMC_BUSY;
                }                
            }
            if (orig_evt.sdmmc_status & (FSDIO_INT_SBE_BCI_BIT | FSDIO_INT_DTO_BIT)) {
                // On start bit error, DATA_DONE interrupt will not be generated
                next_state = SDMMC_IDLE;
                break;
            }        
            break;
        case SDMMC_BUSY:
            if (!mask_check_and_clear(&evt.sdmmc_status, FSDIO_INT_DTO_BIT)) {
                break;
            }
            process_data_status(orig_evt.sdmmc_status, cmd);
            next_state = SDMMC_IDLE;
            break;
        }
        SDMMC_LOGV(TAG, "%s state=%s next_state=%s", __func__, s_state_names[state], s_state_names[next_state]);
    }

    *pstate = state;
    *unhandled_events = evt;
    return SDMMC_OK;    
}

static sdmmc_err_t handle_event(sdmmc_command_t* cmd, sdmmc_req_state_t* state,
                                sdmmc_event_t* unhandled_events)
{
    sdmmc_event_t event;
    sdmmc_err_t err = sdmmc_host_wait_for_event(&event);

    if (err != SDMMC_OK){
        SDMMC_LOGE(TAG, "sdmmc_host_wait_for_event returned 0x%x", err);
        if (err == SDMMC_ERR_TIMEOUT) {
            sdmmc_host_dma_stop();
        }
        return err;
    }

    SDMMC_LOGI(TAG, "sdmmc_handle_event: event %08x %08x, unhandled %08x %08x",
                event.sdmmc_status, event.dma_status,
                unhandled_events->sdmmc_status, unhandled_events->dma_status);            
    
    event.sdmmc_status |= unhandled_events->sdmmc_status;
    event.dma_status |= unhandled_events->dma_status;

    process_events(event, cmd, state, unhandled_events);
    SDMMC_LOGI(TAG, "sdmmc_handle_event: events unhandled: %08x %08x", 
                     unhandled_events->sdmmc_status, unhandled_events->dma_status);

    s_wait_evt.wait_status = SDMMC_NO_EVENT_OCCURS;
    return SDMMC_OK;
}

static inline bool sdmmc_host_card_busy(void)
{
    FSdioCtrl *ctrl_p = sdio_drv_get_ctrl();
    return (FSDIO_STATUS_CARD_BUSY == FSDIO_STATUS_CARD_BUSY & FSDIO_READ_REG(ctrl_p, FSDIO_REG_STATUS_OFFSET));
}

static bool wait_for_busy_cleared(int timeout_ms)
{
    if (timeout_ms == 0) {
        return !sdmmc_host_card_busy();
    }

    /* It would have been nice to do this without polling, however the peripheral
     * can only generate Busy Clear Interrupt for data write commands, and waiting
     * for busy clear is mostly needed for other commands such as MMC_SWITCH.
     */
    int timeout_ticks = FSDIO_TIMEOUT;
    while (timeout_ticks-- > 0) {
        if (!sdmmc_host_card_busy()) {
            return true;
        }
        vTaskDelay(1);
    }
    return false;
}

sdmmc_err_t sdio_host_do_transaction(int slot, sdmmc_command_t* cmdinfo)
{
    sdmmc_err_t ret;

    SDMMC_LOGI(TAG, "enter transaction");

    /* dispose of any events which happened asynchronously */
    /*ret = handle_idle_state_events(10);
    if (SDMMC_OK != ret)
        return ret;*/

    /* convert cmdinfo to hardware register value */
    u32 hw_cmd = make_hw_cmd(cmdinfo);

    if (cmdinfo->data){
        /* Length should be either <4 or >=4 and =0 (mod 4). */
        if (cmdinfo->datalen >= 4 && cmdinfo->datalen % 4 != 0) {
            SDMMC_LOGD(TAG, "%s: invalid size: total=%d",
                    __func__, cmdinfo->datalen);
            ret = SDMMC_ERR_INVALID_SIZE;
            goto out;
        }

        if ((intptr_t) cmdinfo->data % 4 != 0 ||
            !SDMMC_PTR_DMA_CAP(cmdinfo->data)) {
            SDMMC_LOGD(TAG, "%s: buffer %p can not be used for DMA", __func__, cmdinfo->data);
            ret = SDMMC_ERR_INVALID_ARG;
            goto out;
        }

        SDMMC_LOGI(TAG, "trans data len %d", cmdinfo->datalen);

        /* this clears "owned by IDMAC" bits */
        memset(s_dma_desc, 0, sizeof(s_dma_desc));

        /* initialize first descriptor */
        s_dma_desc[0].attribute |= FSDIO_IDMAC_DES0_FD;

        /* save transfer info */
        s_cur_transfer.ptr = (uint8_t*) cmdinfo->data;
        s_cur_transfer.size_remaining = cmdinfo->datalen;
        s_cur_transfer.next_desc = 0;
        s_cur_transfer.desc_remaining = (cmdinfo->datalen + SDMMC_DMA_MAX_BUF_LEN - 1) / SDMMC_DMA_MAX_BUF_LEN;

        /* prepare descriptors */
        fill_dma_descriptors(SDMMC_DMA_DESC_CNT);

        /* write transfer info into hardware */
        sdmmc_host_dma_prepare(&s_dma_desc[0], cmdinfo->blklen, cmdinfo->datalen);
    }

    SDMMC_LOGI(TAG, "send cmd %d", cmdinfo->opcode);

    /* write command into hardware, this also sends the command to the card */
    ret = sdmmc_host_start_command(slot, hw_cmd, cmdinfo);
    if (ret != SDMMC_OK) {
        goto out;
    }

    SDMMC_LOGI(TAG, "process event");

    /* process events until transfer is complete */
    cmdinfo->error = SDMMC_OK;
    sdmmc_req_state_t state = SDMMC_SENDING_CMD;
    sdmmc_event_t unhandled_events = { 0 };    
    while (state != SDMMC_IDLE) {
        ret = handle_event(cmdinfo, &state, &unhandled_events);
        if (ret != SDMMC_OK) {
            break;
        }
    }

    if (ret == SDMMC_OK && (cmdinfo->flags & SCF_WAIT_BUSY)) {
        if (!wait_for_busy_cleared(cmdinfo->timeout_ms)) {
            ret = SDMMC_ERR_TIMEOUT;
        }
    }

    s_is_app_cmd = (ret == SDMMC_OK && cmdinfo->opcode == MMC_APP_CMD);

out:
    SDMMC_LOGI(TAG, "exit transaction");
    return ret;
}

sdmmc_err_t sdio_host_read_sectors(sdmmc_host_t *host_p, u32 start_sector, u32 sector_num, u8 *buf_p)
{
    FT_ASSERTZERONUM(host_p && host_p->card && buf_p);
    sdmmc_err_t ret = SDMMC_OK;
    sdmmc_card_t *card_p = (sdmmc_card_t *)host_p->card;
    u32 blks = sector_num;
    u32 blk_idx = start_sector;
    const u8 *blk_buf_p;
    u32 cnt;

    blk_buf_p = buf_p;
    while (blks > 0)
    {
        cnt = (blks > SDMMC_DMA_DESC_CNT) ? SDMMC_DMA_DESC_CNT : blks;
        ret = sdmmc_read_sectors(card_p, buf_p, blk_idx, cnt);
        if (SDMMC_OK != ret)
            break;

        blks        -= cnt;
        blk_idx     += cnt;
        blk_buf_p   += cnt * FSDIO_DEF_BLK_SIZE;
    }    

    return ret;    
}

sdmmc_err_t sdio_host_write_sectors(sdmmc_host_t *host_p, u32 start_sector, u32 sector_num, const u8 *buf_p)
{
    FT_ASSERTZERONUM(host_p && host_p->card && buf_p);
    sdmmc_err_t ret = SDMMC_OK;
    sdmmc_card_t *card_p = (sdmmc_card_t *)host_p->card;
    u32 blks = sector_num;
    u32 blk_idx = start_sector;
    const u8 *blk_buf_p;
    u32 cnt;

    blk_buf_p = buf_p;
    while (blks > 0)   
    {
        cnt = (blks > SDMMC_DMA_DESC_CNT) ? SDMMC_DMA_DESC_CNT : blks;
        ret = sdmmc_write_sectors(card_p, buf_p, blk_idx, cnt);
        if (SDMMC_OK != ret)
            break;

        blks        -= cnt;
        blk_idx     += cnt;
        blk_buf_p   += cnt * FSDIO_DEF_BLK_SIZE;
    }

    return ret;    
}
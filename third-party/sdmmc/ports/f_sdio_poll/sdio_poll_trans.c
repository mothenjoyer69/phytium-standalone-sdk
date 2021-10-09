/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-09-24 14:57:56
 * @LastEditTime: 2021-09-26 09:18:27
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#include <string.h>
#include "ft_assert.h"
#include "parameters.h"
#include "cache.h"
#include "sdio_poll_app.h"
#include "f_sdio_hw.h"
#include "include/sdmmc_defs.h"
#include "include/sdmmc_cmd.h"

typedef FSdioIdmaDesc sdmmc_desc_t;

extern  sdmmc_host_t *sdio_host_get_ctrl();
extern  FSdioCtrl *sdio_drv_get_ctrl();

static const char* TAG = "sdio_poll_trans";
static sdmmc_desc_t s_dma_desc[SDIO_MAX_BLK_TRANS];

/* sdmmc data trans buf, need to align with 32 */
u8 sdio_align_buf[SDIO_BUF_MAX_SIZE] __attribute__((aligned(4096))) = {0};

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

static sdmmc_err_t sdio_host_set_command(u32 hw_cmd, sdmmc_command_t* cmdinfo)
{
    FT_ASSERTNONERETURN(cmdinfo);
    FSdioCtrl *ctrl_p  = sdio_drv_get_ctrl();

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

static void sdio_host_send_adtc_command(sdmmc_command_t* cmdinfo)
{
    u32 raw_cmd;

    raw_cmd = make_hw_cmd(cmdinfo);
    if (SDMMC_OK != sdio_host_set_command(raw_cmd, cmdinfo))
        SDMMC_LOGE(TAG, "send command failed");

    return;
}

static sdmmc_err_t sdio_host_wait_cmd_end(sdmmc_command_t* cmdinfo)
{
    FT_ASSERTZERONUM(cmdinfo);
    FSdioCtrl *ctrl_p = sdio_drv_get_ctrl();
    int retries = 0;

    u32 status_mask = FSDIO_INT_CMD_BIT | FSDIO_INT_ERR; /* 等待命令完成或者发生错误 */
    u32 status;

    do
    {
        status = FSDIO_INT_ALL & FSDIO_READ_REG(ctrl_p, FSDIO_REG_RAW_INTS_OFFSET);
        SDMMC_LOGI(TAG, "status :0x%x", status);
        vTaskDelay(10);
    } while ((!status) && (FSDIO_TIMEOUT > retries++));

    if (status & FSDIO_INT_ERR)
    {
        SDMMC_LOGI(TAG, "wait cmd failed !!!");
        return SDMMC_FAIL;
    }
    else if (FSDIO_TIMEOUT <= retries)
    {
        SDMMC_LOGE(TAG, "wait cmd %d timeout!!!", cmdinfo->opcode);
        return SDMMC_ERR_TIMEOUT;
    }

    if (cmdinfo->flags & SCF_RSP_PRESENT) 
    {
        if (cmdinfo->flags & SCF_RSP_136) 
        {
            cmdinfo->response[0] = FSDIO_READ_REG(ctrl_p, FSDIO_REG_RESP0_OFFSET);
            cmdinfo->response[1] = FSDIO_READ_REG(ctrl_p, FSDIO_REG_RESP1_OFFSET);
            cmdinfo->response[2] = FSDIO_READ_REG(ctrl_p, FSDIO_REG_RESP2_OFFSET);
            cmdinfo->response[3] = FSDIO_READ_REG(ctrl_p, FSDIO_REG_RESP3_OFFSET); 
        } 
        else 
        {
            cmdinfo->response[0] = FSDIO_READ_REG(ctrl_p, FSDIO_REG_RESP0_OFFSET);
            cmdinfo->response[1] = 0;
            cmdinfo->response[2] = 0;
            cmdinfo->response[3] = 0;
        }
    }

    SDMMC_LOGI(TAG, "get cmd resp: 0x%x:0x%x:0x%x:0x%x", 
                 cmdinfo->response[0],
                 cmdinfo->response[1],
                 cmdinfo->response[2],
                 cmdinfo->response[3]);

    return SDMMC_OK;
}

static sdmmc_err_t sdio_host_wait_data_transfer_end(sdmmc_command_t* cmdinfo)
{
    u32 status_mask = FSDIO_INT_DTO_BIT | FSDIO_INT_DATA_ERR; /* 等待数据传输完成或者发生错误 */
    u32 dma_status_mask = FSDIO_DMAC_DONE_MASK;
    u32 status;
    u32 dma_status = FSDIO_DMAC_STATUS_DONE | FSDIO_DMAC_STATUS_ERR;
    FSdioCtrl *ctrl_p = sdio_drv_get_ctrl();
    int retries = 0;
    const boolean read = SCF_CMD_READ & cmdinfo->flags;

    /* wait data transfer status */
    do
    {
        status = FSDIO_INT_ALL & FSDIO_READ_REG(ctrl_p, FSDIO_REG_RAW_INTS_OFFSET);
    } while ((!status) && (FSDIO_TIMEOUT > retries++));

    if (status & FSDIO_INT_DATA_ERR)
    {
        SDMMC_LOGI(TAG, "wait data transfer cmd failed !!!");
        return SDMMC_FAIL;
    }
    else if (FSDIO_TIMEOUT <= retries)
    {
        SDMMC_LOGE(TAG, "wait data transfer %d timeout!!!", cmdinfo->opcode);
        return SDMMC_ERR_TIMEOUT;
    }
    
    /* wait DMA status */
    retries = 0;
    do
    {
        status = FSDIO_DMAC_STATUS_ALL & FSDIO_READ_REG(ctrl_p, FSDIO_REG_DMAC_STATUS_OFFSET);
    } while ((!status) && (FSDIO_TIMEOUT > retries++));

    if (status & FSDIO_DMAC_STATUS_ERR)
    {
        SDMMC_LOGI(TAG, "wait transfer DMA failed !!!");
        return SDMMC_FAIL;
    }
    else if (FSDIO_TIMEOUT <= retries)
    {
        SDMMC_LOGE(TAG, "wait data transfer %d timeout!!!", cmdinfo->opcode);
        return SDMMC_ERR_TIMEOUT;
    }

    return SDMMC_OK;     
}

static sdmmc_err_t sdio_host_start_data(sdmmc_command_t* cmdinfo)
{
    sdmmc_err_t ret = SDMMC_OK;
    sdmmc_host_t *host_p = sdio_host_get_ctrl();
    FSdioCtrl *ctrl_p = sdio_drv_get_ctrl();
    const boolean read = SCF_CMD_READ & cmdinfo->flags;
    intptr card_addr;
    u32 blk_cnt;

    if (cmdinfo->datalen >= 4 && cmdinfo->datalen % 4 != 0)
    {
        SDMMC_LOGD(TAG, "%s: invalid size: total=%d", __func__, cmdinfo->datalen);
        ret = SDMMC_ERR_INVALID_SIZE;
        return ret;
    }

    if ((intptr) cmdinfo->data % 4 != 0 || !SDMMC_PTR_DMA_CAP(cmdinfo->data)) {
        SDMMC_LOGD(TAG, "%s: buffer %p can not be used for DMA", __func__, cmdinfo->data);
        ret = SDMMC_ERR_INVALID_ARG;
        return ret;
    }

    /* use aligned buf to handler transfer */
    memset(sdio_align_buf, 0, SDIO_BUF_MAX_SIZE);
    memcpy(sdio_align_buf, cmdinfo->data, cmdinfo->datalen); 

    card_addr = cmdinfo->arg;
    blk_cnt = cmdinfo->datalen / FSDIO_DEF_BLK_SIZE;
    if (cmdinfo->datalen % FSDIO_DEF_BLK_SIZE)
        blk_cnt++;

    SDMMC_LOGI(TAG, "card addr: 0x%x, blk cnt: %d, is read: %s",
               card_addr, blk_cnt, read ? "true" : "false");

    if (read)  
    {
        /* send adtc cmd */
        if ((cmdinfo->flags & SCF_CMD_ADTC) && (FSDIO_DEF_BLK_SIZE > cmdinfo->blklen) )
        {
            sdio_host_send_adtc_command(cmdinfo);
            vTaskDelay(10);
        }

        /* this clears "owned by IDMAC" bits */
        memset(s_dma_desc, 0, sizeof(s_dma_desc));

        /* write descriptor, support one desc */
        FSdioWriteIdmaDesc(ctrl_p, &s_dma_desc[0], (uintptr)sdio_align_buf, FSDIO_DEF_BLK_SIZE, 
                           FSDIO_IDMAC_DES0_OWN | FSDIO_IDMAC_DES0_FD | FSDIO_IDMAC_DES0_LD);
    }
    else
    {
        /* invalidate write buf */
        FCacheDCacheInvalidateRange((uintptr)sdio_align_buf, SDIO_BUF_MAX_SIZE);      
        
        FSdioWriteIdmaDesc(ctrl_p, &s_dma_desc[0], (uintptr)sdio_align_buf, FSDIO_DEF_BLK_SIZE, 
                           FSDIO_IDMAC_DES0_OWN | FSDIO_IDMAC_DES0_FD | FSDIO_IDMAC_DES0_LD);          
    }

    ret = sdio_host_wait_cmd_end(cmdinfo);
    if (SDMMC_OK != ret)
    {
        SDMMC_LOGE(TAG, "wait cmd end failed");
        return ret;
    }

    ret = sdio_host_wait_data_transfer_end(cmdinfo);
    if (SDMMC_OK != ret)
    {
        SDMMC_LOGE(TAG, "wait dma transfer end failed");
        return ret;
    }

    /* invalidate read/write buf */
    FCacheDCacheInvalidateRange((uintptr)sdio_align_buf, SDIO_BUF_MAX_SIZE);
    memcpy(cmdinfo->data, sdio_align_buf, cmdinfo->datalen);
    return ret;           
}

static sdmmc_err_t sdio_host_start_command(sdmmc_command_t* cmdinfo)
{
    FT_ASSERTZERONUM(cmdinfo);
    sdmmc_host_t *host_p = sdio_host_get_ctrl();
    FSdioCtrl *ctrl_p = sdio_drv_get_ctrl();
    u32 hw_cmd = make_hw_cmd(cmdinfo);
    sdmmc_err_t ret = SDMMC_OK;

    /* 清除状态寄存器 */
    FSDIO_W1C_BITS(ctrl_p, FSDIO_REG_RAW_INTS_OFFSET, FSDIO_INT_ALL);
    FSDIO_W1C_BITS(ctrl_p, FSDIO_REG_DMAC_STATUS_OFFSET, FSDIO_DMAC_STATUS_ALL);

    ret = sdio_host_set_command(hw_cmd, cmdinfo);
    if (SDMMC_OK != ret)
    {
        SDMMC_LOGE(TAG, "start command failed 0x%x", ret);
        return ret;
    }

    ret = sdio_host_wait_cmd_end(cmdinfo);
    return ret;
}

sdmmc_err_t sdio_host_do_transaction(int slot, sdmmc_command_t* cmdinfo)
{
    FT_ASSERTZERONUM(cmdinfo);
    u32 hw_cmd;
    sdmmc_err_t ret = SDMMC_OK;
    sdmmc_host_t *host_p = sdio_host_get_ctrl();
    FSdioCtrl *ctrl_p = sdio_drv_get_ctrl();

    if (NULL != cmdinfo->data) /* transfer data */
    {
        SDMMC_LOGI(TAG, "====DATA [%d] START: buf: %p=====", cmdinfo->opcode, cmdinfo->data);
        ret = sdio_host_start_data(cmdinfo);
        if (SDMMC_OK != ret)
        {
            SDMMC_LOGE(TAG, "set data trans failed 0x%x", ret);
            return ret;
        }        
        SDMMC_LOGI(TAG, "====DATA [%d] END 0x%x=====", cmdinfo->opcode, ret);
    }
    else /* transfer command */
    {
        SDMMC_LOGI(TAG, "=====CMD [%d] START=====", cmdinfo->opcode);
        ret = sdio_host_start_command(cmdinfo);
        if (SDMMC_OK != ret)
        {
            SDMMC_LOGE(TAG, "set cmd trans failed 0x%x", ret);
            return ret;  
        }        
        SDMMC_LOGI(TAG, "=====CMD [%d] END: 0x%x=====", cmdinfo->opcode, ret);
    }

    return ret;
}
/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-09-14 10:54:57
 * @LastEditTime: 2021-10-09 09:47:52
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#include <string.h>
#include "parameters.h"
#include "ft_assert.h"
#include "cache.h"
#include "sdmmc_app.h"
#include "include/sdmmc_cmd.h"
#include "f_sdmmc_hw.h"

static const char* TAG = "sdmmc_app";
#define SDMMC_BUF_MAX_SIZE   (FSDMMC_DEF_BLK_SIZE * FSDMMC_MAX_BLK_TRANS)

/* sdmmc data trans buf, need to align with 32 */
u8 sdmmc_align_buf[SDMMC_BUF_MAX_SIZE] __attribute__((aligned(4096))) = {0};

/* sdmmc host ctrl instance ptr */
static sdmmc_host_t *host_ctrl_p[FSDMMC_HOST_INSTANCE_NUM];

/**
 * @name: sdmmc_host_get_ctrl
 * @msg: get sdmmc host ctrl ptr by slot
 * @return {*}
 * @param {int} slot, number of sd instance, only support 1 slot
 * @note must call sdmmc_host_set_ctrl to store instance ptr before call sdmmc_host_get_ctrl
 *      to get one
 */
static inline sdmmc_host_t *sdmmc_host_get_ctrl(int slot)
{
    FT_ASSERTZERONUM((slot >= 0) && (slot < FSDMMC_HOST_INSTANCE_NUM) && (host_ctrl_p[slot]));
    return host_ctrl_p[slot];
}

/**
 * @name: sdmmc_host_set_ctrl
 * @msg: set sdmmc host ctrl ptr by slot
 * @return {*}
 * @param {int} slot
 * @param {sdmmc_host_t} *host_p
 */
static inline void sdmmc_host_set_ctrl(int slot, sdmmc_host_t *host_p)
{
    FT_ASSERTVOID((slot >= 0) && (slot < FSDMMC_HOST_INSTANCE_NUM));
    host_ctrl_p[slot] = host_p;
}

/**
 * @name: sdmmc_host_init
 * @msg: init sdmmc host and ctrl
 * @return {*}
 * @note: must first call sdmmc_host_config to setup host and ctrl instance
 */
sdmmc_err_t sdmmc_host_init()
{
    sdmmc_err_t ret = SDMMC_OK;
    int slot = FSDMMC_HOST_INSTANCE_0;
    sdmmc_host_t *host_p = sdmmc_host_get_ctrl(slot);
    FSdmmcCtrl *ctrl_p = (FSdmmcCtrl *)host_p->ctrl;
    sdmmc_card_t *card_p = (sdmmc_card_t *)host_p->card;

    /* init sdmmc ctrl */
    if (FSDMMC_SUCCESS != FSdmmcInitialize(ctrl_p, FSdmmcLookupConfig((u32)slot)))
    {
        SDMMC_LOGE(TAG, "sdmmc ctrl init failed");
        return SDMMC_FAIL;
    }

    /* setup probing freq */
    if (FSDMMC_SUCCESS != FSdmmcSetCardClk(ctrl_p, SDMMC_FREQ_PROBING))
    {
        SDMMC_LOGE(TAG, "sdmmc ctrl set probe clk failed");
        return SDMMC_FAIL;
    }

    /* init card */
    ret = sdmmc_card_init(host_p, card_p);
    if (SDMMC_OK != ret)
    {
        SDMMC_LOGE(TAG, "card init failed: 0x%x", ret);
        return ret;        
    }

    /* detect card */
    if (FALSE == FSdmmcDetectCard(ctrl_p))
    {
        SDMMC_LOGE(TAG, "card not exist");
        return ret; 
    }

    if (FSDMMC_SUCCESS != FSdmmcSetCardClk(ctrl_p, SDMMC_FREQ_DEFAULT))
    {
        SDMMC_LOGE(TAG, "sdmmc ctrl set default clk failed");
        return SDMMC_FAIL;
    }


    sdmmc_card_print_info(stdout, card_p);
    SDMMC_LOGI(TAG, "sdmmc init finish: 0x%x", ret);
    return ret;
}

/**
 * @name: sdmmc_host_write_sectors
 * @msg: write sectors 
 * @return {*}
 * @param {sdmmc_host_t} *host_p
 * @param {u32} start_sector
 * @param {u32} sector_num
 * @param {u8} *buf_p
 */
sdmmc_err_t sdmmc_host_write_sectors(sdmmc_host_t *host_p, u32 start_sector, u32 sector_num, const u8 *buf_p)
{
    FT_ASSERTZERONUM(host_p && host_p->card && buf_p);
    sdmmc_err_t ret = SDMMC_OK;
    sdmmc_card_t *card_p = (sdmmc_card_t *)host_p->card;
    u32 blks = sector_num;
    u32 blk_idx = start_sector;
    const u8 *blk_buf_p;
    u32 cnt;

    SDMMC_LOGI(TAG, "sdmmc write sectors: %d + %d", blk_idx, blks);

    blk_buf_p = buf_p;
    while (blks > 0)   
    {
        if (FSDMMC_MAX_BLK_TRANS < blks)
        {
            cnt = FSDMMC_MAX_BLK_TRANS;
            ret = sdmmc_write_sectors(card_p, buf_p, blk_idx, cnt);
            if (SDMMC_OK != ret)
                break;

            blks        -= cnt;
            blk_idx     += cnt;
            blk_buf_p   += cnt * FSDMMC_DEF_BLK_SIZE;
        }
        else
        {
            ret = sdmmc_write_sectors(card_p, buf_p, blk_idx, blks);
            if (SDMMC_OK != ret)
                break;

            blks = 0;
        }
    }

    return ret;
}

/**
 * @name: sdmmc_host_read_sectors
 * @msg: read sectors
 * @return {*}
 * @param {sdmmc_host_t} *host_p
 * @param {u32} start_sector
 * @param {u32} sector_num
 * @param {u8} *buf_p
 */
sdmmc_err_t sdmmc_host_read_sectors(sdmmc_host_t *host_p, u32 start_sector, u32 sector_num, u8 *buf_p)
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
        if (FSDMMC_MAX_BLK_TRANS < blks)
        {
            cnt = FSDMMC_MAX_BLK_TRANS;
            ret = sdmmc_read_sectors(card_p, buf_p, blk_idx, cnt);
            if (SDMMC_OK != ret)
                break;

            blks        -= cnt;
            blk_idx     += cnt;
            blk_buf_p   += cnt * FSDMMC_DEF_BLK_SIZE;
        }
        else
        {
            ret = sdmmc_read_sectors(card_p, buf_p, blk_idx, blks);
            if (SDMMC_OK != ret)
                break;

            blks = 0;
        }
    }
 
    return ret;
}

/**
 * @name: sdmmc_host_set_bus_width
 * @msg: set bus width of card
 * @return {*}
 * @param {int} slot
 * @param {size_t} width
 */
static sdmmc_err_t sdmmc_host_set_bus_width(int slot, size_t width)
{
    if (slot >= FSDMMC_HOST_INSTANCE_NUM) {
        return SDMMC_ERR_INVALID_ARG;
    }

    /* 只支持4-bit传输，不支持修改bus width */

    return SDMMC_OK;
}

/**
 * @name: sdmmc_host_get_slot_width
 * @msg: get bus width of card
 * @return {*}
 * @param {int} slot
 */
static size_t sdmmc_host_get_slot_width(int slot)
{
    FT_ASSERTZERONUM(slot < FSDMMC_HOST_INSTANCE_NUM);
    return 4;/* 只支持4-bit传输，不支持修改bus width */     
}

/**
 * @name: sdmmc_host_set_bus_ddr_mode
 * @msg: enable/disable DDR mode
 * @return {*}
 * @param {int} slot
 * @param {bool} ddr_enabled
 */
static sdmmc_err_t sdmmc_host_set_bus_ddr_mode(int slot, bool ddr_enabled)
{
    FT_ASSERTZERONUM(slot < FSDMMC_HOST_INSTANCE_NUM);
    /* 不支持DDR模式 */
    return SDMMC_OK;
}

/**
 * @name: sdmmc_host_set_card_clk
 * @msg: set cark clk freq
 * @return {*}
 * @param {int} slot
 * @param {uint32_t} freq_khz
 */
static sdmmc_err_t sdmmc_host_set_card_clk(int slot, uint32_t freq_khz)
{
    FT_ASSERTZERONUM(slot < FSDMMC_HOST_INSTANCE_NUM);
    FSdmmcCtrl *ctrl_p = sdmmc_host_get_ctrl(slot)->ctrl;
    u32 ret = FSdmmcSetCardClk(ctrl_p, freq_khz);
    return (FSDMMC_SUCCESS == ret)?SDMMC_OK:SDMMC_FAIL;
}

/**
 * @name: sdmmc_host_make_hw_cmd
 * @msg: pack raw cmd for sdmmc CMD register
 * @return {*}
 * @param {sdmmc_command_t*} cmdinfo
 */
static u32 sdmmc_host_make_hw_cmd(const sdmmc_command_t* cmdinfo)
{
    FT_ASSERTZERONUM(cmdinfo);
    u32 rawcmd = 0;

    /**
     *  rawcmd :
     *      trty << 14 | cmdi << 8 | cmdw << 6 | cice << 4 | crce << 3 | rts << 0
     * */
    if (cmdinfo->flags & SCF_CMD_ADTC)
    {
        rawcmd |= FSDMMC_CMD_SETTING_TRTY(0b10); /* adtc指令 */
    }

    /* no crc/cie check for cmd resp */
    rawcmd |= FSDMMC_CMD_SETTING_CMDI(cmdinfo->opcode);

    if (0 == (cmdinfo->flags & SCF_RSP_PRESENT))
    {
        rawcmd |= FSDMMC_CMD_NO_RESP;
    }
    else if (cmdinfo->flags & SCF_RSP_136)
    {
        rawcmd |= FSDMMC_CMD_RESP_136_BIT;
    }
    else
    {
        rawcmd |= FSDMMC_CMD_RESP_48_BIT;
    }

    return rawcmd;
}

/**
 * @name: sdmmc_host_wait_cmd_end
 * @msg: wait cmd transaction end
 * @return {*}
 * @param {sdmmc_host_t} *host_p
 * @param {sdmmc_command_t*} cmdinfo
 */
static sdmmc_err_t sdmmc_host_wait_cmd_end(sdmmc_host_t *host_p, sdmmc_command_t* cmdinfo)
{
    FT_ASSERTZERONUM(host_p && cmdinfo);
    FSdmmcCtrl *ctrl_p = (FSdmmcCtrl *)host_p->ctrl;
    u32 ret;

    ret = FSdmmcWaitCmdEnd(ctrl_p);
    if (FSDMMC_SUCCESS != ret)
    {
        SDMMC_LOGE(TAG, "wait cmd end failed: 0x%x", ret);
        return SDMMC_FAIL;
    }
    
    if (cmdinfo->flags & SCF_RSP_PRESENT)
    {
        if (cmdinfo->flags & SCF_RSP_136)
        {
            cmdinfo->response[0] = FSDMMC_GET_RESP_1(ctrl_p);
            cmdinfo->response[1] = FSDMMC_GET_RESP_2(ctrl_p);
            cmdinfo->response[2] = FSDMMC_GET_RESP_3(ctrl_p);
            cmdinfo->response[3] = FSDMMC_GET_RESP_4(ctrl_p);
        }
        else
        {
            cmdinfo->response[0] = FSDMMC_GET_RESP_1(ctrl_p);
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

/**
 * @name: sdmmc_host_send_adtc_command
 * @msg: send ADTC command when transfer data
 * @return {*}
 * @param {int} slot
 * @param {sdmmc_command_t*} cmdinfo
 */
static void sdmmc_host_send_adtc_command(int slot, sdmmc_command_t* cmdinfo)
{
    FT_ASSERTVOID(cmdinfo);
    sdmmc_host_t *host_p = sdmmc_host_get_ctrl(slot);
    FSdmmcCtrl *ctrl_p = (FSdmmcCtrl *)host_p->ctrl;
    u32 raw_cmd;

    /* set command */
    raw_cmd = sdmmc_host_make_hw_cmd(cmdinfo);
    FSDMMC_SET_CMD(ctrl_p, raw_cmd);

    return;
}

/**
 * @name: sdmmc_host_start_data
 * @msg: start DMA data transaction
 * @return {*}
 * @param {int} slot
 * @param {sdmmc_command_t*} cmdinfo
 */
static sdmmc_err_t sdmmc_host_start_data(int slot, sdmmc_command_t* cmdinfo)
{
    FT_ASSERTZERONUM(cmdinfo);
    sdmmc_err_t ret = SDMMC_OK;
    sdmmc_host_t *host_p = sdmmc_host_get_ctrl(slot);
    FSdmmcCtrl *ctrl_p = (FSdmmcCtrl *)host_p->ctrl;
    intptr card_addr;
    u32 blk_cnt;
    const boolean read = SCF_CMD_READ & cmdinfo->flags;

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
    memset(sdmmc_align_buf, 0, SDMMC_BUF_MAX_SIZE);
    memcpy(sdmmc_align_buf, cmdinfo->data, cmdinfo->datalen);

    /* reset DMA descriptor */
    card_addr = cmdinfo->arg;
    blk_cnt = cmdinfo->datalen / FSDMMC_DEF_BLK_SIZE;
    if (cmdinfo->datalen % FSDMMC_DEF_BLK_SIZE)
        blk_cnt++;
    SDMMC_LOGI(TAG, "data len: %d, card addr: 0x%x, blk cnt: %d, is read: %s",
                    cmdinfo->datalen, card_addr, blk_cnt, read ? "true" : "false");

    if (read)
    {
        /* send adtc cmd */
        if ((cmdinfo->flags & SCF_CMD_ADTC) && (FSDMMC_DEF_BLK_SIZE > cmdinfo->blklen) )
        {
            sdmmc_host_send_adtc_command(slot, cmdinfo);
            vTaskDelay(10);
        }

        /* read data */   
        FSdmmcResetReadDMA(ctrl_p, card_addr, blk_cnt, sdmmc_align_buf);
    }
    else
    {
        /* invalidate write buf */
        FCacheDCacheInvalidateRange((uintptr)sdmmc_align_buf, SDMMC_BUF_MAX_SIZE);

        /* write data */
        FSdmmcResetWriteDMA(ctrl_p, card_addr, blk_cnt, sdmmc_align_buf);
    }

    ret = sdmmc_host_wait_cmd_end(host_p, cmdinfo);
    if (SDMMC_OK != ret)
    {
        SDMMC_LOGD(TAG, "wait cmd end failed");
        return ret;
    }

    //ret = sdmmc_host_wait_data_transfer_end(host_p, cmdinfo);
    if (SDMMC_OK != FSdmmcWaitDataEnd(host_p->ctrl, (cmdinfo->flags & SCF_CMD_READ)))
    {
        SDMMC_LOGD(TAG, "wait dma transfer end failed");
        return ret;
    }


    /* invalidate read/write buf */
    FCacheDCacheInvalidateRange((uintptr)sdmmc_align_buf, SDMMC_BUF_MAX_SIZE);
    memcpy(cmdinfo->data, sdmmc_align_buf, cmdinfo->datalen);
    return ret;
}

/**
 * @name: sdmmc_host_start_command
 * @msg: start command transaction
 * @return {*}
 * @param {int} slot
 * @param {sdmmc_command_t*} cmdinfo
 */
static sdmmc_err_t sdmmc_host_start_command(int slot, sdmmc_command_t* cmdinfo)
{
    FT_ASSERTZERONUM(cmdinfo);
    sdmmc_host_t *host_p = sdmmc_host_get_ctrl(slot);
    FSdmmcCtrl *ctrl_p = (FSdmmcCtrl *)host_p->ctrl;
    u32 hw_cmd = sdmmc_host_make_hw_cmd(cmdinfo);

    FSdmmcStartCmd(ctrl_p, hw_cmd, cmdinfo->arg);

    return sdmmc_host_wait_cmd_end(host_p, cmdinfo);
}

/**
 * @name: sdmmc_host_do_transaction
 * @msg: handle CMD or DMA data transaction
 * @return {*}
 * @param {int} slot
 * @param {sdmmc_command_t*} cmdinfo
 */
static sdmmc_err_t sdmmc_host_do_transaction(int slot, sdmmc_command_t* cmdinfo)
{
    FT_ASSERTZERONUM(cmdinfo);
    u32 hw_cmd;
    sdmmc_err_t ret = SDMMC_OK;
    sdmmc_host_t *host_p = sdmmc_host_get_ctrl(slot);
    FSdmmcCtrl *ctrl_p = (FSdmmcCtrl *)host_p->ctrl;

    if (NULL != cmdinfo->data) /* transfer data */
    {
        FSDMMC_INFO("====DATA [%d] START: buf: %p=====", cmdinfo->opcode, cmdinfo->data);
        ret = sdmmc_host_start_data(slot, cmdinfo);
        if (SDMMC_OK != ret)
        {
            FSDMMC_INFO("set data trans failed 0x%x", ret);
            return ret;
        }
        FSDMMC_INFO("====DATA [%d] END 0x%x=====", cmdinfo->opcode, ret);
    }
    else
    {
        /* transfer command */
        FSDMMC_INFO("=====CMD [%d] START=====", cmdinfo->opcode);
        ret = sdmmc_host_start_command(slot, cmdinfo);
        if (SDMMC_OK != ret)
        {
            FSDMMC_INFO("set cmd trans failed 0x%x", ret);
            return ret;  
        }
        FSDMMC_INFO("=====CMD [%d] END: 0x%x=====", cmdinfo->opcode, ret);
    }
    
    return ret;
}

/**
 * @name: sdmmc_host_deinit
 * @msg: de-initialization of sdmmc host and ctrl
 * @return {*}
 */
static sdmmc_err_t sdmmc_host_deinit()
{
    int slot = FSDMMC_HOST_INSTANCE_0;
    FSdmmcCtrl *ctrl_p = sdmmc_host_get_ctrl(slot)->ctrl;
    FSdmmcDeInitialize(ctrl_p);
    return SDMMC_OK;
}

static sdmmc_err_t sdmmc_host_io_int_enable(int slot)
{
    return SDMMC_OK;
}

static sdmmc_err_t sdmmc_host_io_int_wait(int slot, TickType_t timeout_ticks)
{
    return SDMMC_OK;
}

/**
 * @name: sdmmc_host_config
 * @msg: config sdmmc host instance
 * @return {*}
 * @param {int} slot
 * @param {sdmmc_host_t} *host_p
 * @param {sdmmc_card_t} *card_p
 * @param {FSdmmcCtrl} *ctrl_p
 */
void sdmmc_host_config(int slot, sdmmc_host_t *host_p, sdmmc_card_t *card_p, FSdmmcCtrl *ctrl_p)
{
    FT_ASSERTVOID(host_p && ctrl_p);
    FT_ASSERTVOID(slot < FSDMMC_HOST_INSTANCE_NUM);

    sdmmc_host_set_ctrl(slot, host_p);

    /* init sdmmc host */
    host_p->flags |= SDMMC_HOST_FLAG_1BIT;
    host_p->flags &= ~SDMMC_HOST_FLAG_DDR;
    host_p->slot = FSDMMC_HOST_INSTANCE_0;
    host_p->max_freq_khz = SDMMC_FREQ_PROBING;
    host_p->io_voltage = 3.3f;
    host_p->command_timeout_ms = 0;

    /* register sdmmc host ops */
    host_p->init = sdmmc_host_init;
    host_p->set_bus_width = sdmmc_host_set_bus_width;
    host_p->get_bus_width = sdmmc_host_get_slot_width;
    host_p->set_bus_ddr_mode = sdmmc_host_set_bus_ddr_mode;
    host_p->set_card_clk = sdmmc_host_set_card_clk;
    host_p->do_transaction = sdmmc_host_do_transaction;
    host_p->deinit = sdmmc_host_deinit;
    host_p->io_int_enable = sdmmc_host_io_int_enable;
    host_p->io_int_wait = sdmmc_host_io_int_wait;       

    /* attach ctrl && card block to host */
    host_p->ctrl = (void *)ctrl_p;
    host_p->card = (void *)card_p;

    return;
}

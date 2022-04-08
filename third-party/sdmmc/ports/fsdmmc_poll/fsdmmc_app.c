/*
 * Copyright : (C) 2022 Phytium Information Technology, Inc. 
 * All Rights Reserved.
 *  
 * This program is OPEN SOURCE software: you can redistribute it and/or modify it  
 * under the terms of the Phytium Public License as published by the Phytium Technology Co.,Ltd,  
 * either version 1.0 of the License, or (at your option) any later version. 
 *  
 * This program is distributed in the hope that it will be useful,but WITHOUT ANY WARRANTY;  
 * without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the Phytium Public License for more details. 
 *  
 * 
 * FilePath: fsdmmc_app.c
 * Date: 2022-02-10 14:53:44
 * LastEditTime: 2022-02-25 11:47:53
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include <string.h>

#include "parameters.h"
#include "ft_assert.h"
#include "cache.h"
#include "interrupt.h"

#include "fsdmmc_hw.h"

#include "include/sdmmc_defs.h"
#include "include/sdmmc_cmd.h"
#include "fsdmmc_app.h"

static const char *TAG = "sdmmc_app";

static sdmmc_instance_t *_instance_p = NULL;
static void sdmmc_set_instance_ptr(sdmmc_instance_t *instance_p)
{
    _instance_p = instance_p;
}

static sdmmc_instance_t * sdmmc_get_instance_ptr()
{
    FASSERT(_instance_p);
    return _instance_p;
}

static sdmmc_err_t sdmmc_host_set_bus_width(int slot, size_t width)
{
    if (slot >= FSDMMC_HOST_INSTANCE_NUM)
    {
        return SDMMC_ERR_INVALID_ARG;
    }

    /* 只支持4-bit传输，不支持修改bus width */
    return SDMMC_OK;
}

static sdmmc_err_t sdmmc_host_set_bus_ddr_mode(int slot, bool ddr_enabled)
{
    FASSERT(slot < FSDMMC_HOST_INSTANCE_NUM);
    /* 不支持DDR模式 */
    return SDMMC_OK;
}

static size_t sdmmc_host_get_slot_width(int slot)
{
    FASSERT(slot < FSDMMC_HOST_INSTANCE_NUM);
    return 4; /* 只支持4-bit传输，不支持修改bus width */
}

static sdmmc_err_t sdmmc_host_set_card_clk(int slot, uint32_t freq_khz)
{
    FASSERT(slot < FSDMMC_HOST_INSTANCE_NUM);
    FSdmmc *ctrl_p = &(sdmmc_get_instance_ptr()->ctrl);
    u32 ret = FSdmmcSetCardClk(ctrl_p->config.base_addr, freq_khz * 1000);
    return (FSDMMC_SUCCESS == ret) ? SDMMC_OK : SDMMC_FAIL;
}

static void sdmmc_host_set_cmd_flag(const sdmmc_command_t *cmdinfo, FSdmmcCmd *cmd_p, FSdmmcData *data_p)
{
    FASSERT(cmdinfo && cmd_p);
    cmd_p->flag = 0;

    if (cmdinfo->flags & SCF_CMD_ADTC)
        cmd_p->flag |= FSDMMC_CMD_FLAG_ADTC;

    if (cmdinfo->flags & SCF_RSP_PRESENT)
        cmd_p->flag |= FSDMMC_CMD_FLAG_EXP_RESP;

    if (cmdinfo->flags & SCF_RSP_136)
        cmd_p->flag |= FSDMMC_CMD_FLAG_EXP_LONG_RESP;

    if (MMC_GO_IDLE_STATE == cmdinfo->opcode)
        cmd_p->flag |= FSDMMC_CMD_FLAG_NEED_INIT;

    cmd_p->cmdidx = cmdinfo->opcode;
    cmd_p->cmdarg = cmdinfo->arg;
    SDMMC_LOGI(TAG, "cmd arg: 0x%x", cmdinfo->arg);
    if (NULL != cmdinfo->data)
    {
        /* assign read/write flag */
        cmd_p->flag |= FSDMMC_CMD_FLAG_EXP_DATA;
        if (cmdinfo->flags & SCF_CMD_READ)
            cmd_p->flag |= FSDMMC_CMD_FLAG_READ_DATA;
        else
            cmd_p->flag |= FSDMMC_CMD_FLAG_WRITE_DATA;

        /* copy addr of in/out data buffer */
        data_p->buf = cmdinfo->data;
        data_p->blksz = FSDMMC_BLOCK_SIZE;
        data_p->datalen = cmdinfo->datalen;
        if (FSDMMC_BLOCK_SIZE != data_p->blksz)
        {
            SDMMC_LOGW(TAG, "blk size is %d, data len is %d", 
                            data_p->blksz,
                            data_p->datalen);
        }

        /* save data info */
        cmd_p->data_p = data_p;
    }

    return;
}

static void sdmmc_host_get_cmd_resp(const FSdmmcCmd *cmd_p, sdmmc_command_t *cmdinfo)
{
    if (cmd_p->flag & FSDMMC_CMD_FLAG_EXP_RESP)
        memcpy(cmdinfo->response, cmd_p->response, sizeof(u32) * 4); /* copy back response buffer */

    if (cmd_p->flag & FSDMMC_CMD_FLAG_READ_DATA)
    {
        FCacheDCacheInvalidateRange((uintptr)cmdinfo->data, cmdinfo->datalen);
    }
}

static sdmmc_err_t sdmmc_host_do_transaction(int slot, sdmmc_command_t *cmdinfo)
{
    FASSERT(slot < FSDMMC_HOST_INSTANCE_NUM);
    FSdmmc *ctrl_p = &(sdmmc_get_instance_ptr()->ctrl);
    FSdmmcCmd cmd;
    FSdmmcData data;
    sdmmc_err_t ret = SDMMC_OK;

    memset(&cmd, 0 , sizeof(cmd));
    memset(&data, 0, sizeof(data));

    sdmmc_host_set_cmd_flag(cmdinfo, &cmd, &data);

    if (FSDMMC_SUCCESS == FSdmmcPollTransfer(ctrl_p, &cmd))
        sdmmc_host_get_cmd_resp(&cmd, cmdinfo);
    else
        ret = SDMMC_FAIL;

    return ret;
}

static sdmmc_err_t sdmmc_host_deinit(void)
{
    FSdmmc *ctrl_p = &(sdmmc_get_instance_ptr()->ctrl);
    FSdmmcDeInitialize(ctrl_p);
    sdmmc_deinit_memory_pool();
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

sdmmc_err_t sdmmc_host_config(sdmmc_instance_t *instance_p, u32 instance_id)
{
    FSdmmcConfig input_cfg;
    FSdmmc *ctrl_p = &instance_p->ctrl;
    sdmmc_card_t *card_p = &instance_p->card;
    sdmmc_host_t *host_p = &instance_p->host;
    FError result = FSDMMC_SUCCESS;

    sdmmc_set_instance_ptr(instance_p);

    memset(&input_cfg, 0, sizeof(input_cfg));
    FASSERT(NULL != FSdmmcLookupConfig(instance_id));
    input_cfg = *FSdmmcLookupConfig(instance_id);

    /* init memory pool */
    if (SDMMC_OK != sdmmc_init_memory_pool())
    {
        SDMMC_LOGE(TAG, "sdmmc memory pool init failed");
        return SDMMC_FAIL;
    }

    /* init sdmmc ctrl */
    memset(ctrl_p, 0, sizeof(*ctrl_p));
    result = FSdmmcCfgInitialize(ctrl_p, &input_cfg);
    if (FSDMMC_SUCCESS != result)
    {
        SDMMC_LOGE(TAG, "sdmmc ctrl init failed");
        return SDMMC_FAIL;        
    }

    /* init sdmmc host */
    host_p->flags |= SDMMC_HOST_FLAG_4BIT;
    host_p->flags &= ~SDMMC_HOST_FLAG_DDR;
    host_p->flags &= ~SDMMC_HOST_FLAG_SPI;
    host_p->flags &= ~SDMMC_HOST_FLAG_SDIO;
    host_p->slot = instance_id;
    host_p->max_freq_khz = SDMMC_FREQ_DEFAULT;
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

    return SDMMC_OK;
}

sdmmc_err_t sdmmc_host_init()
{
    sdmmc_err_t ret = SDMMC_OK;
    FError result = FSDMMC_SUCCESS;
    sdmmc_instance_t *instance_p = sdmmc_get_instance_ptr();
    FSdmmc *ctrl_p = &instance_p->ctrl;
    sdmmc_card_t *card_p = &instance_p->card;
    uintptr base_addr;

    /* setup probing freq 400kHz */
    base_addr = ctrl_p->config.base_addr;
    result = FSdmmcSetCardClk(base_addr, SDMMC_FREQ_PROBING * 1000);
    if (FSDMMC_SUCCESS != result)
    {
        SDMMC_LOGE(TAG, "sdmmc ctrl set probe clk failed");
        return SDMMC_FAIL;        
    }

    /* init card */
    memset(card_p, 0, sizeof(*card_p));
    ret = sdmmc_card_init(&instance_p->host, card_p);
    if (SDMMC_OK != ret)
    {
        SDMMC_LOGE(TAG, "card init failed: 0x%x", ret);
        return ret;
    }

    /* detect card existence */
    if (FALSE == FSdmmcCheckIfCardExists(base_addr))
    {
        SDMMC_LOGE(TAG, "card not exist");
        return SDMMC_FAIL;
    }

    /* after probe done, set card freq to 20MHz */
    result = FSdmmcSetCardClk(base_addr, SDMMC_FREQ_DEFAULT * 1000);
    if (FSDMMC_SUCCESS != result)
    {
        SDMMC_LOGE(TAG, "sdmmc ctrl set default clk failed");
        return SDMMC_FAIL;        
    }

    sdmmc_card_print_info(stdout, card_p);
    instance_p->is_ready = FT_COMPONENT_IS_READY;
    return ret;
}

sdmmc_err_t sdmmc_host_read_sectors(sdmmc_instance_t *instance_p, u32 start_sector, u32 sector_num, u8 *buf_p)
{
    FASSERT(instance_p && buf_p);
    if (FT_COMPONENT_IS_READY != instance_p->is_ready)
    {
        return SDMMC_ERR_NOT_READY;
    }

    return sdmmc_read_sectors(&instance_p->card, buf_p, start_sector, sector_num);
}

sdmmc_err_t sdmmc_host_write_sectors(sdmmc_instance_t *instance_p, u32 start_sector, u32 sector_num, const u8 *buf_p)
{
    FASSERT(instance_p && buf_p);
    if (FT_COMPONENT_IS_READY != instance_p->is_ready)
    {
        return SDMMC_ERR_NOT_READY;
    }

    return sdmmc_write_sectors(&instance_p->card, buf_p, start_sector, sector_num);
}
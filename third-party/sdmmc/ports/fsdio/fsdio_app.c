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
 * FilePath: fsdio_app.c
 * Date: 2022-06-01 16:56:54
 * LastEditTime: 2022-06-01 16:56:55
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

/***************************** Include Files *********************************/
#include <string.h>

#include "parameters.h"
#include "ft_assert.h"
#include "cache.h"
#include "interrupt.h"
#include "ft_debug.h"
#include "cpu_info.h"

#include "fsdio_app.h"
#include "include/sdmmc_cmd.h"
#include "include/sdmmc_defs.h"

#include "fsdio_hw.h"

/************************** Constant Definitions *****************************/
#define SDIO_MAX_BLK_TRANS 8U

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/
static FSdioCmdData cmd_data;
static FSdioData trans_data;
static FSdioConfig sdio_config;
static u32 s_slot_id = FSDIO_HOST_INSTANCE_0;
static sdmmc_instance_t *s_host_p[FSDIO_HOST_INSTANCE_NUM];
static volatile FSdioIDmaDesc rw_desc[SDIO_MAX_BLK_TRANS];
static boolean irq_enable = TRUE;
static volatile boolean cmd_done = FALSE;
static volatile boolean data_done = FALSE;
static boolean init_ok = FALSE;

/***************** Macros (Inline Functions) Definitions *********************/
#define FSDIO_DEBUG_TAG "FSDIO-CMD"
#define FSDIO_ERROR(format, ...)   FT_DEBUG_PRINT_E(FSDIO_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSDIO_WARN(format, ...)    FT_DEBUG_PRINT_W(FSDIO_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSDIO_INFO(format, ...)    FT_DEBUG_PRINT_I(FSDIO_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSDIO_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FSDIO_DEBUG_TAG, format, ##__VA_ARGS__)

/************************** Function Prototypes ******************************/

/*****************************************************************************/
static void sdio_host_relax()
{
    fsleep_millisec(1);
}

static sdmmc_err_t sdio_host_set_bus_width(int slot, size_t width)
{
    FASSERT((slot >= 0) && (slot < FSDIO_HOST_INSTANCE_NUM));
    FSdio *ctrl_p = &s_host_p[s_slot_id]->ctrl;
    uintptr base_addr = ctrl_p->config.base_addr;
    FSDIO_INFO("set bus width as %d", width);
    FSdioSetBusWidth(base_addr, width);
    return SDMMC_OK;
}

static size_t sdio_host_get_slot_width(int slot)
{
    FASSERT((slot >= 0) && (slot < FSDIO_HOST_INSTANCE_NUM));
    FSdio *ctrl_p = &s_host_p[s_slot_id]->ctrl;
    uintptr base_addr = ctrl_p->config.base_addr;
    size_t bus_width = (size_t)FSdioGetBusWidth(base_addr);
    FSDIO_INFO("get bus width as %d", bus_width);
    return bus_width;
}

static sdmmc_err_t sdio_host_set_bus_ddr_mode(int slot, bool ddr_enabled)
{
    FASSERT((slot >= 0) && (slot < FSDIO_HOST_INSTANCE_NUM));
    FSDIO_ERROR("sdio_host_set_bus_ddr_mode not supported !!!");
    return SDMMC_OK;
}

static sdmmc_err_t sdio_host_set_card_clk(int slot, uint32_t freq_khz)
{
    FASSERT((slot >= 0) && (slot < FSDIO_HOST_INSTANCE_NUM));
    FSdio *ctrl_p = &s_host_p[s_slot_id]->ctrl;
    FSDIO_INFO("set clk rate as %dKHz", freq_khz);
    FError err = FSdioSetClkFreq(ctrl_p, freq_khz * 1000);
    return (FSDIO_SUCCESS == err) ? SDMMC_OK : SDMMC_FAIL;
}

static sdmmc_err_t sdio_host_io_int_enable(int slot)
{
    FASSERT((slot >= 0) && (slot < FSDIO_HOST_INSTANCE_NUM));
    FSDIO_ERROR("sdio_host_io_int_enable not supported !!!");
    return SDMMC_OK;
}

static sdmmc_err_t sdio_host_io_int_wait(int slot, TickType_t timeout_ticks)
{
    FASSERT((slot >= 0) && (slot < FSDIO_HOST_INSTANCE_NUM));
    FSDIO_ERROR("sdio_host_io_int_wait not supported !!!");
    return SDMMC_OK;
}

static void sdio_setup_interrupt(void)
{
    FSdio *ctrl_p = &s_host_p[s_slot_id]->ctrl;
    uintptr base_addr = ctrl_p->config.base_addr;
    u32 cpu_id = 0;

    GetCpuId(&cpu_id);
    FSDIO_INFO("cpu_id is cpu_id %d", cpu_id);
    InterruptSetTargetCpus(ctrl_p->config.irq_num, cpu_id);
    InterruptSetPriority(ctrl_p->config.irq_num, 0);

    /* register intr callback */
    InterruptInstall(ctrl_p->config.irq_num, 
                     FSdioInterruptHandler, 
                     ctrl_p, 
                     NULL);

    /* enable sdio irq */
    InterruptUmask(ctrl_p->config.irq_num);

    FSDIO_INFO("sdio interrupt setup done !!!");
    return;
}

static void sdio_revoke_interrupt(void)
{
    FSdio *ctrl_p = &s_host_p[s_slot_id]->ctrl;

    /* disable sdio irq */
    InterruptMask(ctrl_p->config.irq_num);
}

static void sdio_card_detected(FSdio *const instance_p, void *args)
{
    FASSERT(instance_p);
    printf("sdio card detected ...\r\n");
}

static void sdio_card_cmd_done(FSdio *const instance_p, void *args)
{
    FASSERT(instance_p && args);
    FError err = FSDIO_SUCCESS;
    FSDIO_INFO("sdio cmd done ...");

    cmd_done = TRUE;
}

static void sdio_card_data_done(FSdio *const instance_p, void *args)
{
    FASSERT(instance_p && args);
    FError err = FSDIO_SUCCESS;
    FSDIO_INFO("sdio data done ...");

    data_done = TRUE;
}

static void sdio_card_error_occur(FSdio *const instance_p, void *args)
{
    FASSERT(instance_p);
    FSDIO_ERROR("sdio error occur ...");

    /* restart controller in interrupt is not a good idea */
    FSdioDumpRegister(instance_p->config.base_addr);
    FSDIO_ERROR("restart controller from error state !!!");
    (void)FSdioRestart(instance_p);

    cmd_done = TRUE;
}

/**
 * @name: sdio_host_init
 * @msg: init sdio ctrl and send int commands
 * @return {sdmmc_err_t} SDMMC_OK if init success
 */
sdmmc_err_t sdio_host_init(void)
{
    sdmmc_err_t ret = SDMMC_OK;
    int slot = s_slot_id;
    sdmmc_instance_t *instance_p = s_host_p[s_slot_id];
    sdmmc_host_t *host_p = &instance_p->host;
    FSdio *ctrl_p = &instance_p->ctrl;
    sdmmc_card_t *card_p = &instance_p->card;

    /* init memory pool */
    if (SDMMC_OK != sdmmc_init_memory_pool())
    {
        FSDIO_ERROR("sdio memory pool init failed");
        ret = SDMMC_FAIL;
        goto err_exit;
    }

    /* init sdio ctrl */
    sdio_config = *FSdioLookupConfig((u32)slot);
    sdio_config.trans_mode = (FSDMMC_DMA_TRANS & instance_p->flags) ? 
                              FSDIO_IDMA_TRANS_MODE: FSDIO_PIO_TRANS_MODE;
    sdio_config.non_removable = (FSDMMC_IS_EMMC & instance_p->flags) ? TRUE : FALSE; /* emmc */
    
    if (FSDIO_SUCCESS != FSdioCfgInitialize(ctrl_p, &sdio_config))
    {
        FSDIO_ERROR("sdio ctrl init failed");
        ret = SDMMC_FAIL;
        goto err_exit;
    }

    if (irq_enable)
    {
        sdio_setup_interrupt();
    }

    if (irq_enable)
    {
        FSdioRegisterEvtHandler(ctrl_p, FSDIO_EVT_CARD_DETECTED, sdio_card_detected, NULL);
        FSdioRegisterEvtHandler(ctrl_p, FSDIO_EVT_ERR_OCCURE, sdio_card_error_occur, NULL);
        FSdioRegisterEvtHandler(ctrl_p, FSDIO_EVT_CMD_DONE, sdio_card_cmd_done, &cmd_data);
        FSdioRegisterEvtHandler(ctrl_p, FSDIO_EVT_DATA_DONE, sdio_card_data_done, &cmd_data);  
    }

    if ((FSDMMC_DMA_TRANS & instance_p->flags) && 
        (FSDIO_SUCCESS != FSdioSetIDMAList(ctrl_p, rw_desc, SDIO_MAX_BLK_TRANS)))
    {
        FSDIO_ERROR("sdio ctrl setup DMA failed");
        ret = SDMMC_FAIL;
        goto err_exit;        
    }

    ret = sdio_host_set_card_clk(slot, SDMMC_FREQ_PROBING);
    if (SDMMC_OK != ret)
    {
        FSDIO_ERROR("sdio ctrl setup 400kHz clock failed");
        goto err_exit;   
    }

    /* init card */
    if (FSDMMC_IS_EMMC & instance_p->flags)
        ret = sdmmc_init_emmc(host_p, card_p);
    else if (FSDMMC_IS_TF & instance_p->flags)
        ret = sdmmc_init_tf_card(host_p, card_p);

    if (SDMMC_OK != ret)
    {
        FSDIO_ERROR("card init failed: 0x%x", ret);
        goto err_exit;
    }

    /* print card info */
    sdmmc_card_print_info(stdout, card_p);
    init_ok = TRUE;

err_exit:
    if (SDMMC_OK != ret)
    {
        FSdioDumpRegister(ctrl_p->config.base_addr);
        sdmmc_deinit_memory_pool();
        FSdioDeInitialize(ctrl_p);
    }
    return ret;
}

/**
 * @name: sdio_host_deinit
 * @msg: deinit sdio ctrl
 * @return {sdmmc_err_t} SDMMC_OK if deinit success
 */
sdmmc_err_t sdio_host_deinit(void)
{
    if (FALSE == init_ok)
    {
        return SDMMC_ERR_NOT_READY;
    }

    sdmmc_host_t *host_p = &s_host_p[s_slot_id]->host;
    FSdio *ctrl_p = &s_host_p[s_slot_id]->ctrl;

    sdio_revoke_interrupt();
    FSdioDeInitialize(ctrl_p);
    
    sdmmc_deinit_memory_pool();
    return SDMMC_OK;
}

static void sdio_dump_cmdinfo(FSdioCmdData *const cmd_data)
{
    FSDIO_DEBUG("cmd struct @%p", cmd_data);
    FSDIO_DEBUG("   opcode: %d", cmd_data->cmdidx);
    FSDIO_DEBUG("   arg: 0x%x", cmd_data->cmdarg);
    FSDIO_DEBUG("   resp@%p: 0x%x 0x%x 0x%x 0x%x",
                cmd_data->response,
                cmd_data->response[0], 
                cmd_data->response[1],
                cmd_data->response[2],
                cmd_data->response[3]);
    FSDIO_DEBUG("   flag: 0x%x", cmd_data->flag);
    FSDIO_DEBUG("   data @%p", cmd_data->data_p);

    if (cmd_data->data_p)
    {
        FSDIO_DEBUG("   buf: %p, len: %d", cmd_data->data_p->buf,
                                           cmd_data->data_p->datalen);
        FSDIO_DEBUG("   blk sz: %d", cmd_data->data_p->blksz);
        FSDIO_DEBUG("   blk cnt: %d", cmd_data->data_p->blkcnt);
    }
}

static void sdio_convert_cmdinfo(sdmmc_command_t *cmdinfo, FSdioCmdData *const cmd_data)
{
    if (MMC_GO_IDLE_STATE == cmdinfo->opcode)
    {
        cmd_data->flag |= FSDIO_CMD_FLAG_NEED_INIT;
    }

    if (SCF_RSP_CRC & cmdinfo->flags)
    {
        cmd_data->flag |= FSDIO_CMD_FLAG_NEED_RESP_CRC;
    }

    if (SCF_RSP_PRESENT & cmdinfo->flags)
    {
        cmd_data->flag |= FSDIO_CMD_FLAG_EXP_RESP;

        if (SCF_RSP_136 & cmdinfo->flags)
        {
            cmd_data->flag |= FSDIO_CMD_FLAG_EXP_LONG_RESP;
        }
    }

    if (cmdinfo->data)
    {
        FASSERT_MSG(cmd_data->data_p, "data buffer shall be assigned");
        cmd_data->flag |= FSDIO_CMD_FLAG_EXP_DATA;

        if (SCF_CMD_READ & cmdinfo->flags)
        {
            cmd_data->flag |= FSDIO_CMD_FLAG_READ_DATA;
        }
        else
        {
            cmd_data->flag |= FSDIO_CMD_FLAG_WRITE_DATA;
        }

        cmd_data->data_p->buf = cmdinfo->data;
        cmd_data->data_p->blksz = cmdinfo->blklen;
        cmd_data->data_p->datalen = cmdinfo->datalen;
        FSDIO_INFO("buf@%p, blksz: %d, datalen: %d", 
                    cmd_data->data_p->buf,
                    cmd_data->data_p->blksz,
                    cmd_data->data_p->datalen);
    }

    cmd_data->cmdidx = cmdinfo->opcode;
    cmd_data->cmdarg = cmdinfo->arg;

    /* sdio_dump_cmdinfo(cmd_data); */
    return;
}

static sdmmc_err_t sdio_host_do_transaction_irq(int slot, sdmmc_command_t *cmdinfo)
{
    FASSERT(cmdinfo);
    FASSERT(irq_enable);
    sdmmc_err_t ret = SDMMC_OK;
    sdmmc_instance_t *instance_p = s_host_p[s_slot_id];
    sdmmc_host_t *host_p = &instance_p->host;
    FSdio *ctrl_p = &instance_p->ctrl;
    FError err = FSDIO_SUCCESS;
    int timeout = host_p->command_timeout_ms;

    memset(&cmd_data, 0, sizeof(cmd_data));
    if (cmdinfo->data)
    {
        memset(&trans_data, 0, sizeof(trans_data));
        cmd_data.data_p = &trans_data;
        data_done = FALSE;
    }
    else
    {
        data_done = TRUE; /* no need to wait for data */
    }

    sdio_convert_cmdinfo(cmdinfo, &cmd_data);

    cmd_done = FALSE;
     
    if (FSDMMC_DMA_TRANS & instance_p->flags)
    {
        err = FSdioDMATransfer(ctrl_p, &cmd_data);
        if (FSDIO_SUCCESS != err)
        {
            ret = SDMMC_FAIL;
            goto err_exit;
        }
    }
    else if (FSDMMC_PIO_TRANS & instance_p->flags)
    {
        err = FSdioPIOTransfer(ctrl_p, &cmd_data);
        if (FSDIO_SUCCESS != err)
        {
            ret = SDMMC_FAIL;
            goto err_exit;
        }
    }
    
    while ((FALSE == cmd_done) && (FALSE == data_done) && (--timeout > 0))
    {
        sdio_host_relax();
    }

    if (timeout <= 0)
    {
        FSDIO_ERROR("wait command done timeout !!!");
        ret = SDMMC_FAIL;
        goto err_exit;
    }

    if (FALSE == cmd_data.success)        
    {
        FSDIO_ERROR("command transfer failed !!!");
        ret = SDMMC_FAIL;
        goto err_exit;        
    }

    err = FSdioGetCmdResponse(ctrl_p, &cmd_data);
    if (FSDIO_SUCCESS != err)
    {
        FSDIO_ERROR("transfer cmd and data failed !!!");
    }

    if (SCF_RSP_PRESENT & cmdinfo->flags)
    {
        cmdinfo->response[0] = cmd_data.response[0];

        if (SCF_RSP_136 & cmdinfo->flags)
        {
            cmdinfo->response[1] = cmd_data.response[1];
            cmdinfo->response[2] = cmd_data.response[2];
            cmdinfo->response[3] = cmd_data.response[3];
        }
    }

err_exit:
    return ret;
}

static sdmmc_err_t sdio_host_do_transaction_poll(int slot, sdmmc_command_t *cmdinfo)
{
    FASSERT(cmdinfo);
    sdmmc_err_t ret = SDMMC_OK;
    sdmmc_instance_t *instance_p = s_host_p[s_slot_id];
    sdmmc_host_t *host_p = &instance_p->host;
    FSdio *ctrl_p = &instance_p->ctrl;
    FError err = FSDIO_SUCCESS;

    memset(&cmd_data, 0, sizeof(cmd_data));
    if (cmdinfo->data)
    {
        memset(&trans_data, 0, sizeof(trans_data));
        cmd_data.data_p = &trans_data;
    }

    sdio_convert_cmdinfo(cmdinfo, &cmd_data);
    if (FSDMMC_DMA_TRANS & instance_p->flags)
    {
        err = FSdioDMATransfer(ctrl_p, &cmd_data);
        if (FSDIO_SUCCESS != err)
        {
            ret = SDMMC_FAIL;
            goto err_exit;
        }

        err = FSdioPollWaitDMAEnd(ctrl_p, &cmd_data, sdio_host_relax);
        if (FSDIO_SUCCESS != err)
        {
            ret = SDMMC_FAIL;
            goto err_exit;
        }        
    }
    else if (FSDMMC_PIO_TRANS & instance_p->flags)
    {
        err = FSdioPIOTransfer(ctrl_p, &cmd_data);
        if (FSDIO_SUCCESS != err)
        {
            ret = SDMMC_FAIL;
            goto err_exit;
        }

        err = FSdioPollWaitPIOEnd(ctrl_p, &cmd_data, sdio_host_relax);
        if (FSDIO_SUCCESS != err)
        {
            ret = SDMMC_FAIL;
            goto err_exit;
        }
    }

    if (SCF_RSP_PRESENT & cmdinfo->flags)
    {
        cmdinfo->response[0] = cmd_data.response[0];

        if (SCF_RSP_136 & cmdinfo->flags)
        {
            cmdinfo->response[1] = cmd_data.response[1];
            cmdinfo->response[2] = cmd_data.response[2];
            cmdinfo->response[3] = cmd_data.response[3];
        }
    }

err_exit:
    if (SDMMC_OK != ret)
    {
        FSdioDumpRegister(ctrl_p->config.base_addr);
        FSDIO_ERROR("restart controller from error state !!!");
        (void)FSdioRestart(ctrl_p);
    }

    return ret;
}

/**
 * @name: sdio_host_config
 * @msg: config sdmmc instance before init
 * @return {*}
 * @param {int} slot, slot id, same as instance id, e.g FSDIO_HOST_INSTANCE_0
 * @param {sdmmc_instance_t} *instance_p, instance of sdmmc
 */
void sdio_host_config(int slot, sdmmc_instance_t *instance_p)
{
    FASSERT(instance_p);
    FASSERT(slot < FSDIO_HOST_INSTANCE_NUM);

    /* attach ctrl && card block to host */
    s_slot_id = slot;
    s_host_p[s_slot_id] = instance_p;

    sdmmc_host_t *host_p = &s_host_p[s_slot_id]->host;
    FSdio *ctrl_p = &s_host_p[s_slot_id]->ctrl;

    /* init sdmmc host */
    host_p->flags |=  SDMMC_HOST_FLAG_4BIT;
    host_p->flags &= ~SDMMC_HOST_FLAG_DDR;
    host_p->flags &= ~SDMMC_HOST_FLAG_SPI;
    host_p->slot = s_slot_id;
    host_p->max_freq_khz = FSDIO_SD_50_MHZ / 1000;
    host_p->io_voltage = 3.3f;

    /* work in poll mode or interrupt mode */
    if (FSDMMC_IRQ_MODE & instance_p->flags)
    {
        irq_enable = TRUE;
    }
    else
    {
        irq_enable = FALSE;
    }
    host_p->command_timeout_ms = 5000; /* 5000ms */

    FSDIO_INFO("slot: %d, flags: 0x%x, freq: %dkHz", 
                host_p->slot, host_p->flags, host_p->max_freq_khz);

    /* register sdio host ops */
    host_p->init = &sdio_host_init;
    host_p->set_bus_width = &sdio_host_set_bus_width;
    host_p->get_bus_width = &sdio_host_get_slot_width;
    host_p->set_bus_ddr_mode = &sdio_host_set_bus_ddr_mode;
    host_p->set_card_clk = &sdio_host_set_card_clk;

    /* use interrupt or poll mode transaction */
    if (irq_enable)
    {
        host_p->do_transaction = &sdio_host_do_transaction_irq;
    }
    else
    {
        host_p->do_transaction = &sdio_host_do_transaction_poll;
    }

    host_p->deinit = &sdio_host_deinit;
    host_p->io_int_enable = sdio_host_io_int_enable;
    host_p->io_int_wait = sdio_host_io_int_wait;
    return;
}

/**
 * @name: sdio_host_write_sectors
 * @msg: 
 * @return {*}
 * @param {sdmmc_instance_t} *host_p
 * @param {u32} start_sector
 * @param {u32} sector_num
 * @param {u8} *buf_p
 */
sdmmc_err_t sdio_host_write_sectors(sdmmc_instance_t *host_p, u32 start_sector, u32 sector_num, const u8 *buf_p)
{
    FASSERT(host_p && buf_p);
    sdmmc_err_t ret = SDMMC_OK;
    sdmmc_card_t *card_p = &host_p->card;
    u32 blks = sector_num;
    u32 blk_idx = start_sector;
    const u8 *blk_buf_p;
    u32 cnt;

    blk_buf_p = buf_p;
    while (blks > 0)
    {
        cnt = (blks > SDIO_MAX_BLK_TRANS) ? SDIO_MAX_BLK_TRANS : blks;
        ret = sdmmc_write_sectors(card_p, buf_p, blk_idx, cnt);
        if (SDMMC_OK != ret)
            break;

        blks -= cnt;
        blk_idx += cnt;
        blk_buf_p += cnt * SDIO_MAX_BLK_TRANS;
    }

    return ret;
}


sdmmc_err_t sdio_host_read_sectors(sdmmc_instance_t *host_p, u32 start_sector, u32 sector_num, u8 *buf_p)
{
    FASSERT(host_p && buf_p);
    sdmmc_err_t ret = SDMMC_OK;
    sdmmc_card_t *card_p = &host_p->card;
    u32 blks = sector_num;
    u32 blk_idx = start_sector;
    const u8 *blk_buf_p;
    u32 cnt;

    blk_buf_p = buf_p;
    while (blks > 0)
    {
        cnt = (blks > SDIO_MAX_BLK_TRANS) ? SDIO_MAX_BLK_TRANS : blks;
        ret = sdmmc_read_sectors(card_p, buf_p, blk_idx, cnt);
        if (SDMMC_OK != ret)
            break;

        blks -= cnt;
        blk_idx += cnt;
        blk_buf_p += cnt * SDIO_MAX_BLK_TRANS;
    }

    return ret;
}

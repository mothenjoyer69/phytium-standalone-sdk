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
 * Date: 2022-08-17 10:11:48
 * LastEditTime: 2022-08-17 10:11:48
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
#include "ft_types.h"
#include "fsleep.h"
#include "cache.h"
#include "interrupt.h"

#include "fsdmmc_hw.h"

#include "include/sdmmc_defs.h"
#include "include/sdmmc_cmd.h"
#include "fsdmmc_app.h"

/************************** Constant Definitions *****************************/
#define SDMMC_MAX_BLK_TRANS 8U

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/
static FSdmmcCmd cmd_data;
static FSdmmcData trans_data;
static FSdmmcConfig sdmmc_config;
static u32 s_slot_id = FSDMMC_HOST_INSTANCE_0;
static sdmmc_instance_t *s_host_p[FSDMMC_HOST_INSTANCE_NUM];
static boolean irq_enable = TRUE;
static volatile boolean cmd_done = FALSE;
static volatile boolean data_done = FALSE;
static volatile u32 cmd_error = 0;
static volatile u32 data_error = 0;
static boolean init_ok = FALSE;

/***************** Macros (Inline Functions) Definitions *********************/
#define FSDMMC_DEBUG_TAG            "FSMMC-APP"
#define FSDMMC_ERROR(format, ...)   FT_DEBUG_PRINT_E(FSDMMC_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSDMMC_WARN(format, ...)    FT_DEBUG_PRINT_W(FSDMMC_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSDMMC_INFO(format, ...)    FT_DEBUG_PRINT_I(FSDMMC_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSDMMC_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FSDMMC_DEBUG_TAG, format, ##__VA_ARGS__)

/************************** Function Prototypes ******************************/

/*****************************************************************************/
static sdmmc_err_t sdmmc_host_set_bus_width(int slot, size_t width)
{
    FASSERT(slot < FSDMMC_HOST_INSTANCE_NUM);
    return SDMMC_OK;
}

static size_t sdmmc_host_get_slot_width(int slot)
{
    FASSERT(slot < FSDMMC_HOST_INSTANCE_NUM);
    return 4; /* bus width is fix as 4 */
}

static sdmmc_err_t sdmmc_host_set_bus_ddr_mode(int slot, bool ddr_enabled)
{
    FASSERT(slot < FSDMMC_HOST_INSTANCE_NUM);
    FSDMMC_ERROR("sdmmc_host_set_bus_ddr_mode is not supported !!!");
    return SDMMC_OK;
}

static sdmmc_err_t sdmmc_host_set_card_clk(int slot, uint32_t freq_khz)
{
    FASSERT(slot < FSDMMC_HOST_INSTANCE_NUM);
    FSdmmc *ctrl_p = &s_host_p[s_slot_id]->ctrl;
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

    if (cmdinfo->flags & SCF_CMD_ADTC)
        cmd_p->flag |= FSDMMC_CMD_FLAG_ADTC;

    cmd_p->cmdidx = cmdinfo->opcode;
    cmd_p->cmdarg = cmdinfo->arg;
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
            FSDMMC_WARN( "blk size is %d, data len is %d", 
                            data_p->blksz,
                            data_p->datalen);
        }

        /* save data info */
        cmd_p->data_p = data_p;
    }

    return;
}

static void sdmmc_host_get_cmd_resp(uintptr base_addr, FSdmmcCmd *cmd_p, sdmmc_command_t *cmdinfo)
{

	if (cmd_p->flag & FSDMMC_CMD_FLAG_EXP_RESP)
	{
		if (cmd_p->flag & FSDMMC_CMD_FLAG_EXP_LONG_RESP)
		{
			cmd_p->response[0] = FSDMMC_READ_REG(base_addr, FSDMMC_CMD_RESP_1_REG_OFFSET);
			cmd_p->response[1] = FSDMMC_READ_REG(base_addr, FSDMMC_CMD_RESP_2_REG_OFFSET);
			cmd_p->response[2] = FSDMMC_READ_REG(base_addr, FSDMMC_CMD_RESP_3_REG_OFFSET);
			cmd_p->response[3] = FSDMMC_READ_REG(base_addr, FSDMMC_CMD_RESP_4_REG_OFFSET);
        }
        else
		{
			cmd_p->response[0] = FSDMMC_READ_REG(base_addr, FSDMMC_CMD_RESP_1_REG_OFFSET);
			cmd_p->response[1] = 0;
			cmd_p->response[2] = 0;
			cmd_p->response[3] = 0;			
		}

        memcpy((u32 *)cmdinfo->response, cmd_p->response, sizeof(u32) * 4); /* copy back response buffer */
	}
}

static sdmmc_err_t sdmmc_host_do_transaction_irq(int slot, sdmmc_command_t *cmdinfo)
{
    FASSERT(slot < FSDMMC_HOST_INSTANCE_NUM);
    FSdmmc *ctrl_p = &s_host_p[s_slot_id]->ctrl;
    uintptr base_addr = ctrl_p->config.base_addr;
    sdmmc_err_t ret = SDMMC_OK;
    const u32 timeout = FSDMMC_TIMEOUT;
    u32 loop;

    memset(&cmd_data, 0 , sizeof(cmd_data));
    memset(&trans_data, 0, sizeof(trans_data));

    cmd_done = FALSE;
    data_done = FALSE;
    cmd_error = 0;
    data_error = 0;

    sdmmc_host_set_cmd_flag(cmdinfo, &cmd_data, &trans_data);

    if (FSDMMC_SUCCESS != FSdmmcInterruptTransfer(ctrl_p, &cmd_data))
    {
        FSDMMC_ERROR("sdmmc transfer data/cmd failed");
        ret = SDMMC_FAIL;
        goto err_ret;
    }

    /* wait cmd transfer done */
    loop = 0;
    while ((FALSE == cmd_done) && (loop++ < timeout))
    {
        fsleep_microsec(200);
    }

    /* wait cmd timeout */
    if (loop >= timeout)
    {
        FSDMMC_ERROR("sdmmc transfer cmd timeout");
        ret = SDMMC_ERR_TIMEOUT;
        goto err_ret;
    }

    /* cmd transfer end with error */
    if (0 != cmd_error)
    {
        FSDMMC_ERROR("sdmmc transfer cmd failed");
        ret = SDMMC_FAIL;
        FSdmmcSoftwareReset(base_addr, FSDMMC_TIMEOUT); 
        goto err_ret;
    }

    FSDMMC_INFO( "=====CMD [%d] END: 0x%x=====", cmd_data.cmdidx, cmd_error); 

    /* wait data transfer done */
    loop = 0;
    while ((cmd_data.flag & FSDMMC_CMD_FLAG_EXP_DATA) && 
           (FALSE == data_done) && 
           (loop++ < timeout))
    {
        fsleep_microsec(200);
    }

    /* wait data timeout */
    if (loop >= timeout)
    {
        FSDMMC_ERROR("sdmmc transfer data timeout");
        ret = SDMMC_ERR_TIMEOUT;
        goto err_ret;
    }

    /* data transfer end with error */
    if (0 != data_error)
    {
        FSDMMC_ERROR("sdmmc transfer data failed");
        ret = SDMMC_FAIL;
        FSdmmcSoftwareReset(base_addr, FSDMMC_TIMEOUT);  
        goto err_ret;
    }

    sdmmc_host_get_cmd_resp(base_addr, &cmd_data, cmdinfo);

    if (cmd_data.flag & FSDMMC_CMD_FLAG_EXP_DATA)
    {
        FSDMMC_INFO( "====DATA [%d] END 0x%x=====", cmd_data.cmdidx, data_error); 
        FCacheDCacheInvalidateRange((uintptr)trans_data.buf, trans_data.datalen);
    }

err_ret:
    return ret;
}

static sdmmc_err_t sdmmc_host_do_transaction_poll(int slot, sdmmc_command_t *cmdinfo)
{
    FASSERT(slot < FSDMMC_HOST_INSTANCE_NUM);
    FSdmmc *ctrl_p = &s_host_p[s_slot_id]->ctrl;
    uintptr base_addr = ctrl_p->config.base_addr;
    sdmmc_err_t ret = SDMMC_OK;

    memset(&cmd_data, 0 , sizeof(cmd_data));
    memset(&trans_data, 0, sizeof(trans_data));

    sdmmc_host_set_cmd_flag(cmdinfo, &cmd_data, &trans_data);

    if (FSDMMC_SUCCESS == FSdmmcPollTransfer(ctrl_p, &cmd_data))
        sdmmc_host_get_cmd_resp(base_addr, &cmd_data, cmdinfo);
    else
        ret = SDMMC_FAIL;

    return ret;
}

static sdmmc_err_t sdmmc_host_deinit(void)
{
    if (FALSE == init_ok)
    {
        return SDMMC_ERR_NOT_READY;
    }

    FSdmmc *ctrl_p = &s_host_p[s_slot_id]->ctrl;
    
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

static void sdmmc_host_card_remove_cb(void *para)
{
    FASSERT(para);
    FSdmmc *instance_p = (FSdmmc *)para;

    printf("card removed !!!\r\n");
}

static void sdmmc_host_cmd_done_cb(void *para)
{
    FASSERT(para);
    FSdmmc *instance_p = (FSdmmc *)para;

    cmd_done = TRUE;
}


static void sdmmc_host_cmd_error_cb(void *para)
{
    FASSERT(para);
    FSdmmc *instance_p = (FSdmmc *)para;

    cmd_done = TRUE;
    cmd_error = 1;
}

static void sdmmc_host_data_done_cb(void *para)
{
    FASSERT(para);
    FSdmmc *instance_p = (FSdmmc *)para;

    data_done = TRUE;
}

static void sdmmc_host_data_error_cb(void *para)
{
    FASSERT(para);
    FSdmmc *instance_p = (FSdmmc *)para;

    data_done = TRUE;
    data_error = 1;
}

static sdmmc_err_t sdmmc_host_setup_interrupt(FSdmmc *instance_p)
{
    FASSERT(instance_p);
    FSdmmcConfig *config_p = &instance_p->config;
    uintptr base_addr = config_p->base_addr;
    u32 reg_val;

    /* disable all interrupt */
    FSdmmcSetInterruptMask(base_addr, FSDMMC_CMD_INTR, FSDMCC_NORMAL_INT_ALL_BITS, FALSE);
    FSdmmcSetInterruptMask(base_addr, FSDMMC_ERROR_INTR, FSDMMC_ERROR_INT_ALL_BITS, FALSE);
    FSdmmcSetInterruptMask(base_addr, FSDMMC_DMA_BD_INTR, FSDMMC_BD_ISR_ALL_BITS, FALSE);

    /* clear interrupt status */
    FSdmmcClearNormalInterruptStatus(base_addr);
    FSdmmcClearErrorInterruptStatus(base_addr);
    FSdmmcClearBDInterruptStatus(base_addr);

    /* register intr, attach interrupt handler */
    InterruptSetPriority(config_p->irq_num[FSDMMC_CMD_INTR], 0);
    InterruptSetPriority(config_p->irq_num[FSDMMC_ERROR_INTR], 0);
    InterruptSetPriority(config_p->irq_num[FSDMMC_DMA_BD_INTR], 0);

    InterruptInstall(config_p->irq_num[FSDMMC_CMD_INTR], FSdmmcCmdInterrupHandler, instance_p, "FSDMMC-CMD");
    InterruptInstall(config_p->irq_num[FSDMMC_ERROR_INTR], FSdmmcErrInterrupHandler, instance_p, "FSDMMC-ERR");
    InterruptInstall(config_p->irq_num[FSDMMC_DMA_BD_INTR], FSdmmcDmaInterrupHandler, instance_p, "FSDMMC-DMA");

    /* umask and enable fsdio interrupt */
    InterruptUmask(config_p->irq_num[FSDMMC_CMD_INTR]);
    InterruptUmask(config_p->irq_num[FSDMMC_ERROR_INTR]);
    InterruptUmask(config_p->irq_num[FSDMMC_DMA_BD_INTR]);

    /* enable some interrupts */
    FSdmmcSetInterruptMask(base_addr, FSDMMC_CMD_INTR, FSDMCC_NORMAL_INT_ALL_BITS, TRUE);
    FSdmmcSetInterruptMask(base_addr, FSDMMC_ERROR_INTR, FSDMMC_ERROR_INT_ALL_BITS, TRUE);
    FSdmmcSetInterruptMask(base_addr, FSDMMC_DMA_BD_INTR, FSDMMC_BD_ISR_ALL_BITS, TRUE);

    /* register interrupt event handler */
    FSdmmcRegisterInterruptHandler(instance_p, FSDMMC_EVT_CARD_REMOVED, sdmmc_host_card_remove_cb);
    FSdmmcRegisterInterruptHandler(instance_p, FSDMMC_EVT_CMD_DONE, sdmmc_host_cmd_done_cb);
    FSdmmcRegisterInterruptHandler(instance_p, FSDMMC_EVT_CMD_ERROR, sdmmc_host_cmd_error_cb);
    FSdmmcRegisterInterruptHandler(instance_p, FSDMMC_EVT_CMD_RESP_ERROR, sdmmc_host_cmd_error_cb);
    FSdmmcRegisterInterruptHandler(instance_p, FSDMMC_EVT_DATA_READ_DONE, sdmmc_host_data_done_cb);
    FSdmmcRegisterInterruptHandler(instance_p, FSDMMC_EVT_DATA_WRITE_DONE, sdmmc_host_data_done_cb);
    FSdmmcRegisterInterruptHandler(instance_p, FSDMMC_EVT_DATA_ERROR, sdmmc_host_data_error_cb);

    return FSDMMC_SUCCESS;
}

sdmmc_err_t sdmmc_host_config(sdmmc_instance_t *instance_p, u32 slot)
{
    FASSERT(instance_p);
    FASSERT(slot < FSDMMC_HOST_INSTANCE_NUM);

    FSdmmc *ctrl_p = &instance_p->ctrl;
    sdmmc_card_t *card_p = &instance_p->card;
    sdmmc_host_t *host_p = &instance_p->host;
    FError result = FSDMMC_SUCCESS;

    /* attach ctrl && card block to host */
    s_slot_id = slot;
    s_host_p[s_slot_id] = instance_p;

    /* init sdmmc host */
    host_p->flags |= SDMMC_HOST_FLAG_4BIT;
    host_p->flags &= ~SDMMC_HOST_FLAG_DDR;
    host_p->flags &= ~SDMMC_HOST_FLAG_SPI;
    host_p->flags &= ~SDMMC_HOST_FLAG_SDIO;
    host_p->slot = slot;
    host_p->max_freq_khz = SDMMC_FREQ_DEFAULT;
    host_p->io_voltage = 3.3f;
    host_p->command_timeout_ms = 0;

    /* work in poll mode or interrupt mode */
    if (FSDMMC_POLL_MODE & instance_p->flags)
    {
        irq_enable = FALSE;
    }
    else
    {
        irq_enable = TRUE;
    }
    host_p->command_timeout_ms = 5000; /* 5000ms */

    FSDMMC_INFO("slot: %d, flags: 0x%x, freq: %dkHz", 
                host_p->slot, host_p->flags, host_p->max_freq_khz);

    /* register sdmmc host ops */
    host_p->init = sdmmc_host_init;
    host_p->set_bus_width = sdmmc_host_set_bus_width;
    host_p->get_bus_width = sdmmc_host_get_slot_width;
    host_p->set_bus_ddr_mode = sdmmc_host_set_bus_ddr_mode;
    host_p->set_card_clk = sdmmc_host_set_card_clk;
    
    /* use interrupt or poll mode transaction */
    if (irq_enable)
    {
        host_p->do_transaction = sdmmc_host_do_transaction_irq;
    }
    else
    {
        host_p->do_transaction = sdmmc_host_do_transaction_poll;
    }

    host_p->deinit = sdmmc_host_deinit;
    host_p->io_int_enable = sdmmc_host_io_int_enable;
    host_p->io_int_wait = sdmmc_host_io_int_wait; 

    return SDMMC_OK;
}

sdmmc_err_t sdmmc_host_init(void)
{
    sdmmc_err_t ret = SDMMC_OK;
    u32 slot = s_slot_id;
    FError result = FSDMMC_SUCCESS;
    sdmmc_instance_t *instance_p = s_host_p[s_slot_id];
    FSdmmc *ctrl_p = &instance_p->ctrl;
    sdmmc_card_t *card_p = &instance_p->card;
    uintptr base_addr;

    if (SDMMC_OK != sdmmc_init_memory_pool())
    {
        FSDMMC_ERROR("sdmmc memory pool init failed");
        return SDMMC_FAIL;
    }

    memset(&sdmmc_config, 0, sizeof(sdmmc_config));
    sdmmc_config = *FSdmmcLookupConfig(slot);

    /* init sdmmc ctrl */
    memset(ctrl_p, 0, sizeof(*ctrl_p));
    result = FSdmmcCfgInitialize(ctrl_p, &sdmmc_config);
    if (FSDMMC_SUCCESS != result)
    {
        FSDMMC_ERROR("sdmmc ctrl init failed");
        return SDMMC_FAIL;        
    }

    /* init sdmmc interrupt */
    if (irq_enable)
    {
        result = sdmmc_host_setup_interrupt(ctrl_p);
        if (FSDMMC_SUCCESS != result)
        {
            FSDMMC_ERROR("sdmmc ctrl init interrupt failed");
            return SDMMC_FAIL;        
        }        
    }

    /* setup probing freq 400kHz */
    base_addr = ctrl_p->config.base_addr;
    result = FSdmmcSetCardClk(base_addr, SDMMC_FREQ_PROBING * 1000);
    if (FSDMMC_SUCCESS != result)
    {
        FSDMMC_ERROR("sdmmc ctrl set probe clk failed");
        return SDMMC_FAIL;        
    }

    /* init card */
    memset(card_p, 0, sizeof(*card_p));
    ret = sdmmc_card_init(&instance_p->host, card_p);
    if (SDMMC_OK != ret)
    {
        FSDMMC_ERROR("card init failed: 0x%x", ret);
        return ret;
    }

    /* detect card existence */
    if (FALSE == FSdmmcCheckIfCardExists(base_addr))
    {
        FSDMMC_ERROR("card not exist");
        return SDMMC_FAIL;
    }

    sdmmc_card_print_info(stdout, card_p);
    return ret;
}

sdmmc_err_t sdmmc_host_read_sectors(sdmmc_instance_t *host_p, u32 start_sector, u32 sector_num, u8 *buf_p)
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
        cnt = (blks > SDMMC_MAX_BLK_TRANS) ? SDMMC_MAX_BLK_TRANS : blks;
        ret = sdmmc_read_sectors(card_p, buf_p, blk_idx, cnt);
        if (SDMMC_OK != ret)
            break;

        blks -= cnt;
        blk_idx += cnt;
        blk_buf_p += cnt * SDMMC_MAX_BLK_TRANS;
    }

    return ret;
}

sdmmc_err_t sdmmc_host_write_sectors(sdmmc_instance_t *host_p, u32 start_sector, u32 sector_num, const u8 *buf_p)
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
        cnt = (blks > SDMMC_MAX_BLK_TRANS) ? SDMMC_MAX_BLK_TRANS : blks;
        ret = sdmmc_write_sectors(card_p, buf_p, blk_idx, cnt);
        if (SDMMC_OK != ret)
            break;

        blks -= cnt;
        blk_idx += cnt;
        blk_buf_p += cnt * SDMMC_MAX_BLK_TRANS;
    }

    return ret;
}
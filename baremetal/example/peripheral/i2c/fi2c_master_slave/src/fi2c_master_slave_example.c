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
 * FilePath: fi2c_master_slave_example.c
 * Date: 2022-02-10 14:53:41
 * LastEditTime: 2022-02-17 17:41:20
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include <string.h>
#include <stdio.h>
#include "parameters.h"
#include "kernel.h"
#include "ft_types.h"
#include "ft_debug.h"
#include "fpinctrl.h"
#include "fsleep.h"
#include "fi2c.h"
#include "fi2c_hw.h"
#include "interrupt.h"
#include "fi2c_slave_example.h"

/***************** Macros (Inline Functions) Definitions *********************/
#define FI2CSLVAE_DEBUG_TAG "I2C-MASTER-SLAVE"
#define FI2CSLVAE_ERROR(format, ...)   FT_DEBUG_PRINT_E(FI2CSLVAE_DEBUG_TAG, format, ##__VA_ARGS__)
#define FI2CSLVAE_WARN(format, ...)    FT_DEBUG_PRINT_W(FI2CSLVAE_DEBUG_TAG, format, ##__VA_ARGS__)
#define FI2CSLVAE_INFO(format, ...)    FT_DEBUG_PRINT_I(FI2CSLVAE_DEBUG_TAG, format, ##__VA_ARGS__)
#define FI2CSLVAE_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FI2CSLVAE_DEBUG_TAG, format, ##__VA_ARGS__)

static FI2c master_device;
typedef struct
{
    FI2c device;
    boolean first_write;
    u32 buff_idx;
    u8 buff[IO_BUF_LEN];
} FI2cSlaveData;

FI2cSlaveData slave;

void FI2cSlaveCb(void *instance_p, void *para, u32 evt)
{
    FI2cSlaveData *slave_p = &slave;
    u8 *val = (u8 *)para;
    /*
    *Do not increment buffer_idx here,because we set maximum lenth is IO_BUF_LEN
    */
    if(slave_p->buff_idx >= IO_BUF_LEN)
        slave_p->buff_idx = slave_p->buff_idx % IO_BUF_LEN;
    switch (evt)
    {
        case FI2C_EVT_SLAVE_WRITE_RECEIVED:
            if (slave_p->first_write)
            {
                slave_p->buff_idx = *val;
                slave_p->first_write = FALSE;
            }
            else
            {
                slave_p->buff[slave_p->buff_idx++] = *val;
            }

            break;
        case FI2C_EVT_SLAVE_READ_PROCESSED:
            /* The previous byte made it to the bus, get next one */
            slave_p->buff_idx++;
            /* fallthrough */
            break;
        case FI2C_EVT_SLAVE_READ_REQUESTED:
            *val = slave_p->buff[slave_p->buff_idx++];
            break;
        case FI2C_EVT_SLAVE_STOP:
        case FI2C_EVT_SLAVE_WRITE_REQUESTED:
            slave_p->first_write = TRUE;
            break;
        default:
            break;
    }

    return;
}

void FI2cSlaveWriteReceived(void *instance_p, void *para)
{
    FI2cSlaveCb(instance_p, para, FI2C_EVT_SLAVE_WRITE_RECEIVED);
}

void FI2cSlaveReadProcessed(void *instance_p, void *para)
{
    FI2cSlaveCb(instance_p, para, FI2C_EVT_SLAVE_READ_PROCESSED);
}

void FI2cSlaveReadRequest(void *instance_p, void *para)
{
    FI2cSlaveCb(instance_p, para, FI2C_EVT_SLAVE_READ_REQUESTED);
}

void FI2cSlaveStop(void *instance_p, void *para)
{
    FI2cSlaveCb(instance_p, para, FI2C_EVT_SLAVE_STOP);
}

void FI2cSlaveWriteRequest(void *instance_p, void *para)
{
    FI2cSlaveCb(instance_p, para, FI2C_EVT_SLAVE_WRITE_REQUESTED);
}

static void FI2cSlaveSetIoMux(u32 instance_id)
{
    FPinIndex sclpad_off, sdapad_off;
    FPinFunc scl_fun, sda_fun;

    switch (instance_id)
    {
#if defined(CONFIG_TARGET_E2000D)
    case I2C_INSTANCE_0:
        FPinSetFunc(FIOPAD_AR55_PAD, FPIN_FUNC3);
        FPinSetFunc(FIOPAD_AU55_PAD, FPIN_FUNC3);
        break;
    default:
        FASSERT(0);
        break;
    }
#endif
#if defined(CONFIG_TARGET_E2000Q)
    case I2C_INSTANCE_0:
        FPinSetFunc(FIOPAD_AR59_PAD, FPIN_FUNC0);
        FPinSetFunc(FIOPAD_AU59_PAD, FPIN_FUNC0);
        break;
    default:
        FASSERT(0);
        break;
    }   
#endif
#if defined(CONFIG_TARGET_E2000S)
    case I2C_INSTANCE_0:
        FPinSetFunc(FIOPAD_N49_PAD, FPIN_FUNC3);
        FPinSetFunc(FIOPAD_J49_PAD, FPIN_FUNC3);
        break;
    case I2C_INSTANCE_1:
        FPinSetFunc(FIOPAD_J31_PAD, FPIN_FUNC4);
        FPinSetFunc(FIOPAD_L33_PAD, FPIN_FUNC4);
        break;
    case I2C_INSTANCE_2:
        FPinSetFunc(FIOPAD_N23_PAD, FPIN_FUNC2);
        FPinSetFunc(FIOPAD_L25_PAD, FPIN_FUNC2);
        break;
    default:
        FASSERT(0);
        break;
    }
#endif
#if defined(CONFIG_TARGET_D2000) || defined(CONFIG_TARGET_F2000_4)
    case I2C_INSTANCE_0: 
        sclpad_off = FIOCTRL_I2C0_SCL_PAD; /* i2c0-scl: func 0 */
        sdapad_off = FIOCTRL_I2C0_SDA_PAD; /* i2c0-sda: func 0 */
        scl_fun = FPIN_FUNC0;
        sda_fun = FPIN_FUNC0;
        break;
    case I2C_INSTANCE_1:
        sclpad_off = FIOCTRL_ALL_PLL_LOCK_PAD; /* i2c1-scl: func 2 */
        sdapad_off = FIOCTRL_CRU_CLK_OBV_PAD; /* i2c1-sda: func 2 */
        scl_fun = FPIN_FUNC2;
        sda_fun = FPIN_FUNC2;
        break;
    case I2C_INSTANCE_2:
        sclpad_off = FIOCTRL_SWDO_SWJ_PAD; /* i2c2-scl: func 2 */
        sdapad_off = FIOCTRL_TDO_SWJ_IN_PAD; /* i2c2-sda: func 2 */
        scl_fun = FPIN_FUNC2;
        sda_fun = FPIN_FUNC2;
        break;
    case I2C_INSTANCE_3:
        sclpad_off = FIOCTRL_HDT_MB_DONE_STATE_PAD; /* i2c3-scl: func 2 */
        sdapad_off = FIOCTRL_HDT_MB_FAIL_STATE_PAD; /* i2c3-sda: func 2 */
        scl_fun = FPIN_FUNC2;
        sda_fun = FPIN_FUNC2;
        break;
    default:
        FASSERT(0);
        break;
    }
    FPinSetFunc(sclpad_off, scl_fun);
    FPinSetFunc(sdapad_off, sda_fun);
#endif
}

int FI2cSlaveInit(u32 instance_id,u32 address,u32 speed_rate)
{
    FI2cConfig input_cfg;
    const FI2cConfig *config_p = NULL;
    FI2cSlaveData *slave_p = &slave;
    FI2c *instance_p = &slave_p->device;
    FError status = FI2C_SUCCESS;

    memset(slave_p, 0, sizeof(*slave_p));
    slave_p->first_write = TRUE;

    /* Lookup default configs by instance id */
    config_p = FI2cLookupConfig(instance_id);
    if (NULL == config_p)
    {
        FI2CSLVAE_ERROR("config of i2c instance %d non found\r\n", instance_id);
        return FI2C_ERR_INVAL_PARM;
    }

    /* Modify configuration */
    input_cfg = *config_p;
    input_cfg.work_mode = FI2C_SLAVE;
    input_cfg.slave_addr = address; /* just assign one address as id */
    input_cfg.speed_rate = speed_rate;

    /* Setup iomux */
    FI2cSlaveSetIoMux(instance_id);

    /* Initialization */
    status = FI2cCfgInitialize(instance_p, &input_cfg);
    if (FI2C_SUCCESS != status)
    {
        FI2CSLVAE_ERROR("init i2c slave failed, ret: 0x%x\r\n", status);
        return status;
    }

    FI2cSlaveRegisterIntrHandler(instance_p, FI2C_EVT_SLAVE_WRITE_RECEIVED, FI2cSlaveWriteReceived);
    FI2cSlaveRegisterIntrHandler(instance_p, FI2C_EVT_SLAVE_READ_PROCESSED, FI2cSlaveReadProcessed);
    FI2cSlaveRegisterIntrHandler(instance_p, FI2C_EVT_SLAVE_READ_REQUESTED, FI2cSlaveReadRequest);
    FI2cSlaveRegisterIntrHandler(instance_p, FI2C_EVT_SLAVE_STOP, FI2cSlaveStop);
    FI2cSlaveRegisterIntrHandler(instance_p, FI2C_EVT_SLAVE_WRITE_REQUESTED, FI2cSlaveWriteRequest);
    
    /* umask i2c irq */
    InterruptSetPriority(config_p->irq_num, config_p->irq_prority);
    /* register intr callback */
    InterruptInstall(config_p->irq_num,FI2cSlaveIntrHandler,instance_p,"fi2cslave");
    /* slave mode intr set */
    status = FI2cSlaveSetupIntr(instance_p);
    /* enable irq */
    InterruptUmask(config_p->irq_num);
    
    if (FI2C_SUCCESS != status)
    {
        FI2CSLVAE_ERROR("setup i2c slave intrrupt failed, ret: 0x%x\r\n", status);
        return status;
    }

    return status;
}

int FI2cMasterInit(u32 address, u32 instance_id, u32 speed_rate)
{
    FI2cConfig input_cfg;
    const FI2cConfig *config_p = NULL;
    FI2c *instance_p = &master_device;
    FError status = FI2C_SUCCESS;

    memset(instance_p, 0, sizeof(*instance_p));

    /* Lookup default configs by instance id */
    config_p = FI2cLookupConfig(instance_id);
    if (NULL == config_p)
    {
        FI2CSLVAE_ERROR("config of i2c instance %d non found", instance_id);
        return FI2C_ERR_INVAL_PARM;
    }

    /* Modify configuration */
    input_cfg = *config_p;
    input_cfg.slave_addr = address;
    input_cfg.speed_rate = speed_rate;

    /* Setup iomux */
    FI2cSlaveSetIoMux(instance_id);
    /* Initialization */
    status = FI2cCfgInitialize(instance_p, &input_cfg);

    /*  callback function for FI2C_MASTER_INTR_EVT interrupt  */
    instance_p->master_evt_handlers[FI2C_EVT_MASTER_TRANS_ABORTED] = NULL;
    instance_p->master_evt_handlers[FI2C_EVT_MASTER_READ_DONE] = NULL;
    instance_p->master_evt_handlers[FI2C_EVT_MASTER_WRITE_DONE] = NULL;
    
    if (FI2C_SUCCESS != status)
    {
        FI2CSLVAE_ERROR("init i2c master failed, ret: 0x%x", status);
        return status;
    }

    printf("Set target slave_addr: 0x%x with i2c-%d\r\n", input_cfg.slave_addr, instance_id);
    return status;
}

int FI2cMasterwrite(const u8 *buf_p, u32 buf_len, u32 inchip_offset)
{
    FError status = FI2C_SUCCESS;
    FI2c *instance_p = &master_device;
    
    if (buf_len < IO_BUF_LEN && inchip_offset < IO_BUF_LEN)
    {
        /* code */
        if((IO_BUF_LEN - inchip_offset) < buf_len)
        {
            FI2CSLVAE_ERROR("write to eeprom failed, out of eeprom size.");
            return FI2C_ERR_INVAL_PARM;
        }
    }
    else
    {
        FI2CSLVAE_ERROR("write to eeprom failed, out of eeprom size.");
        return FI2C_ERR_INVAL_PARM;
    }

    status = FI2cMasterWritePoll(instance_p, inchip_offset, VIRTUAL_EEPROM_MEM_BYTE_LEN, buf_p, buf_len);

    if (FI2C_SUCCESS != status)
    {
        FI2CSLVAE_ERROR("write to eeprom failed, ret: 0x%x", status);
        return status;
    }
    
    return status;
}

int FI2cMasterRead(u8 *buf_p, u32 buf_len, u32 inchip_offset)
{
    FI2c *instance_p = &master_device;
    FError status = FI2C_SUCCESS;
    FASSERT(buf_len);

    memset(buf_p,0,buf_len);
    status = FI2cMasterReadPoll(instance_p,
                                inchip_offset,
                                VIRTUAL_EEPROM_MEM_BYTE_LEN,
                                buf_p,
                                buf_len);
    return status;
}

int FI2cSlaveDeinit(void)
{
    FI2c *instance_p = &slave.device;
    InterruptMask(instance_p->config.irq_num);
    FI2cDeInitialize(instance_p);
    return FT_SUCCESS;
}

int FI2cMasterDeinit(void)
{
    FI2c *instance_p = &master_device;
    FI2cDeInitialize(instance_p);
    return FT_SUCCESS;
}

int FI2cSlaveDump(void)
{
    FI2cSlaveData *slave_p = &slave;
    printf("buf size: %d, buf idx: %d\r\n", sizeof(slave_p->buff), slave_p->buff_idx);
    FtDumpHexByte(slave_p->buff, IO_BUF_LEN);
    return FT_SUCCESS;
}
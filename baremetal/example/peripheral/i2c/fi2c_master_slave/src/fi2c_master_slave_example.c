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
#include "cpu_info.h"
#include "sdkconfig.h"
#include "fi2c_master_slave_example.h"
#if defined(CONFIG_TARGET_E2000)
FMioCtrl i2c_master;
FMioCtrl i2c_slave;
#endif
/***************** Macros (Inline Functions) Definitions *********************/
#define FI2CSLVAE_DEBUG_TAG "I2C-MASTER-SLAVE"
#define FI2CSLVAE_ERROR(format, ...)   FT_DEBUG_PRINT_E(FI2CSLVAE_DEBUG_TAG, format, ##__VA_ARGS__)
#define FI2CSLVAE_WARN(format, ...)    FT_DEBUG_PRINT_W(FI2CSLVAE_DEBUG_TAG, format, ##__VA_ARGS__)
#define FI2CSLVAE_INFO(format, ...)    FT_DEBUG_PRINT_I(FI2CSLVAE_DEBUG_TAG, format, ##__VA_ARGS__)
#define FI2CSLVAE_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FI2CSLVAE_DEBUG_TAG, format, ##__VA_ARGS__)

static FI2c master_device;

typedef struct data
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

static void FI2cMasterSlaveSetIoMux(u32 instance_id)
{
    FPinIndex sclpad_off, sdapad_off;
    FPinFunc scl_fun, sda_fun;

#if defined(CONFIG_TARGET_D2000) || defined(CONFIG_TARGET_F2000_4)
    switch (instance_id)
    {
        case I2C_INSTANCE_0: 
            FPinSetFunc(FIOCTRL_I2C0_SCL_PAD, FPIN_FUNC0);
            FPinSetFunc(FIOCTRL_I2C0_SDA_PAD, FPIN_FUNC0);
            break;
        case I2C_INSTANCE_1:
            FPinSetFunc(FIOCTRL_ALL_PLL_LOCK_PAD, FPIN_FUNC2);
            FPinSetFunc(FIOCTRL_CRU_CLK_OBV_PAD, FPIN_FUNC2);
            break;
        case I2C_INSTANCE_2:
            FPinSetFunc(FIOCTRL_SWDO_SWJ_PAD, FPIN_FUNC2);
            FPinSetFunc(FIOCTRL_TDO_SWJ_IN_PAD, FPIN_FUNC2);
            break;
        case I2C_INSTANCE_3:
            FPinSetFunc(FIOCTRL_HDT_MB_DONE_STATE_PAD, FPIN_FUNC2);
            FPinSetFunc(FIOCTRL_HDT_MB_FAIL_STATE_PAD, FPIN_FUNC2);
            break;
        default:
            FASSERT(0);
            break;
    }
#endif

}

FError FI2cSlaveInit(u32 instance_id,u32 address,u32 speed_rate)
{
    FI2cConfig input_cfg;
    const FI2cConfig *config_p = NULL;
    FI2cSlaveData *slave_p = &slave;
    FI2c *instance_p = &slave_p->device;
    FError status = FI2C_SUCCESS;

    memset(slave_p, 0, sizeof(*slave_p));
    slave_p->first_write = TRUE;
    
#if defined(CONFIG_TARGET_E2000S) || defined(CONFIG_TARGET_E2000D)
    FMioCtrl *pctrl = &i2c_slave;
    const FMioConfig *mioconfig_p ;

    /* Lookup default configs by instance id */
    config_p = FI2cLookupConfig(0);

    /* Setup iomux */
    mioconfig_p = FMioLookupConfig(instance_id);
    if (NULL == mioconfig_p)
    {
        FI2CSLVAE_ERROR("config of mio_i2c instance %d non found\r\n", instance_id);
        return FI2C_ERR_INVAL_PARM;
    }
    pctrl->config = *mioconfig_p;
    status = FMioFuncInit(pctrl, FMIO_FUNC_SET_I2C);
    if(status != FT_SUCCESS)
    {
        FI2CSLVAE_ERROR("Mio I2c initialize is error.\r\n ");
        return ERR_GENERAL;
    }

    /* Modify configuration */
    input_cfg = *config_p;
    input_cfg.work_mode = FI2C_SLAVE;
    input_cfg.slave_addr = address; /* just assign one address as id */
    input_cfg.speed_rate = speed_rate;
    input_cfg.instance_id = i2c_slave.config.instance_id;
    input_cfg.base_addr = i2c_slave.config.func_base_addr;
    input_cfg.irq_num = i2c_slave.config.irq_num;
    printf("id:%d,base:0x%x,irq:%d.\r\n", input_cfg.instance_id, input_cfg.base_addr, input_cfg.irq_num);
    FIOPadSetMioMux(i2c_slave.config.instance_id);
#endif
#if defined(CONFIG_TARGET_D2000) || defined(CONFIG_TARGET_F2000_4)
    /* Lookup default configs by instance id */
    config_p = FI2cLookupConfig(instance_id);
    if (NULL == config_p)
    {
        FI2CSLVAE_ERROR("config of i2c instance %d non found\r\n", instance_id);
        return FI2C_ERR_INVAL_PARM;
    }

        /* Setup iomux */
    FI2cMasterSlaveSetIoMux(instance_id);

    /* Modify configuration */
    input_cfg = *config_p;
    input_cfg.work_mode = FI2C_SLAVE;
    input_cfg.slave_addr = address; /* just assign one address as id */
    input_cfg.speed_rate = speed_rate;
#endif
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

    u32 cpu_id;
    GetCpuId(&cpu_id);
    printf("!!!!cpu_id is cpu_id %d \r\n",cpu_id);
    InterruptSetTargetCpus(input_cfg.irq_num, cpu_id);
    
    /* umask i2c irq */
    InterruptSetPriority(input_cfg.irq_num, input_cfg.irq_prority);
    /* register intr callback */
    InterruptInstall(input_cfg.irq_num,FI2cSlaveIntrHandler,instance_p,"fi2cslave");
    /* slave mode intr set */
    status = FI2cSlaveSetupIntr(instance_p);
    /* enable irq */
    InterruptUmask(input_cfg.irq_num);
    
    if (FI2C_SUCCESS != status)
    {
        FI2CSLVAE_ERROR("setup i2c slave intrrupt failed, ret: 0x%x\r\n", status);
        return status;
    }

    return status;
}

FError FI2cMasterInit(u32 address, u32 instance_id, u32 speed_rate)
{
    FI2cConfig input_cfg;
    const FI2cConfig *config_p = NULL;
    FI2c *instance_p = &master_device;
    FError status = FI2C_SUCCESS;

    memset(instance_p, 0, sizeof(*instance_p));

#if defined(CONFIG_TARGET_E2000S) || defined(CONFIG_TARGET_E2000D)
    FMioCtrl *pctrl = &i2c_master;
    const FMioConfig *mioconfig_p ;

    /* Lookup default configs by instance id */
    config_p = FI2cLookupConfig(0);

    /* Setup iomux */
    mioconfig_p = FMioLookupConfig(instance_id);
    if (NULL == mioconfig_p)
    {
        FI2CSLVAE_ERROR("config of mio_i2c instance %d non found\r\n", instance_id);
        return FI2C_ERR_INVAL_PARM;
    }
    pctrl->config = *mioconfig_p;
    status = FMioFuncInit(pctrl, FMIO_FUNC_SET_I2C);
    if(status != FT_SUCCESS)
    {
        FI2CSLVAE_ERROR("Mio I2c initialize is error.\r\n ");
        return ERR_GENERAL;
    }

    /* Modify configuration */
    input_cfg = *config_p;
    input_cfg.slave_addr = address;
    input_cfg.speed_rate = speed_rate;
    input_cfg.instance_id = i2c_master.config.instance_id;
    input_cfg.base_addr = i2c_master.config.func_base_addr;
    input_cfg.irq_num = i2c_master.config.irq_num;
    printf("id:%d,base:0x%x,irq:%d.\r\n", input_cfg.instance_id, input_cfg.base_addr, input_cfg.irq_num);
    FIOPadSetMioMux(input_cfg.instance_id);
#endif
#if defined(CONFIG_TARGET_D2000) || defined(CONFIG_TARGET_F2000_4)
    /* Lookup default configs by instance id */
    config_p = FI2cLookupConfig(instance_id);
    if (NULL == config_p)
    {
        FI2CSLVAE_ERROR("config of i2c instance %d non found", instance_id);
        return FI2C_ERR_INVAL_PARM;
    }

    /* Setup iomux */
    FI2cMasterSlaveSetIoMux(instance_id);

    /* Modify configuration */
    input_cfg = *config_p;
    input_cfg.slave_addr = address;
    input_cfg.speed_rate = speed_rate;
#endif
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

FError FI2cMasterwrite(const u8 *buf_p, u32 buf_len, u32 inchip_offset)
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

FError FI2cMasterRead(u8 *buf_p, u32 buf_len, u32 inchip_offset)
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

FError FI2cSlaveDeinit(void)
{
#if defined(CONFIG_TARGET_E2000S) || defined(CONFIG_TARGET_E2000D)
    FError status = FI2C_SUCCESS;
    /*deinit mio*/
    FMioCtrl *pctrl = &i2c_slave;
    status = FMioFuncDeinit(pctrl);
    if(status != FT_SUCCESS)
    {
        FI2CSLVAE_ERROR("MIO I2c deinit is error.\r\n ");
        return status;
    }
#endif
    FI2c *instance_p = &slave.device;
    InterruptMask(instance_p->config.irq_num);
    FI2cDeInitialize(instance_p);
    return FT_SUCCESS;
}

FError FI2cMasterDeinit(void)
{
#if defined(CONFIG_TARGET_E2000S) || defined(CONFIG_TARGET_E2000D)
    FError status = FI2C_SUCCESS;
    /*deinit mio*/
    FMioCtrl *pctrl = &i2c_master;
    status = FMioFuncDeinit(pctrl);
    if(status != FT_SUCCESS)
    {
        FI2CSLVAE_ERROR("MIO I2c deinit is error.\r\n ");
        return status;
    }
#endif
    FI2c *instance_p = &master_device;
    FI2cDeInitialize(instance_p);
    return FT_SUCCESS;
}

FError FI2cSlaveDump(void)
{
    FI2cSlaveData *slave_p = &slave;
    printf("buf size: %d, buf idx: %d\r\n", sizeof(slave_p->buff), slave_p->buff_idx);
    FtDumpHexByte(slave_p->buff, IO_BUF_LEN);
    return FT_SUCCESS;
}
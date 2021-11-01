/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-10-25 10:56:28
 * @LastEditTime: 2021-10-29 15:12:25
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#include <string.h>
#include <stdio.h>
#include "parameters.h"
#include "kernel.h"
#include "ft_types.h"
#include "ft_debug.h"
#include "fsleep.h"
#include "fi2c.h"
#include "f_iomux.h"
#include "fi2c_slave_example.h"

#define IO_BUF_LEN 64
typedef struct
{
    FI2c device;
    boolean first_write;
    u8 buff_idx;
    u8 buff[64];
} FI2cSlaveData;

FI2cSlaveData slave;

void FI2cSlaveCb(void *instance_p, void *para, u32 evt)
{
    FI2cSlaveData *slave_p = &slave;
    u8 *val = (u8 *)para;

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
    case FI2C_EVT_SLAVE_READ_REQUESTED:
        *val = slave_p->buff[slave_p->buff_idx];
        /*
         * Do not increment buffer_idx here, because we don't know if
         * this byte will be actually used. Read Linux I2C slave docs
         * for details.
         */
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
/* i2c io mux */
#define I2C_0_SCL_MUX       IOMUX_I2C_0_SCL_PAD
#define I2C_0_SDA_MUX       IOMUX_I2C_0_SDA_PAD
#define I2C_0_SCL_FUN       FUN0
#define I2C_0_SDA_FUN       FUN0

#define I2C_1_SCL_MUX       IOMUX_ALL_PLL_LOCK_PAD
#define I2C_1_SDA_MUX       IOMUX_ALL_PLL_LOCK_PAD
#define I2C_1_SCL_FUN       FUN2
#define I2C_1_SDA_FUN       FUN2

#define I2C_2_SCL_MUX       IOMUX_SWDO_SWJ_PAD
#define I2C_2_SDA_MUX       IOMUX_TDO_SWJ_PAD
#define I2C_2_SCL_FUN       FUN2
#define I2C_2_SDA_FUN       FUN2

#define I2C_3_SCL_MUX       IOMUX_HDT_MB_DONE_STATE_PAD
#define I2C_3_SDA_MUX       IOMUX_HDT_MB_FAIL_STATE_PAD
#define I2C_3_SCL_FUN       FUN2
#define I2C_3_SDA_FUN       FUN2

    int sclpad_off, sdapad_off;
    PadFun scl_fun, sda_fun;

    switch (instance_id)
    {
        case I2C_INSTANCE_0:
            sclpad_off = I2C_0_SCL_MUX;
            sdapad_off = I2C_0_SDA_MUX;
            scl_fun = I2C_0_SCL_FUN;
            sda_fun = I2C_0_SDA_FUN;
            break;
        case I2C_INSTANCE_1:
            sclpad_off = I2C_1_SCL_MUX;
            sdapad_off = I2C_1_SDA_MUX;
            scl_fun = I2C_1_SCL_FUN;
            sda_fun = I2C_1_SDA_FUN;
            break;
        case I2C_INSTANCE_2:
            sclpad_off = I2C_2_SCL_MUX;
            sdapad_off = I2C_2_SDA_MUX;
            scl_fun = I2C_2_SCL_FUN;
            sda_fun = I2C_2_SDA_FUN;
            break;
        case I2C_INSTANCE_3:
            sclpad_off = I2C_3_SCL_MUX;
            sdapad_off = I2C_3_SDA_MUX;
            scl_fun = I2C_3_SCL_FUN;
            sda_fun = I2C_3_SDA_FUN;
            break;
        default:
            FT_ASSERTVOID(0);
            break;
    }

    FIomuxSetFun(sclpad_off, scl_fun);
    FIomuxSetFun(sdapad_off, sda_fun);    
}

int FI2cSlaveInit(u32 instance_id)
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
        printf("config of i2c instance %d non found\r\n", instance_id);
        return -1;
    } 

    /* Modify configuration */
    input_cfg = *config_p;
    input_cfg.work_mode = FI2C_SLAVE;
    input_cfg.slave_addr = 0x28; /* just assign one address as id */
    input_cfg.slave_addr_len = 1;    
    input_cfg.speed_rate = FI2C_SPEED_STANDARD_RATE;

    /* Setup iomux */
    FI2cSlaveSetIoMux(instance_id);

    /* Initialization */
    status = FI2cCfgInitialize(instance_p, &input_cfg);
    if (FI2C_SUCCESS != status)
    {
        printf("init i2c slave failed, ret: 0x%x\r\n", status);
        return -2;
    }

    status = FI2cSlaveSetupIntrrupt(instance_p);
    if (FI2C_SUCCESS != status)
    {
        printf("setup i2c slave intrrupt failed, ret: 0x%x\r\n", status);
        return -3;
    }

    FI2cSlaveRegisterIntrruptHandler(instance_p, FI2C_EVT_SLAVE_WRITE_RECEIVED, FI2cSlaveWriteReceived);
    FI2cSlaveRegisterIntrruptHandler(instance_p, FI2C_EVT_SLAVE_READ_PROCESSED, FI2cSlaveReadProcessed);
    FI2cSlaveRegisterIntrruptHandler(instance_p, FI2C_EVT_SLAVE_READ_REQUESTED, FI2cSlaveReadRequest);
    FI2cSlaveRegisterIntrruptHandler(instance_p, FI2C_EVT_SLAVE_STOP, FI2cSlaveStop);
    FI2cSlaveRegisterIntrruptHandler(instance_p, FI2C_EVT_SLAVE_WRITE_REQUESTED, FI2cSlaveWriteRequest);

    return 0;
}

int FI2cSlaveDump(void)
{
    FI2cSlaveData *slave_p = &slave;

    printf("buf size: %d, buf idx: %d\r\n", sizeof(slave_p->buff), slave_p->buff_idx);
    FtDumpHexByte(slave_p->buff, IO_BUF_LEN);
}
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
 * FilePath: fi2c_eeprom_example.c
 * Date: 2022-02-10 14:53:41
 * LastEditTime: 2022-02-17 17:40:48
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
#include "fi2c_eeprom_example.h"
#include "fi2c.h"

static FI2c device;
#define IO_BUF_LEN 64
static u8 write_buf[IO_BUF_LEN] __attribute__((aligned(4)));
static u8 read_buf[IO_BUF_LEN] __attribute__((aligned(4)));

#define FI2C_DEBUG_TAG "EEPROM"
#define FI2C_ERROR(format, ...)   FT_DEBUG_PRINT_E(FI2C_DEBUG_TAG, format, ##__VA_ARGS__)
#define FI2C_INFO(format, ...)    FT_DEBUG_PRINT_I(FI2C_DEBUG_TAG, format, ##__VA_ARGS__)
#define FI2C_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FI2C_DEBUG_TAG, format, ##__VA_ARGS__)

static FError FI2cEepromWritePoll(FI2c *instance_p, u8 inchip_addr, const u8 *buf_p, size_t buf_len)
{
    FError status = FI2C_SUCCESS;
    const u32 trans_size = AT24C02_BLK_SIZE;
    const u32 trans_times = buf_len / trans_size;
    const u32 last_trans_len = buf_len % trans_size;
    u32 loop;

    for (loop = 0; loop < trans_times; loop++)
    {
        status = FI2cMasterWritePoll(instance_p,
                                     inchip_addr + loop * trans_size,
                                     buf_p + loop * trans_size,
                                     trans_size);
        if (FI2C_SUCCESS != status)
        {
            FI2C_ERROR("failed in loop %d buf %p ret 0x%x",
                        loop,
                        buf_p + loop * trans_size,
                        status);
            break;
        }
        else
        {
            FI2C_INFO("write loop %d buf %p", loop, buf_p + loop * trans_size);
        }
    }

    if (FI2C_SUCCESS != status)
        return status;

    if (0 != last_trans_len)
    {
        status = FI2cMasterWritePoll(instance_p,
                                     inchip_addr + trans_times * trans_size,
                                     buf_p + trans_times * trans_size,
                                     last_trans_len);

        if (FI2C_SUCCESS != status)
        {
            FI2C_ERROR("failed in last trans buf 0x%x, len %d",
                        buf_p + trans_times * trans_size,
                        last_trans_len);
        }
        else
        {
            FI2C_INFO("write final loop buf %p", buf_p + trans_times * trans_size);
        }
    }

    return status;
}

static FError FI2cEepromReadPoll(FI2c *instance_p, u8 inchip_addr, u8 *buf_p, size_t buf_len)
{
    FError status = FI2C_SUCCESS;
    const u32 trans_size = AT24C02_BLK_SIZE;
    const u32 trans_times = buf_len / trans_size;
    const u32 last_trans_len = buf_len % trans_size;
    u32 loop;

    for (loop = 0; loop < trans_times; loop++)
    {
        status = FI2cMasterReadPoll(instance_p,
                                    inchip_addr + loop * trans_size,
                                    buf_p + loop * trans_size,
                                    trans_size);
        if (FI2C_SUCCESS != status)
        {
            FI2C_ERROR("failed in loop %d buf 0x%x ret 0x%x",
                        loop,
                        buf_p + loop * trans_size,
                        status);
            return status;
        }
        else
        {
            FI2C_INFO("read loop %d buf %p", loop, buf_p + loop * trans_size);
        }
    }

    if (FI2C_SUCCESS != status)
        return status;

    if (0 != last_trans_len)
    {
        status = FI2cMasterReadPoll(instance_p,
                                    inchip_addr + trans_times * trans_size,
                                    buf_p + trans_times * trans_size,
                                    last_trans_len);

        if (FI2C_SUCCESS != status)
        {
            FI2C_ERROR("failed in last trans buf 0x%x, len %d",
                        buf_p + trans_times * trans_size,
                        last_trans_len);

            return status;
        }
        else
        {
            FI2C_INFO("read final loop buf %p", buf_p + trans_times * trans_size);
        }
    }

    return status;
}

static void FI2cEepromSetIoMux(u32 instance_id)
{
    FPinIndex sclpad_off, sdapad_off;
    FPinFunc scl_fun, sda_fun;

    switch (instance_id)
    {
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
}

int FI2cEepromInit(u32 instance_id, int speed_rate)
{
    FI2cConfig input_cfg;
    const FI2cConfig *config_p = NULL;
    FI2c *instance_p = &device;
    FError status = FI2C_SUCCESS;

    memset(instance_p, 0, sizeof(*instance_p));

    /* Lookup default configs by instance id */
    config_p = FI2cLookupConfig(instance_id);
    if (NULL == config_p)
    {
        FI2C_ERROR("config of i2c instance %d non found", instance_id);
        return -1;
    }

    /* Modify configuration */
    input_cfg = *config_p;
    input_cfg.slave_addr = AT24C02_ADDR | AT24C02_CHIP_SEL;
    input_cfg.slave_addr_len = 1;
    input_cfg.speed_rate = speed_rate;

    /* Setup iomux */
    FI2cEepromSetIoMux(instance_id);

    /* Initialization */
    status = FI2cCfgInitialize(instance_p, &input_cfg);
    if (FI2C_SUCCESS != status)
    {
        FI2C_ERROR("init i2c master failed, ret: 0x%x", status);
        return -2;
    }

    printf("eeprom detected at 0x%x with i2c-%d\r\n", input_cfg.slave_addr, instance_id);
    return 0;
}

int FI2cEepromDeinit(void)
{
    FI2c *instance_p = &device;

    FI2cDeInitialize(instance_p);

    return 0;
}

int FI2cEepromWrite(const u8 *buf_p, u32 buf_len, u8 inchip_offset)
{
    FI2c *instance_p = &device;
    FError status = FI2C_SUCCESS;

    /*
     * Write buf to eeprom with inchip address
     */
    status = FI2cEepromWritePoll(instance_p, inchip_offset, buf_p, buf_len);
    if (FI2C_SUCCESS != status)
    {
        FI2C_ERROR("write to eeprom failed, ret: 0x%x", status);
        return -3;
    }

    return 0;
}

int FI2cEepromRead(u8 *buf_p, u32 buf_len, u8 inchip_offset)
{
    FI2c *instance_p = &device;
    FError status = FI2C_SUCCESS;

    /*
     * Read eeprom to buf with inchip address
     */
    memset(buf_p, 0, buf_len);
    status = FI2cEepromReadPoll(instance_p, inchip_offset, buf_p, buf_len);
    if (FI2C_SUCCESS != status)
    {
        FI2C_ERROR("read eeprom failed, ret: 0x%x", status);
        return -4;
    }

    return 0;
}

int FI2cEepromDriverInfo()
{
    FError err;

    printf("Error code \r\n");
    printf("    prefix: 0x%x\r\n", FI2C_ERR_CODE_PREFIX);
    printf("    num: %d\r\n", FI2C_NUM_OF_ERR_CODE);
    printf("    ==========\r\n");
    printf("        [0x%x] %s \r\n", FI2C_SUCCESS, FI2cErrorToMessage(FI2C_SUCCESS));
    printf("        [0x%x] %s \r\n", FI2C_ERR_INVAL_PARM, FI2cErrorToMessage(FI2C_ERR_INVAL_PARM));
    printf("        [0x%x] %s \r\n", FI2C_ERR_NOT_READY, FI2cErrorToMessage(FI2C_ERR_NOT_READY));
    printf("        [0x%x] %s \r\n", FI2C_ERR_INVAL_PARM, FI2cErrorToMessage(FI2C_ERR_INVAL_PARM));
    printf("        [0x%x] %s \r\n", FI2C_ERR_TIMEOUT, FI2cErrorToMessage(FI2C_ERR_TIMEOUT));
    printf("        [0x%x] %s \r\n", FI2C_ERR_NOT_SUPPORT, FI2cErrorToMessage(FI2C_ERR_NOT_SUPPORT));
    printf("        [0x%x] %s \r\n", FI2C_ERR_INVAL_STATE, FI2cErrorToMessage(FI2C_ERR_INVAL_STATE));
    printf("    ==========\r\n");

    return 0;
}
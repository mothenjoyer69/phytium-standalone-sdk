/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-10-22 10:31:26
 * @LastEditTime: 2021-10-28 10:56:09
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
#include "fi2c_eeprom_example.h"
#include "fi2c.h"
#include "f_iomux.h"

static FI2c device;
#define IO_BUF_LEN 64
static u8 write_buf[IO_BUF_LEN] __attribute__((aligned(4)));
static u8 read_buf[IO_BUF_LEN] __attribute__((aligned(4)));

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
            printf("failed in loop %d buf %p ret 0x%x\r\n", 
                    loop, 
                    buf_p + loop * trans_size,
                    status);
            break;
        }
        else
        {
            printf("write loop %d buf %p\r\n", loop, buf_p + loop * trans_size);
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
            printf("failed in last trans buf 0x%x, len %d\r\n", 
                    buf_p + trans_times * trans_size,
                    last_trans_len);
        }
        else
        {
            printf("write final loop buf %p\r\n", buf_p + trans_times * trans_size);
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
            printf("failed in loop %d buf 0x%x ret 0x%x\r\n", 
                    loop, 
                    buf_p + loop * trans_size,
                    status);
            return status;
        }
        else
        {
            printf("read loop %d buf %p\r\n", loop, buf_p + loop * trans_size);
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
            printf("failed in last trans buf 0x%x, len %d\r\n", 
                    buf_p + trans_times * trans_size,
                    last_trans_len);

            return status;
        }
        else
        {
            printf("read final loop buf %p\r\n", buf_p + trans_times * trans_size);
        }
    }
    
    return status;    
}

static void FI2cEepromSetIoMux(u32 instance_id)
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

int FI2cEepromInit(u32 instance_id)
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
        printf("config of i2c instance %d non found\r\n", instance_id);
        return -1;
    } 

    /* Modify configuration */
    input_cfg = *config_p;
    input_cfg.slave_addr = AT24C02_ADDR | AT24C02_CHIP_SEL;
    input_cfg.slave_addr_len = 1;
    input_cfg.speed_rate = FI2C_SPEED_STANDARD_RATE;

    /* Setup iomux */
    FI2cEepromSetIoMux(instance_id);

    /* Initialization */
    status = FI2cCfgInitialize(instance_p, &input_cfg);
    if (FI2C_SUCCESS != status)
    {
        printf("init i2c master failed, ret: 0x%x\r\n", status);
        return -2;
    }

    printf("eeprom detected at 0x%x with i2c-%d\r\n", input_cfg.slave_addr, instance_id);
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
        printf("write to eeprom failed, ret: 0x%x\r\n", status);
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
        printf("read eeprom failed, ret: 0x%x\r\n", status);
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
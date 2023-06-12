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
 * Description:  This file is for providing functions to file cmd_fi2c_eeprom.c
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0  liushengming 2022/02/17    first commit
 * 1.0  wangxiaodong 2023/01/17    add mio simulate i2c
 */

#include <string.h>
#include <stdio.h>
#include "fparameters.h"
#include "fkernel.h"
#include "ftypes.h"
#include "sdkconfig.h"
#include "fdebug.h"
#include "fpinctrl.h"
#include "fsleep.h"
#include "fi2c.h"
#include "finterrupt.h"
#include "fi2c_eeprom_example.h"
#include "fi2c_hw.h"

#if defined(TARDIGRADE)
#include "fmio_hw.h"
#include "fmio.h"
#include "fiopad.h"

static FMioCtrl mio_device;
#endif

#define AT24_MIO FMIO0_ID


static FI2c device;

static int flag_intr = 0;
#define IO_BUF_LEN 64
static u8 write_buf[IO_BUF_LEN] __attribute__((aligned(4)));
static u8 read_buf[IO_BUF_LEN] __attribute__((aligned(4)));

#define FI2C_DEBUG_TAG "EEPROM"
#define FI2C_ERROR(format, ...)   FT_DEBUG_PRINT_E(FI2C_DEBUG_TAG, format, ##__VA_ARGS__)
#define FI2C_INFO(format, ...)    FT_DEBUG_PRINT_I(FI2C_DEBUG_TAG, format, ##__VA_ARGS__)
#define FI2C_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FI2C_DEBUG_TAG, format, ##__VA_ARGS__)

/* interrupt callback */

/*
 * @name: FI2cIntrTxEmpty
 * @msg:user transmit FIFO empty interrupt callback.
 * @param {void} *instance_p
 */
static void FI2cIntrTxEmptycallback(void *instance, void *param)
{
    ;
}

/*
 * @name: FI2cIntrRxFullcallback
 * @msg:user receive fifo level full interrupt callback.
 * @param {void} *instance_p
 */
static void FI2cIntrRxFullcallback(void *instance, void *param)
{
    ;
}

/*
 * @name: FI2cIntrTxAbrtcallback
 * @msg:user transmit abort interrupt callback.
 * @param {void} *instance_p
 */
static void FI2cIntrTxAbrtcallback(void *instance, void *param)
{
    ;
}

/* i2c operation api  */

static FError FI2cEepromWritePoll(FI2c *instance_p, u32 inchip_addr, const u8 *buf_p, u32 buf_len)
{
    FError status = FI2C_SUCCESS;
    /* Handling first page alignment */
    u8 first_page_len = EEPROM_PER_PAGE_SIZE - (inchip_addr % EEPROM_PER_PAGE_SIZE);
    u32 loop;
    if (first_page_len >= buf_len)
    {
        if (0 != buf_len)
        {
            status = FI2cMasterWritePoll(instance_p,
                                         inchip_addr,
                                         AT24CXX_MEM_BYTE_LEN,
                                         buf_p,
                                         buf_len);
            if (FI2C_SUCCESS != status)
            {
                FI2C_ERROR("Failed in first_page buf %p ret 0x%x", buf_p, status);
                return status;
            }
            else
            {
                FI2C_INFO("Write first_page buf %p", buf_p);
            }
        }
        return status;
    }
    else
    {
        status = FI2cMasterWritePoll(instance_p,
                                     inchip_addr,
                                     AT24CXX_MEM_BYTE_LEN,
                                     buf_p,
                                     first_page_len);
        FI2C_INFO("Write first_page buf %p", buf_p);

        buf_len -= first_page_len;
        buf_p += first_page_len;
        inchip_addr += first_page_len;
        const u32 trans_size = EEPROM_PER_PAGE_SIZE;
        const u32 trans_times = buf_len / trans_size;
        const u32 last_trans_len = buf_len % trans_size;
        for (loop = 0; loop < trans_times; loop++)
        {
            status = FI2cMasterWritePoll(instance_p,
                                         inchip_addr + loop * trans_size,
                                         AT24CXX_MEM_BYTE_LEN,
                                         buf_p + loop * trans_size,
                                         trans_size);
            if (FI2C_SUCCESS != status)
            {
                FI2C_ERROR("Failed in loop %d buf %p ret 0x%x",
                           loop,
                           buf_p + loop * trans_size,
                           status);
                break;
            }
            else
            {
                FI2C_INFO("Write loop %d buf %p", loop, buf_p + loop * trans_size);
            }
        }
        if (0 != last_trans_len)
        {
            status = FI2cMasterWritePoll(instance_p,
                                         inchip_addr + loop * trans_size,
                                         AT24CXX_MEM_BYTE_LEN,
                                         buf_p + loop * trans_size,
                                         last_trans_len);
            if (FI2C_SUCCESS != status)
            {
                FI2C_ERROR("Failed in loop %d buf %p ret 0x%x",
                           loop,
                           buf_p + loop * trans_size,
                           status);
            }
            else
            {
                FI2C_INFO("Write loop %d buf %p", loop, buf_p + loop * trans_size);
            }
        }
    }

    return status;
}

static FError FI2cEepromWriteIntr(FI2c *instance_p, u32 inchip_addr, const u8 *buf_p, u32 buf_len)
{
    FError status = FI2C_SUCCESS;
    FASSERT(instance_p);
    u32 loop;
    u32 mask;
    /* Handling first page alignment */
    u8 first_page_len = EEPROM_PER_PAGE_SIZE - (inchip_addr % EEPROM_PER_PAGE_SIZE);
    if (flag_intr == 0)
    {
        flag_intr = 1;
        /* umask i2c irq */
        InterruptSetPriority(instance_p->config.irq_num, instance_p->config.irq_prority);
        /* register intr callback */
        InterruptInstall(instance_p->config.irq_num, FI2cMasterIntrHandler, instance_p, "fi2cmaster");
        /* enable irq */
        InterruptUmask(instance_p->config.irq_num);
    }

    if (first_page_len >= buf_len)
    {
        if (0 != buf_len)
        {
            status = FI2cMasterWriteIntr(instance_p,
                                         inchip_addr,
                                         AT24CXX_MEM_BYTE_LEN,
                                         buf_p,
                                         buf_len);
            if (FI2C_SUCCESS != status)
            {
                FI2C_ERROR("Failed in first_page buf %p ret 0x%x", buf_p, status);
                return status;
            }
            else
            {
                FI2C_INFO("Write first_page buf %p", buf_p);
            }
        }
        return status;
    }
    else
    {
        status = FI2cMasterWriteIntr(instance_p,
                                     inchip_addr,
                                     AT24CXX_MEM_BYTE_LEN,
                                     buf_p,
                                     first_page_len);
        FI2C_INFO("Write first_page buf %p", buf_p);
        buf_len -= first_page_len;
        buf_p += first_page_len;
        inchip_addr += first_page_len;
        const u32 trans_size = EEPROM_PER_PAGE_SIZE;
        const u32 trans_times = buf_len / trans_size;
        const u32 last_trans_len = buf_len % trans_size;
        for (loop = 0; loop < trans_times; loop++)
        {
            status = FI2cMasterWriteIntr(instance_p,
                                         inchip_addr + loop * trans_size,
                                         AT24CXX_MEM_BYTE_LEN,
                                         buf_p + loop * trans_size,
                                         trans_size);
            if (FI2C_SUCCESS != status)
            {
                FI2C_ERROR("Failed in loop %d buf %p ret 0x%x",
                           loop,
                           buf_p + loop * trans_size,
                           status);
                break;
            }
            else
            {
                FI2C_INFO("Write loop %d buf %p", loop, buf_p + loop * trans_size);
            }
        }
        if (0 != last_trans_len)
        {
            status = FI2cMasterWriteIntr(instance_p,
                                         inchip_addr + loop * trans_size,
                                         AT24CXX_MEM_BYTE_LEN,
                                         buf_p + loop * trans_size,
                                         last_trans_len);
            if (FI2C_SUCCESS != status)
            {
                FI2C_ERROR("Failed in loop %d buf %p ret 0x%x",
                           loop,
                           buf_p + loop * trans_size,
                           status);
            }
            else
            {
                FI2C_INFO("Write loop %d buf %p", loop, buf_p + loop * trans_size);
            }
        }
    }
    /*wait intr rec*/
    while (instance_p->status != STATUS_IDLE)
    {
        fsleep_millisec(1);
    }
    mask = FI2cGetIntr(instance_p);
    mask &= ~FI2C_INTR_MASTER_WR_MASK;
    FI2cMasterSetupIntr(instance_p, mask);

    return status;
}

static FError FI2cEepromReadPoll(FI2c *instance_p, u32 inchip_addr, u8 *buf_p, u32 buf_len)
{
    FError status = FI2C_SUCCESS;
    status = FI2cMasterReadPoll(instance_p,
                                inchip_addr,
                                AT24CXX_MEM_BYTE_LEN,
                                buf_p,
                                buf_len);
    return status;
}

static FError FI2cEepromReadIntr(FI2c *instance_p, u32 inchip_addr, u8 *buf_p, u32 buf_len)
{
    FError status = FI2C_SUCCESS;
    FASSERT(instance_p);
    u32 loop;
    u32 mask;
    if (flag_intr == 0)
    {
        flag_intr = 1;
        /* umask i2c irq */
        InterruptSetPriority(instance_p->config.irq_num, instance_p->config.irq_prority);
        /* register intr callback */
        InterruptInstall(instance_p->config.irq_num, FI2cMasterIntrHandler, instance_p, "fi2cmaster");
        /* enable irq */
        InterruptUmask(instance_p->config.irq_num);
    }

    status = FI2cMasterReadIntr(instance_p,
                                inchip_addr,
                                AT24CXX_MEM_BYTE_LEN,
                                buf_p,
                                buf_len);
    /*wait intr rec*/
    while (instance_p->status != STATUS_IDLE)
    {
        fsleep_millisec(1);
    }
    mask = FI2cGetIntr(instance_p);
    mask &= ~FI2C_INTR_MASTER_RD_MASK;
    FI2cMasterSetupIntr(instance_p, mask);

    return status;
}
/* ioconfig */

static void FI2cEepromSetIoMux(u32 instance_id)
{
    FPinIndex sclpad_off, sdapad_off;
    FPinFunc scl_fun, sda_fun;

#if defined(CONFIG_TARGET_D2000) || defined(CONFIG_TARGET_F2000_4)
    switch (instance_id)
    {
        case FI2C0_ID:
            sclpad_off = FIOCTRL_I2C0_SCL_PAD; /* i2c0-scl: func 0 */
            sdapad_off = FIOCTRL_I2C0_SDA_PAD; /* i2c0-sda: func 0 */
            scl_fun = FPIN_FUNC0;
            sda_fun = FPIN_FUNC0;
            break;
        case FI2C1_ID:
            sclpad_off = FIOCTRL_ALL_PLL_LOCK_PAD; /* i2c1-scl: func 2 */
            sdapad_off = FIOCTRL_CRU_CLK_OBV_PAD; /* i2c1-sda: func 2 */
            scl_fun = FPIN_FUNC2;
            sda_fun = FPIN_FUNC2;
            break;
        case FI2C2_ID:
            sclpad_off = FIOCTRL_SWDO_SWJ_PAD; /* i2c2-scl: func 2 */
            sdapad_off = FIOCTRL_TDO_SWJ_IN_PAD; /* i2c2-sda: func 2 */
            scl_fun = FPIN_FUNC2;
            sda_fun = FPIN_FUNC2;
            break;
        case FI2C3_ID:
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

/* init */

int FI2cEepromInit(u32 instance_id, int speed_rate)
{
    FI2cConfig input_cfg;
    const FI2cConfig *config_p = NULL;
    FI2c *instance_p = &device;
    FError status = FI2C_SUCCESS;

    memset(instance_p, 0, sizeof(*instance_p));

#if defined(TARDIGRADE)

    FMioCtrl *pctrl = &mio_device;
    const FMioConfig *mio_config_p ;

    /* init mio fuction */
    FIOPadSetMioMux(AT24_MIO);

    mio_config_p = FMioLookupConfig(AT24_MIO);
    if (NULL == mio_config_p)
    {
        FI2C_ERROR("Mio error inval parameters.");
        return FMIO_ERR_INVAL_PARM;
    }

    pctrl->config = *mio_config_p;
    status = FMioFuncInit(pctrl, FMIO_FUNC_SET_I2C);
    if (status != FMIO_SUCCESS)
    {
        FI2C_ERROR("Eeprom MioInit error.");
        return status;
    }

    /* Lookup default configs by instance id */
    config_p = FI2cLookupConfig(instance_id);
    if (NULL == config_p)
    {
        FI2C_ERROR("Config of i2c instance %d non found.", instance_id);
        return -1;
    }

    /* Modify configuration */
    input_cfg = *config_p;
    input_cfg.slave_addr = AT24C04_ADDR | AT24C04_BANK1_SEL;
    input_cfg.speed_rate = speed_rate;

    input_cfg.base_addr = FMioFuncGetAddress(pctrl,FMIO_FUNC_SET_I2C);
    input_cfg.irq_num = FMioFuncGetIrqNum(pctrl,FMIO_FUNC_SET_I2C);
#else

    /* Lookup default configs by instance id */
    config_p = FI2cLookupConfig(instance_id);
    if (NULL == config_p)
    {
        FI2C_ERROR("Config of i2c instance %d is not found.", instance_id);
        return -1;
    }

    /* Modify configuration */
    input_cfg = *config_p;
    input_cfg.slave_addr = AT24C04_ADDR | AT24C04_BANK1_SEL;
    input_cfg.speed_rate = speed_rate;

    /* Setup iomux */
    FI2cEepromSetIoMux(instance_id);

#endif

    /* Initialization */
    status = FI2cCfgInitialize(instance_p, &input_cfg);

    /*  callback function for FI2C_MASTER_INTR_EVT interrupt  */
    instance_p->master_evt_handlers[FI2C_EVT_MASTER_TRANS_ABORTED] = FI2cIntrTxAbrtcallback;
    instance_p->master_evt_handlers[FI2C_EVT_MASTER_READ_DONE] = FI2cIntrRxFullcallback;
    instance_p->master_evt_handlers[FI2C_EVT_MASTER_WRITE_DONE] = FI2cIntrTxEmptycallback;

    if (FI2C_SUCCESS != status)
    {
        FI2C_ERROR("Init i2c master failed, ret: 0x%x", status);
        return -2;
    }

    printf("Set target slave_addr: 0x%x with i2c-%d\r\n", input_cfg.slave_addr, instance_id);
    return 0;
}

int FI2cEepromDeinit(void)
{
    FI2c *instance_p = &device;
    if (flag_intr != 0)
    {
        InterruptMask(instance_p->config.irq_num);
    }
    FI2cDeInitialize(instance_p);

    return 0;
}

/* eeprom api  */

int FI2cEepromWrite(u8 type, const u8 *buf_p, u32 buf_len, u32 inchip_offset)
{
    FI2c *instance_p = &device;
    FError status = FI2C_SUCCESS;
    FASSERT(buf_len);
    /*
    check the buf_len and inchip_offset
    */
    if (buf_len < EEPROM_MAX_SIZE && inchip_offset < EEPROM_MAX_LENGTH)
    {
        /* code */
        if ((EEPROM_MAX_SIZE - inchip_offset) < buf_len * 8)
        {
            FI2C_ERROR("Write to eeprom failed, out of eeprom size.");
            return FI2C_ERR_INVAL_PARM;
        }
    }
    else
    {
        FI2C_ERROR("Write to eeprom failed, out of eeprom size.");
        return FI2C_ERR_INVAL_PARM;
    }
    /*
     * Write buf to eeprom with inchip address
     */
    if (type == 0)
    {
        status = FI2cEepromWritePoll(instance_p, inchip_offset, buf_p, buf_len);
    }
    else
    {
        status = FI2cEepromWriteIntr(instance_p, inchip_offset, buf_p, buf_len);
    }
    if (FI2C_SUCCESS != status)
    {
        FI2C_ERROR("Write to eeprom failed, ret: 0x%x", status);
        return -3;
    }
    return 0;
}

int FI2cEepromRead(u8 type, u8 *buf_p, u32 buf_len, u32 inchip_offset)
{
    FI2c *instance_p = &device;
    FError status = FI2C_SUCCESS;
    FASSERT(buf_len);
    /*
     * Read eeprom to buf with inchip address
     */
    memset(buf_p, 0, buf_len);
    if (type == 0)
    {
        status = FI2cEepromReadPoll(instance_p, inchip_offset, buf_p, buf_len);
    }
    else
    {
        status = FI2cEepromReadIntr(instance_p, inchip_offset, buf_p, buf_len);
    }
    if (FI2C_SUCCESS != status)
    {
        FI2C_ERROR("Read eeprom failed, ret: 0x%x", status);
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
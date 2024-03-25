/*
 * Copyright : (C) 2023 Phytium Information Technology, Inc.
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
 * FilePath: i3c_ds1339_rtc_example.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:46:03
 * Description:  This file is for i3c ds1339 rtc example function implmentation
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhangyan   2023/10/12   first release
 */

/***************************** Include Files *********************************/
#include <string.h>
#include <stdio.h>
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif
#include "ftypes.h"
#include "fdebug.h"
#include "fsleep.h"
#include "finterrupt.h"
#include "fcpu_info.h"
#include "fparameters.h"
#include "fi3c.h"
#include "fi3c_hw.h"
#include "i3c_common.h"
#include "i3c_ds1339_rtc_example.h"

#define DS_1339_ADDR 0x68
#define DS_1339_CLK_FREQ_HZ 400000

static FI3c master_device;

static void FI3cCmddEmpCallback(void *args)
{
    FI3c *instance_p = (FI3c *)args;
    printf("I3C DS1339 rtc example.I3C cmd descriptor queun empty intr callback.\n");
}

static void FI3cIrqSet(FI3c *instance_p)
{
    u32 cpu_id;
    GetCpuId(&cpu_id);
    InterruptSetTargetCpus(instance_p->config.irq_num, cpu_id);

    /* Enable interrupts*/
    FI3cIntrEventConfig intr_event;
    memset(&intr_event, 0, sizeof(intr_event));
    intr_event.type = FI3C_INTR_EVENT_CMDD_EMP;
    intr_event.handler = FI3cCmddEmpCallback;
    intr_event.param = (void *)instance_p;
    FI3cMasterRegisterIntrHandler(instance_p, &intr_event);
    FI3cInterruptEnable(instance_p, intr_event.type);

    InterruptSetPriority(instance_p->config.irq_num, 0);
    InterruptInstall(instance_p->config.irq_num, FI3cMasterIntrHandler, instance_p, "i3c");
    InterruptUmask(instance_p->config.irq_num);
}

static FError DsRtcDateTest(FRtcDateTimer *rtc_time)
{
    FASSERT(rtc_time != NULL);

    /* Check validity of seconds value */
    if (rtc_time->second > 59)
    {
        return FI3C_ERR_INVAL_PARM;
    }

    /* Check validity of minutes value */
    if (rtc_time->minute > 59)
    {
        return FI3C_ERR_INVAL_PARM;
    }

    /* Check validity of day of week value */
    if (rtc_time->day_of_week < 1 || rtc_time->day_of_week > 7)
    {
        return FI3C_ERR_INVAL_PARM;
    }

    /* Check validity of hours value */
    if (rtc_time->hour > 23)
    {
        return FI3C_ERR_INVAL_PARM;
    }

    /* Check validity of day of month value */
    if (rtc_time->day_of_month < 1 || rtc_time->day_of_month > 31)
    {
        return FI3C_ERR_INVAL_PARM;
    }

    /* Check validity of month value */
    if (rtc_time->month < 1 || rtc_time->month > 12)
    {
        return FI3C_ERR_INVAL_PARM;
    }

    /* Check validity of year value */
    if (rtc_time->year > 2099)
    {
        return FI3C_ERR_INVAL_PARM;
    }
    return FI3C_SUCCESS;
}

/**
 * @name:FDs1339RtcSet
 * @msg:Set RTC data from DS1339
 * @return {*}
 * @param {FRtcDateTimer*} rtc_time
 */
FError FDs1339RtcSet(FRtcDateTimer *rtc_time)
{
    FASSERT(rtc_time != NULL);
    FError ret = FI3C_SUCCESS;
    FI3c *instance_p = &master_device;
    /*
    data_buf[0] u8 second;
    data_buf[1] u8 minute;
    data_buf[2] u8 hour;
    data_buf[3] u8 monthday;
    data_buf[4] u8 weekday;
    data_buf[5] u8 monCent;
    data_buf[6] u8 year;
    */
    u8 century;
    u8 data_buf[7] = {0};

    ret = DsRtcDateTest(rtc_time);
    if (FI3C_SUCCESS != ret)
    {
        return ret;
    }

    data_buf[0] = BIN_TO_BCD(rtc_time->second);

    data_buf[1] = BIN_TO_BCD(rtc_time->minute);

    data_buf[2] = BIN_TO_BCD(rtc_time->hour);

    data_buf[3] = BIN_TO_BCD(rtc_time->day_of_week + 1);

    data_buf[4] = BIN_TO_BCD(rtc_time->day_of_month);

    if (rtc_time->year >= 2000)
    {
        century = 0x80;
    }
    else
    {
        century = 0x0;
    }
    data_buf[5] = (BIN_TO_BCD(rtc_time->month) | century);

    data_buf[6] = BIN_TO_BCD(rtc_time->year % 100);

    ret = FI3cMasterWriteData(instance_p, DS_1339_ADDR, 0, data_buf, sizeof(data_buf));

    if (ret != FI3C_SUCCESS)
    {
        I3C_TEST_ERROR("DS1339 write data error.\r\n");
        return ret;
    }

    return ret;
}

/**
 * @name:FDs1339RtcGet
 * @msg:Get RTC data from DS1339
 * @return {*}
 * @param {FRtcDateTimer*} rtc_time
 */
FError FDs1339RtcGet(FRtcDateTimer *rtc_time)
{
    FASSERT(rtc_time != NULL);
    FError ret = FI3C_SUCCESS;
    FI3c *instance_p = &master_device;
    /*
    data_buf[0] u8 second;
    data_buf[1] u8 minute;
    data_buf[2] u8 hour;
    data_buf[3] u8 monthday;
    data_buf[4] u8 weekday;
    data_buf[5] u8 monCent;
    data_buf[6] u8 year;
    */
    u8 century;
    u8 data_buf[7] = {0};

    /*FI2cMasterWriteIntr*/
    ret = FI3cMasterReadData(instance_p, DS_1339_ADDR, 0, data_buf, sizeof(data_buf));
    if (ret != FI3C_SUCCESS)
    {
        I3C_TEST_ERROR("DS1339  FI2cMasterReadPoll error.\r\n");
        return ret;
    }

    rtc_time->second = BCD_TO_BIN(data_buf[DS1339_SEC_REG] & 0x7F);

    rtc_time->minute = BCD_TO_BIN(data_buf[DS1339_MIN_REG] & 0x7F);

    rtc_time->hour = BCD_TO_BIN(data_buf[DS1339_HOUR_REG] & 0x3F);

    rtc_time->day_of_week = BCD_TO_BIN((data_buf[DS1339_DAY_REG] - 1) & 0x07);

    rtc_time->day_of_month = BCD_TO_BIN(data_buf[DS1339_DATE_REG] & 0x3F);

    rtc_time->month = BCD_TO_BIN(data_buf[DS1339_MONTH_REG] & 0x1F);

    if (data_buf[DS1339_MONTH_REG] & 0x80)
    {
        rtc_time->year = BCD_TO_BIN(data_buf[DS1339_YEAR_REG]) + 2000;
    }
    else
    {
        rtc_time->year = BCD_TO_BIN(data_buf[DS1339_YEAR_REG]) + 1900;
    }

    return ret;
}

FError FDs1339RtcInit(void)
{
    FError ret = FI3C_SUCCESS;
    FI3c *instance_p = &master_device;
    const FI3cConfig *i3cconfig_p;
    FI3cConfig i3cconfig;

    /* get standard config of i2c */
    i3cconfig_p = FI3cLookupConfig(FI3C1_ID);
    /* Modify configuration */
    i3cconfig = *i3cconfig_p;

    i3cconfig.bus_mode = MIXED_FASH_BUS_MODE;
    i3cconfig.xmit_mode = FI3C_XMIT_BURST_STATIC_SUBADDR;
    i3cconfig.trans_mode = FI2C_MODE;
    i3cconfig.sub_scba = SUB_ADDRESS_8BIT;
    i3cconfig.i2c_sclrate = DS_1339_CLK_FREQ_HZ;
    /* Initialization */
    ret = FI3cCfgInitialize(instance_p, &i3cconfig);
    if (ret != FI3C_SUCCESS)
    {
        I3C_TEST_ERROR("I3c initialize error.");
        return FI3C_ERR_FAILURE;
    }

    FI3cIrqSet(instance_p);

    ret = FI3cMasterManualDevInit(instance_p, 3, DS_1339_ADDR);
    if (ret != FI3C_SUCCESS)
    {
        I3C_TEST_ERROR("Manual rtc dev failed.");
        return FI3C_ERR_FAILURE;
    }
    return ret;
}

int FI3cDs1339RtcExample(void)
{
    FRtcDateTimer date_time = {2023, 07, 13, 4, 10, 38, 0};
    FError ret = FI3C_SUCCESS;
    int exit_time = 5;

    FDs1339RtcInit();
    if (ret != FI3C_SUCCESS)
    {
        I3C_TEST_ERROR("Rtc init failed.");
        goto exit;
    }

    printf("Set:year: %d, month: %d, day: %d,week: %d, hour: %d, minute: %d, second: %d\r\n",
            date_time.year,
            date_time.month,
            date_time.day_of_month,
            date_time.day_of_week,
            date_time.hour,
            date_time.minute,
            date_time.second);
    ret = FDs1339RtcSet(&date_time);
    if (ret != FI3C_SUCCESS)
    {
        I3C_TEST_ERROR("Ds1339 rtc set error.");
        goto exit;
    }

    printf("Set success!!!\r\n");
    while (exit_time-- > 0)
    {
        ret = FDs1339RtcGet(&date_time);
        if (FI3C_SUCCESS != ret)
        {
            I3C_TEST_ERROR("Get date time failed 0x%x\r\n", ret);
            goto exit;
        }

        printf("date_time: %d-%d-%d week:%d time:%d:%d:%d\r\n",
                date_time.year,
                date_time.month,
                date_time.day_of_month,
                date_time.day_of_week,
                date_time.hour,
                date_time.minute,
                date_time.second); /* 从FDs1339RtcGet获取当前时间 */
        fsleep_millisec(1000);
    }
    /* interrupt deinit */
    InterruptMask(master_device.config.irq_num);
    /* i3c deinit */
    FI3cDeInitialize(&master_device);
exit:
    /* print message on example run result */
    if (ret == FT_SUCCESS)
    {
        printf("%s@%d: i3c ds1339 rtc example test [success].\r\n", __func__, __LINE__);
    }
    else
    {
        printf("%s@%d: i3c ds1339 rtc example test [failure], ret = %d \r\n", __func__, __LINE__, ret);
    }

    return ret;
}

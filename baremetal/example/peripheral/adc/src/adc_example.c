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
 * FilePath: adc_example.c
 * Date: 2022-07-10 14:53:42
 * LastEditTime: 2022-07-17 17:48:42
 * Description: This file is for adc test function implementation.
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   wangxiaodong  2022/7/17   init commit
 */

#include <stdio.h>
#include <string.h>
#include "fgeneric_timer.h"
#include "fassert.h"
#include "ferror_code.h"
#include "finterrupt.h"
#include "fparameters.h"
#include "fsleep.h"
#include "fadc.h"
#include "fadc_hw.h"
#include "fcpu_info.h"
#include "fiopad_comm.h"

static FAdcCtrl adc_ctrl;
static FAdcConfig adc_config;

#define FADC_TEST_DEBUG_TAG "FADC_TEST"
#define FADC_TEST_DEBUG(format, ...) FT_DEBUG_PRINT_D(FADC_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define FADC_TEST_INFO(format, ...) FT_DEBUG_PRINT_I(FADC_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define FADC_TEST_WARRN(format, ...) FT_DEBUG_PRINT_W(FADC_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define FADC_TEST_ERROR(format, ...) FT_DEBUG_PRINT_E(FADC_TEST_DEBUG_TAG, format, ##__VA_ARGS__)

/* adc channel used */
#define FADC_CHANNEL_USE 0

/* adc read times */
#define FADC_READ_TIMES 30

/* TESTC board, ADC_VREF = 1.25V */
#define REF_VOL 1.25

/**
 * @name: FAdcInitTest
 * @msg:  init adc
 * @param {u32} adc_id, adc id number
 * @return {u32} err code information
 */

FError FAdcInitTest(u32 adc_id)
{
    FASSERT(adc_id < FADC_NUM);
    FError ret = FADC_SUCCESS;

    memset(&adc_ctrl, 0, sizeof(adc_ctrl));
    memset(&adc_config, 0, sizeof(adc_config));
    adc_config = *FAdcLookupConfig(adc_id);
    ret = FAdcCfgInitialize(&adc_ctrl, &adc_config);
    return ret;

}


FError FAdcConfigTest(u8 convert_mode, u8 channel_mode, u32 convert_interval, u32 clk_div)
{
    FError ret = FADC_SUCCESS;

    FAdcConvertConfig convert_config; /* adc convert config */
    memset(&convert_config, 0, sizeof(convert_config));

    convert_config.convert_mode = convert_mode;
    convert_config.channel_mode = channel_mode;
    convert_config.convert_interval = convert_interval;
    convert_config.clk_div = clk_div;
    ret = FAdcVariableConfig(&adc_ctrl, &convert_config);

    return ret;
}

void FAdcChannelEnableTest(u32 channel, boolean state)
{
    FIOPadSetAdcMux(adc_ctrl.config.instance_id, channel);
    FAdcChannelEnable(&adc_ctrl, channel, state);
}


FError FAdcChannelThresholdSetTest(u32 channel, u16 high_threshold, u16 low_threshold)
{
    FError ret = FADC_SUCCESS;

    FAdcThresholdConfig threshold_config; /* adc channel threshold config */

    memset(&threshold_config, 0, sizeof(threshold_config));

    threshold_config.high_threshold = high_threshold;
    threshold_config.low_threshold = low_threshold;

    ret = FAdcChannelThresholdSet(&adc_ctrl, channel, &threshold_config);

    return ret;
}

FError FAdcReadTest(u32 channel)
{
    u16 adc_val = 0;
    FError ret = FADC_SUCCESS;
    float val = 0.0;
    ret = FAdcReadConvertResult(&adc_ctrl, channel, &adc_val);
    if (ret == FADC_SUCCESS)
    {
        val = (float)adc_val;
        val = val * REF_VOL / 1024; /* 2^10 */
        printf("Reading success, reg_value=%d, value=%f\n", adc_val, val);
    }

    else
    {
        printf("read failed.\n");
    }

    return ret;
}

/**
 * @name: AdcStartTest
 * @msg:  start adc.
 * @param {void}
 * @return {void}
 */
void FAdcStartTest(void)
{
    FAdcConvertStart(&adc_ctrl);
}

/**
 * @name: FAdcStopTest
 * @msg:  stop adc.
 * @param {void}
 * @return {void}
 */
void FAdcStopTest(void)
{
    FAdcConvertStop(&adc_ctrl);

}

/**
 * @name: FAdcDeinitTest
 * @msg:  deinit adc.
 * @param {void}
 * @return {void}
 */
void FAdcDeinitTest(void)
{
    FAdcDeInitialize(&adc_ctrl);
}

/**
 * @name: FAdcDebug
 * @msg:  printf some adc registers value.
 * @param {void}
 * @return {void}
 */
void FAdcDebug(u32 channel)
{
    uintptr base_addr = adc_ctrl.config.base_addr;
    FAdcDump(base_addr, channel);
}

static void FAdcCovfinIrqCallback(void *param)
{
    FAdcCtrl *pctrl = (FAdcCtrl *)param;
    FADC_TEST_DEBUG("Adc%d irq covfin callback", pctrl->config.instance_id);
}

static void FAdcDLimitIrqCallback(void *param)
{
    FAdcCtrl *pctrl = (FAdcCtrl *)param;
    FADC_TEST_DEBUG("Adc%d irq dlimit callback", pctrl->config.instance_id);
}

static void FAdcULimitIrqCallback(void *param)
{
    FAdcCtrl *pctrl = (FAdcCtrl *)param;
    FADC_TEST_DEBUG("Adc%d irq ulimit callback", pctrl->config.instance_id);
}

static void FAdcErrorIrqCallback(void *param)
{
    FAdcCtrl *pctrl = (FAdcCtrl *)param;
    FADC_TEST_DEBUG("Adc%d irq error callback", pctrl->config.instance_id);
}


static void FAdcIrqSet(FAdcCtrl *instance_p)
{
    u32 cpu_id;
    GetCpuId(&cpu_id);
    printf("cpu_id is %d \r\n", cpu_id);
    InterruptSetTargetCpus(instance_p->config.irq_num, cpu_id);

    FAdcRegisterInterruptHandler(instance_p, FADC_INTR_EVENT_COVFIN, FAdcCovfinIrqCallback, (void *)instance_p);
    FAdcRegisterInterruptHandler(instance_p, FADC_INTR_EVENT_DLIMIT, FAdcDLimitIrqCallback, (void *)instance_p);
    FAdcRegisterInterruptHandler(instance_p, FADC_INTR_EVENT_ULIMIT, FAdcULimitIrqCallback, (void *)instance_p);
    FAdcRegisterInterruptHandler(instance_p, FADC_INTR_EVENT_ERROR, FAdcErrorIrqCallback, (void *)instance_p);

    InterruptSetPriority(instance_p->config.irq_num, 0);
    InterruptInstall(instance_p->config.irq_num, FAdcIntrHandler, instance_p, "adc");
    InterruptUmask(instance_p->config.irq_num);

}

static void FAdcIrqAllEnable(FAdcCtrl *instance_p)
{
    int channel = 0;
    FAdcIntrEventType event_type = FADC_INTR_EVENT_COVFIN;

    for (channel = 0; channel < FADC_CHANNEL_NUM; channel++)
    {
        for (event_type = 0; event_type < FADC_INTR_EVENT_NUM; event_type++)
        {
            FAdcInterruptEnable(instance_p, channel, event_type);
        }
    }
}

/**
 * @name: FAdcInterruptInitTest
 * @msg:  adc interrupt Init.
 * @param {void}
 * @return {void}
 */
void FAdcInterruptInitTest(void)
{
    /* set adc irq handler */
    FAdcIrqSet(&adc_ctrl);

    /* enable adc irq */
    FAdcIrqAllEnable(&adc_ctrl);
}

void FAdcInterruptDeinitTest(void)
{
    /* interrupt deinit */
    InterruptMask(adc_ctrl.config.irq_num);
}

FError FAdcAutoTest(u32 adc_id)
{
    FASSERT(adc_id < FADC_NUM);
    FError ret = FADC_SUCCESS;

    memset(&adc_ctrl, 0, sizeof(adc_ctrl));
    memset(&adc_config, 0, sizeof(adc_config));
    adc_config = *FAdcLookupConfig(adc_id);
    ret = FAdcCfgInitialize(&adc_ctrl, &adc_config);
    if (ret != FADC_SUCCESS)
    {
        FADC_TEST_ERROR("FAdcCfgInitialize failed.\n");
        return FADC_ERR_CMD_FAILED;
    }

    FAdcConvertConfig convert_config; /* adc convert config */
    memset(&convert_config, 0, sizeof(convert_config));
    convert_config.convert_mode = FADC_CONTINUOUS_CONVERT;
    convert_config.channel_mode = FADC_MULTI_CHANNEL;
    convert_config.convert_interval = 10000;
    convert_config.clk_div = 8;
    ret = FAdcVariableConfig(&adc_ctrl, &convert_config);
    if (ret != FADC_SUCCESS)
    {
        FADC_TEST_ERROR("FAdcVariableConfig failed.\n");
        return FADC_ERR_CMD_FAILED;
    }

    /* adc channel threshold config */
    FAdcThresholdConfig threshold_config;
    memset(&threshold_config, 0, sizeof(threshold_config));
    threshold_config.high_threshold = 1000;
    threshold_config.low_threshold = 0;
    ret = FAdcChannelThresholdSet(&adc_ctrl, FADC_CHANNEL_USE, &threshold_config);
    if (ret != FADC_SUCCESS)
    {
        FADC_TEST_ERROR("FAdcChannelThresholdSet failed.\n");
        return FADC_ERR_CMD_FAILED;
    }

    FIOPadSetAdcMux(adc_ctrl.config.instance_id, FADC_CHANNEL_USE);

    FAdcChannelEnable(&adc_ctrl, FADC_CHANNEL_USE, TRUE);

    /* set adc irq handler */
    FAdcIrqSet(&adc_ctrl);

    /* enable adc irq */
    FAdcIrqAllEnable(&adc_ctrl);

    /* start adc convert */
    FAdcConvertStart(&adc_ctrl);

    float val = 0.0;
    u16 adc_val = 0;

    for (int i = 0; i < FADC_READ_TIMES; i++)
    {
        ret = FAdcReadConvertResult(&adc_ctrl, FADC_CHANNEL_USE, &adc_val);
        if (ret == FADC_SUCCESS)
        {
            val = (float)adc_val;
            val = val * REF_VOL / 1024; /* 2^10 */
            printf("read success, count=%d, reg_value=%d, value=%f\n", i, adc_val, val);
        }
        else
        {
            printf("read failed.\n");
        }

        fsleep_seconds(2);
    }
    return ret;
}
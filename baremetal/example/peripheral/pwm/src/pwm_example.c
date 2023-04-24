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
 * FilePath: pwm_example.c
 * Date: 2022-7-7 14:53:42
 * LastEditTime: 2022-7-7 17:48:42
 * Description: This file is for pwm test function implementation.
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   wangxiaodong  2022/7/7   init commit
 * 1.1   wangxiaodong  2023/1/30  improve compatibility
 */

#include <stdio.h>
#include <string.h>
#include "fgeneric_timer.h"
#include "fassert.h"
#include "finterrupt.h"
#include "fparameters.h"
#include "fpwm.h"
#include "fpwm_hw.h"
#include "fcpu_info.h"
#include "fiopad_comm.h"
#include "fsleep.h"

#if defined(TARDIGRADE)
#include "fmio_hw.h"
#include "fmio.h"
#endif

static FPwmCtrl pwm_ctrl;
static FPwmConfig pwm_config;

#define FPWM_TEST_DEBUG_TAG "FPWM_TEST"
#define FPWM_TEST_DEBUG(format, ...) FT_DEBUG_PRINT_D(FPWM_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define FPWM_TEST_INFO(format, ...)  FT_DEBUG_PRINT_I(FPWM_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define FPWM_TEST_WARRN(format, ...) FT_DEBUG_PRINT_W(FPWM_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define FPWM_TEST_ERROR(format, ...) FT_DEBUG_PRINT_E(FPWM_TEST_DEBUG_TAG, format, ##__VA_ARGS__)

#if defined(TARDIGRADE)
#define PWM_MIO     FMIO1_ID
#define DB_ENABLE   FALSE
#else
#define DB_ENABLE   TRUE
#endif

/* pwm channel use, 0/1 */
#define PWM_CHANNEL_USE     FPWM_CHANNEL_0

/* pwm pulse amplitude of periodic variation */
#define PWM_PULSE_CHANGE    1000

/* pwm pulse change times */
#define PWM_PULSE_CHANGE_TIME   30


#if defined(TARDIGRADE)
static FMioCtrl mio_ctrl;

static FError FMioPwmInit(void)
{
    FError ret = FT_SUCCESS;
    FPwmCtrl *pwm_instance_p = &pwm_ctrl;
    FMioCtrl *mio_instance_p = &mio_ctrl;

    const FMioConfig *mio_config_p ;

    FPwmConfig pwm_config;

    /* init mio fuction */
    FIOPadSetMioMux(PWM_MIO);

    mio_config_p = FMioLookupConfig(PWM_MIO);
    if (NULL == mio_config_p)
    {
        printf("Mio error inval parameters.\r\n");
        return FMIO_ERR_INVAL_PARM;
    }

    mio_instance_p->config = *mio_config_p;

    printf("mio_base_addr=%p.\r\n", mio_instance_p->config.mio_base_addr);
    ret = FMioFuncInit(mio_instance_p, FMIO_FUNC_SET_PWM);
    if (ret != FT_SUCCESS)
    {
        printf("Pwm mio init error.\r\n");
        return ret;
    }
    else
    {
        printf("Pwm mio function init ok.\r\n");
    }


    /* get standard config of pwm */
    pwm_config = *FPwmLookupConfig(FPWM0_ID);

    /* Modify configuration */
    pwm_config.pwm_base_addr = FMioFuncGetAddress(mio_instance_p, FMIO_FUNC_SET_PWM);
    pwm_config.irq_num[PWM_CHANNEL_USE] = FMioFuncGetIrqNum(mio_instance_p, FMIO_FUNC_SET_PWM);

    FPwmDeInitialize(pwm_instance_p);
    /* Initialization */
    ret = FPwmCfgInitialize(pwm_instance_p, &pwm_config);
    if(ret != FT_SUCCESS)
    {
        return ret;
    }

    /*  callback function for interrupt  */
 
    printf("Pwm channel base addr:0x%x.\r\n",
            pwm_instance_p->config.pwm_base_addr);
    
    return ret;
}
#endif

/**
 * @name: FPwmInitTest
 * @msg:  init pwm
 * @param {u32} pwm_id, pwm id number
 * @return {u32} err code information
 */
u32 FPwmInitTest(u32 pwm_id)
{
    FASSERT(pwm_id < FPWM_NUM);
    u32 ret = FPWM_SUCCESS;
#if defined(TARDIGRADE)
    ret = FMioPwmInit();
#else
    /* set channel 0 and 1 iopad*/
    FIOPadSetPwmMux(pwm_id, 0); 
    FIOPadSetPwmMux(pwm_id, 1);

    memset(&pwm_ctrl, 0, sizeof(pwm_ctrl));
    memset(&pwm_config, 0, sizeof(pwm_config));
    pwm_config = *FPwmLookupConfig(pwm_id);
    ret = FPwmCfgInitialize(&pwm_ctrl, &pwm_config);
#endif
    return ret;
}

u32 FPwmConfigTest(u32 channel, u16 div, u16 pwm_period, u16 pwm_pulse)
{
    FPwmVariableConfig pwm_cfg;
    FPwmDbVariableConfig db_cfg;
    FError ret = FPWM_SUCCESS;
    static boolean db_config_enable = DB_ENABLE; /* whether enable pwm db configuration */

    memset(&pwm_cfg, 0, sizeof(pwm_cfg));

    
#if defined(CONFIG_TARGET_E2000)
    memset(&db_cfg, 0, sizeof(db_cfg));

    /* the pwm reset only once */
    if (db_config_enable == TRUE)
    {
        db_cfg.db_rise_cycle = 500;
        db_cfg.db_fall_cycle = 500;
        db_cfg.db_polarity_sel = FPWM_DB_AHC;
        db_cfg.db_in_mode = FPWM_DB_IN_MODE_PWM0;
        db_cfg.db_out_mode = FPWM_DB_OUT_MODE_ENABLE_RISE_FALL;
        ret = FPwmDbVariableSet(&pwm_ctrl, &db_cfg);
        if (ret != FPWM_SUCCESS)
        {
            FPWM_TEST_ERROR("FPwmDbVariableSet failed.");
            return FPWM_ERR_CMD_FAILED;
        }
        db_config_enable = FALSE;
    }
#endif
    pwm_cfg.tim_ctrl_mode = FPWM_MODULO;
    pwm_cfg.tim_ctrl_div = div;
    pwm_cfg.pwm_period = pwm_period;
    pwm_cfg.pwm_pulse = pwm_pulse;
    pwm_cfg.pwm_mode = FPWM_OUTPUT_COMPARE;
    pwm_cfg.pwm_polarity = FPWM_POLARITY_NORMAL;
    pwm_cfg.pwm_duty_source_mode = FPWM_DUTY_CCR;
    ret = FPwmVariableSet(&pwm_ctrl, channel, &pwm_cfg);
    if (ret != FPWM_SUCCESS)
    {
        FPWM_TEST_ERROR("FPwmVariableSet failed.");
        return FPWM_ERR_CMD_FAILED;
    }

    return ret;
}

void FPwmPulseSetTest(u32 channel, u16 pwm_duty)
{
    FPwmPulseSet(&pwm_ctrl, channel, pwm_duty);
}

/**
 * @name: PwmStartTest
 * @msg:  start pwm.
 * @param {u8} channel num
 * @return {void}
 */
void FPwmStartTest(u32 channel)
{
    FPwmEnable(&pwm_ctrl, channel);
}

/**
 * @name: FPwmStopTest
 * @msg:  stop pwm.
 * @param {u8} channel num
 * @return {void}
 */
void FPwmStopTest(u32 channel)
{
    FPwmDisable(&pwm_ctrl, channel);
}

/**
 * @name: FPwmDeinitTest
 * @msg:  deinit pwm.
 * @param {void}
 * @return {void}
 */
void FPwmDeinitTest(void)
{
    FPwmDeInitialize(&pwm_ctrl);
}

/**
 * @name: FPwmDebug
 * @msg:  printf some pwm registers value.
 * @param {void}
 * @return {void}
 */
void FPwmDebug(void)
{
#if defined(TARDIGRADE)
    FPwmDump(pwm_ctrl.config.pwm_base_addr);
#else
    FPwmDump(pwm_ctrl.config.db_base_addr);
#endif
}

static void FPwmCounterIrqCallback(void *args)
{
    FPwmCtrl *instance_p = (FPwmCtrl *)args;
    FPWM_TEST_INFO("Pwm%d irq counter callback.", instance_p->config.instance_id);
}

static void FPwmFifoEmptyIrqCallback(void *args)
{
    FPwmCtrl *instance_p = (FPwmCtrl *)args;
    FPWM_TEST_INFO("Pwm%d irq fifo empty callback", instance_p->config.instance_id);
}

static void FPwmIrqSet(FPwmCtrl *instance_p, u32 channel)
{

    u32 cpu_id;
    GetCpuId(&cpu_id);
    InterruptSetTargetCpus(instance_p->config.irq_num[channel], cpu_id);

    FPwmRegisterInterruptHandler(instance_p, FPWM_INTR_EVENT_COUNTER,
                                 FPwmCounterIrqCallback, (void *)instance_p);

    FPwmRegisterInterruptHandler(instance_p, FPWM_INTR_EVENT_FIFO_EMPTY,
                                 FPwmFifoEmptyIrqCallback, (void *)instance_p);

    InterruptSetPriority(instance_p->config.irq_num[channel], instance_p->config.irq_prority[channel]);
    InterruptInstall(instance_p->config.irq_num[channel], FPwmIntrHandler, (void *)instance_p, "pwm");
    InterruptUmask(instance_p->config.irq_num[channel]);
}

/**
 * @name: FPwmInterruptInitTest
 * @msg:  pwm interrupt Init.
 * @param {u8} channel num
 * @return {void}
 */
void FPwmInterruptInitTest(u32 channel)
{
    /* set pwm irq handler */
    FPwmIrqSet(&pwm_ctrl, channel);
}

void FPwmInterruptDeinitTest(u32 channel)
{
    /* interrupt deinit */
    InterruptMask(pwm_ctrl.config.irq_num[channel]);
}

/* auto test pwm functions */
u32 FPwmAutoTest(u32 pwm_id)
{
    FASSERT(pwm_id < FPWM_NUM);
    u32 ret = FPWM_SUCCESS;
    FPwmVariableConfig pwm_cfg;
    FPwmDbVariableConfig db_cfg;
    static boolean db_config_enable = DB_ENABLE; /* whether enable pwm db configuration */
    
#if defined(TARDIGRADE)
    FMioPwmInit();
#else   
    /* set channel 0 and 1 iopad*/
    FIOPadSetPwmMux(pwm_id, 0);
    FIOPadSetPwmMux(pwm_id, 1);

    memset(&pwm_ctrl, 0, sizeof(pwm_ctrl));
    memset(&pwm_config, 0, sizeof(pwm_config));
    pwm_config = *FPwmLookupConfig(pwm_id);
    ret = FPwmCfgInitialize(&pwm_ctrl, &pwm_config);
    if (ret != FPWM_SUCCESS)
    {
        FPWM_TEST_ERROR("FPwmCfgInitialize failed.");
        return FPWM_ERR_CMD_FAILED;
    }

    memset(&db_cfg, 0, sizeof(db_cfg));
    /* the pwm reset only once */
    if (db_config_enable == TRUE)
    {
        db_cfg.db_rise_cycle = 500;
        db_cfg.db_fall_cycle = 500;
        db_cfg.db_polarity_sel = FPWM_DB_AHC;
        db_cfg.db_in_mode = FPWM_DB_IN_MODE_PWM0;
        db_cfg.db_out_mode = FPWM_DB_OUT_MODE_ENABLE_RISE_FALL;
        ret = FPwmDbVariableSet(&pwm_ctrl, &db_cfg);
        if (ret != FPWM_SUCCESS)
        {
            FPWM_TEST_ERROR("FPwmDbVariableSet failed.");
            return FPWM_ERR_CMD_FAILED;
        }
    }
#endif

    memset(&pwm_cfg, 0, sizeof(pwm_cfg));
    pwm_cfg.tim_ctrl_mode = FPWM_MODULO;
    pwm_cfg.tim_ctrl_div = 500 - 1;
    pwm_cfg.pwm_period = 10000;
    pwm_cfg.pwm_pulse = 2000;
    pwm_cfg.pwm_mode = FPWM_OUTPUT_COMPARE;
    pwm_cfg.pwm_polarity = FPWM_POLARITY_NORMAL;
    pwm_cfg.pwm_duty_source_mode = FPWM_DUTY_CCR;
    ret = FPwmVariableSet(&pwm_ctrl, PWM_CHANNEL_USE, &pwm_cfg);
    if (ret != FPWM_SUCCESS)
    {
        FPWM_TEST_ERROR("FPwmVariableSet failed.");
        return FPWM_ERR_CMD_FAILED;
    }

    memset(&pwm_cfg, 0, sizeof(pwm_cfg));

    FPwmVariableGet(&pwm_ctrl, PWM_CHANNEL_USE, &pwm_cfg);
    printf("FPwmVariableGet:\n");
    printf("pwm_cfg.tim_ctrl_mode = %d\n", pwm_cfg.tim_ctrl_mode);
    printf("pwm_cfg.tim_ctrl_div = %d\n", pwm_cfg.tim_ctrl_div);
    printf("pwm_cfg.pwm_period = %d\n", pwm_cfg.pwm_period);
    printf("pwm_cfg.pwm_pulse = %d\n", pwm_cfg.pwm_pulse);
    printf("pwm_cfg.pwm_mode = %d\n", pwm_cfg.pwm_mode);
    printf("pwm_cfg.pwm_polarity = %d\n", pwm_cfg.pwm_polarity);
    printf("pwm_cfg.pwm_duty_source_mode = %d\n", pwm_cfg.pwm_duty_source_mode);

    FPwmEnable(&pwm_ctrl, PWM_CHANNEL_USE);

    for (int i = 0; i < PWM_PULSE_CHANGE_TIME; i++)
    {
        pwm_cfg.pwm_pulse = (pwm_cfg.pwm_pulse + PWM_PULSE_CHANGE) % pwm_cfg.pwm_period;
        FPwmPulseSet(&pwm_ctrl, PWM_CHANNEL_USE, pwm_cfg.pwm_pulse);
		#if defined(TARDIGRADE)
        /* toggle gpio output */
        FPwmGpioSet(&pwm_ctrl, PWM_CHANNEL_USE, (i%2));
		#endif
        printf("count= %d, pwm_pulse = %d, pwm_period=%d\n", i, pwm_cfg.pwm_pulse, pwm_cfg.pwm_period);
        fsleep_seconds(2);
    }

    FPwmDisable(&pwm_ctrl, PWM_CHANNEL_USE);

    FPwmDeInitialize(&pwm_ctrl);

    return ret;
}
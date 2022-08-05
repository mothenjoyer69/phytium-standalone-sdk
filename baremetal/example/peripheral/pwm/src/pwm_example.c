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
 * Date: 2022-07-7 14:53:42
 * LastEditTime: 2022-7-7 17:48:42
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#include <stdio.h>
#include <string.h>
#include <generic_timer.h>
#include "ft_assert.h"
#include "interrupt.h"
#include "parameters.h"
#include "fpwm.h"
#include "fpwm_hw.h"
#include "cpu_info.h"
#include "fiopad_comm.h"

static FPwmCtrl pwm_ctrl;
static FPwmConfig pwm_config;

#define FPWM_TEST_DEBUG_TAG "FPWM_TEST"
#define FPWM_TEST_DEBUG(format, ...) FT_DEBUG_PRINT_D(FPWM_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define FPWM_TEST_INFO(format, ...)  FT_DEBUG_PRINT_I(FPWM_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define FPWM_TEST_WARRN(format, ...) FT_DEBUG_PRINT_W(FPWM_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define FPWM_TEST_ERROR(format, ...) FT_DEBUG_PRINT_E(FPWM_TEST_DEBUG_TAG, format, ##__VA_ARGS__)

/**
 * @name: FPwmInitTest
 * @msg:  init pwm 
 * @param {u32} pwm_id, pwm id number
 * @return {u32} err code information
 */
u32 FPwmInitTest(u32 pwm_id)
{
    FASSERT(pwm_id < FPWM_INSTANCE_NUM);
    u32 ret = FPWM_SUCCESS;
    
    /* set channel 0 and 1 iopad*/
    FIOPadSetPwmMux(pwm_id, 0); 
    FIOPadSetPwmMux(pwm_id, 1);

    memset(&pwm_ctrl, 0, sizeof(pwm_ctrl));
    memset(&pwm_config, 0, sizeof(pwm_config));
    pwm_config = *FPwmLookupConfig(pwm_id);
    FPwmCfgInitialize(&pwm_ctrl, &pwm_config);

}

u32 FPwmConfigTest(u8 channel, u16 div, u16 pwm_period, u16 pwm_pulse)
{
    FPwmVariableConfig pwm_cfg;
    FPwmDbVariableConfig db_cfg;
    FError ret = FPWM_SUCCESS;
    static boolean db_config_enable = TRUE; /* whether enable pwm db configuration */

    memset(&pwm_cfg, 0, sizeof(pwm_cfg));
    memset(&db_cfg, 0, sizeof(db_cfg));

    /* the pwm reset only once */
    if (db_config_enable == TRUE)
    {
        db_cfg.db_rise_cycle = 500;
        db_cfg.db_fall_cycle = 500;
        db_cfg.db_polarity_sel = FPWM_DB_AHC;
        db_cfg.db_in_mode = FPWM_DB_IN_MODE_PWM0;
        ret = FPwmDbVariableInit(&pwm_ctrl, &db_cfg);
        if (ret != FPWM_SUCCESS)
        {
            printf("FPwmDbVariableInit failed.\n");
            return FPWM_ERR_CMD_FAILED;
        }
        db_config_enable = FALSE;
    }

    pwm_cfg.tim_ctrl_mode = FPWM_MODULO;
    pwm_cfg.tim_ctrl_div = div;
    pwm_cfg.pwm_period = pwm_period;
    pwm_cfg.pwm_pulse = pwm_pulse;
    pwm_cfg.pwm_mode = FPWM_OUTPUT_COMPARE;
    pwm_cfg.pwm_polarity = FPWM_POLARITY_NORMAL;
    pwm_cfg.pwm_duty_source_mode = FPWM_DUTY_CCR;
    ret = FPwmVariableInit(&pwm_ctrl, channel, &pwm_cfg);
    if(ret != FPWM_SUCCESS)
    {
        printf("FPwmVariableInit failed.\n");
        return FPWM_ERR_CMD_FAILED;
    }

    return ret;
}

void FPwmPulseSetTest(u8 channel, u16 pwm_duty)
{
    FPwmPulseSet(&pwm_ctrl, channel, pwm_duty);
}

/**
 * @name: PwmStartTest
 * @msg:  start pwm.
 * @param {u8} channel num
 * @return {void} 
 */
void FPwmStartTest(u8 channel)
{
    FPwmEnable(&pwm_ctrl, channel);
}

/**
 * @name: FPwmStopTest
 * @msg:  stop pwm.
 * @param {u8} channel num
 * @return {void} 
 */
void FPwmStopTest(u8 channel)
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
    FPwmDump(pwm_ctrl.config.db_base_addr);
}

static void FPwmCounterIrqCallback(void *args)
{
    FPwmCtrl *instance_p = (FPwmCtrl *)args;
    FPWM_TEST_INFO("Pwm%d irq counter callback", instance_p->config.instance_id);
}

static void FPwmFifoEmptyIrqCallback(void *args)
{
	FPwmCtrl *instance_p = (FPwmCtrl *)args;
	FPWM_TEST_INFO("Pwm%d irq fifo empty callback", instance_p->config.instance_id);
}

static void FPwmIrqSet(FPwmCtrl *instance_p, u8 channel)
{

    u32 cpu_id;
    GetCpuId(&cpu_id);
    printf("cpu_id is cpu_id %d \r\n",cpu_id);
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
void FPwmInterruptInitTest(u8 channel)
{
    /* set pwm irq handler */
    FPwmIrqSet(&pwm_ctrl, channel);
}

void FPwmInterruptDeinitTest(u8 channel)
{
    /* interrupt deinit */
    InterruptMask(pwm_ctrl.config.irq_num[channel]);
}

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
 * FilePath: tacho_example.c
 * Date: 2022-05-10 16:33:41
 * LastEditTime: 2022-05-10 17:10:26
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include <string.h>
#include "kernel.h"
#include "ftimer_tacho.h"
#include "timer_tacho_example.h"
#include "parameters.h"
#include "interrupt.h"
#include "fsleep.h"
#include "ft_assert.h"
#include "fpinctrl.h"
#include "cpu_info.h"

#define MAX_32_VAL GENMASK(31, 0)
#define MAX_64_VAL GENMASK_ULL(63, 0)

#define TACHO_MAX   10000
#define TACHO_MIN   10
#define TACHO_PERIOD 1000000 /* 1000000/50000000 = 0.02s  20ms ticks period at 50Mhz pclk*/

static FTimerTachoCtrl tacho;
static TachoTestConfigs tachocfg;
static InterruptDrvType finterrupt;

/************************** Function Prototypes ******************************/
static void TachOverIntrHandler(void *param)
{
    FTimerTachoCtrl *instance_p = (FTimerTachoCtrl *)param;
    u32 irqID = TIMER_TACHO_IRQ_ID(instance_p->config.id);
    InterruptMask(irqID);
    u32 rpm;
    FTachoGetFanRPM(instance_p,&rpm);
    printf("TachOver intr,tacho id: %d,rpm:%d.\r\n", instance_p->config.id,rpm);
    InterruptUmask(irqID);
}

static void CapIntrHandler(void *param)
{
    FTimerTachoCtrl *instance_p = (FTimerTachoCtrl *)param;
    printf("TachCapt intr,tacho id: %d", instance_p->config.id);
}

static void TachUnderIntrHandler(void *param)
{
    FTimerTachoCtrl *instance_p = (FTimerTachoCtrl *)param;
    u32 irqID = TIMER_TACHO_IRQ_ID(instance_p->config.id);
    InterruptMask(irqID);
    u32 rpm;
    FTachoGetFanRPM(instance_p,&rpm);
    printf("TachUnder intr,tacho id: %d,rpm:%d.\r\n", instance_p->config.id,rpm);
    InterruptUmask(irqID);
}

void TachoDisableIntr(FTimerTachoCtrl *instance_p)
{
    u32 irqID = TIMER_TACHO_IRQ_ID(instance_p->config.id);

    InterruptMask(irqID);
}

void TachoEnableIntr(FTimerTachoCtrl *instance_p)
{
    FASSERT(instance_p);

    u32 irqID = TIMER_TACHO_IRQ_ID(instance_p->config.id);

    /* gic initialize */
    InterruptInit(&finterrupt,INTERRUPT_DRV_INTS_ID,INTERRUPT_ROLE_MASTER);

    u32 cpu_id;
    GetCpuId(&cpu_id);
    printf("cpu_id is cpu_id %d \r\n",cpu_id);
    InterruptSetTargetCpus(irqID, cpu_id);
    
    /* disable timer irq */
    InterruptMask(irqID);

    /* umask timer irq */
    InterruptSetPriority(irqID, instance_p->config.irq_priority);
    InterruptInstall(irqID, FTimerTachoIntrHandler, instance_p, instance_p->config.name);

    FTimerTachoSetIntr(instance_p);
    /* enable irq */
    InterruptUmask(irqID);

    return;
}

static FError FTachoCfgInit(const TachoTestConfigs *tachocfg_p)
{
    u32 ret = FTIMER_TACHO_SUCCESS;

    FTimerTachoConfig *pconfig = &tacho.config;
    memset(&tacho, 0, sizeof(tacho));
    /* tacho  */
    FTachoGetDefConfig(tachocfg_p->id,pconfig);

    if (tachocfg_p->work_mode == FTIMER_WORK_MODE_TACHO)
    {
        pconfig->work_mode = FTIMER_WORK_MODE_TACHO;

        if (tachocfg_p->bits32 == FTIMER_32_BITS)
        {
            pconfig->timer_bits = FTIMER_32_BITS;
        }
        else
        {
            pconfig->timer_bits = FTIMER_64_BITS;
        }

        if(tachocfg_p->restart_mode)
        {
            pconfig->timer_mode = FTIMER_RESTART;   
        }
        else
        {
            pconfig->timer_mode = FTIMER_FREE_RUN;
        }

        FTimerRegisterEvtCallback(&tacho, FTACHO_EVENT_OVER, TachOverIntrHandler);
        FTimerRegisterEvtCallback(&tacho, FTACHO_EVENT_UNDER, TachUnderIntrHandler);
    }
    else
    {
        pconfig->work_mode = FTIMER_WORK_MODE_CAPTURE;
        FTimerRegisterEvtCallback(&tacho, FTACHO_EVENT_CAPTURE, CapIntrHandler);
    }

    if(tachocfg_p->edge_mode == FTACHO_RISING_EDGE)
    {
        pconfig->edge_mode = FTACHO_RISING_EDGE;
    }
    else if(tachocfg_p->edge_mode == FTACHO_FALLING_EDGE)
    {
        pconfig->edge_mode = FTACHO_FALLING_EDGE;
    }
    else
    {
        pconfig->edge_mode = FTACHO_DOUBLE_EDGE;
    }
    
    switch (tachocfg_p->jitter_level)
    {
    case FTACHO_JITTER_LEVEL0:
        pconfig->jitter_level = FTACHO_JITTER_LEVEL0;
        break;
    case FTACHO_JITTER_LEVEL1:
        pconfig->jitter_level = FTACHO_JITTER_LEVEL1;
        break;
    case FTACHO_JITTER_LEVEL2:
        pconfig->jitter_level = FTACHO_JITTER_LEVEL2;
        break;
    case FTACHO_JITTER_LEVEL3:
        pconfig->jitter_level = FTACHO_JITTER_LEVEL3;
        break;
    default:
        pconfig->jitter_level = FTACHO_JITTER_LEVEL0;
        break;
    }

    if (tachocfg_p->plus_num != 0)
    {
        pconfig->plus_num = tachocfg_p->plus_num;
    }

    ret = FTachoInit(&tacho, pconfig);
}

static void FTachoSetIoMux(u32 instance_id)
{
    switch (instance_id)
    {
#if defined(CONFIG_TARGET_E2000D)
    case TACHO_INSTANCE_0:
        FPinSetFunc(FIOPAD_AN53_PAD, FPIN_FUNC1);
        break;
    case TACHO_INSTANCE_1:
        FPinSetFunc(FIOPAD_AJ55_PAD, FPIN_FUNC1);
        break;
    case TACHO_INSTANCE_2:
        FPinSetFunc(FIOPAD_AG55_PAD, FPIN_FUNC1);
        break;
    case TACHO_INSTANCE_3:
        FPinSetFunc(FIOPAD_AE55_PAD, FPIN_FUNC1);
        break;
#endif
#if defined(CONFIG_TARGET_E2000Q)
    case TACHO_INSTANCE_0:
        FPinSetFunc(FIOPAD_AN57_PAD, FPIN_FUNC1);
        break;
    case TACHO_INSTANCE_1:
        FPinSetFunc(FIOPAD_AJ59_PAD, FPIN_FUNC1);
        break;
    case TACHO_INSTANCE_2:
        FPinSetFunc(FIOPAD_AG59_PAD, FPIN_FUNC1);
        break;
    case TACHO_INSTANCE_3:
        FPinSetFunc(FIOPAD_AE59_PAD, FPIN_FUNC1);
        break;   
#endif
#if defined(CONFIG_TARGET_E2000S)
    case TACHO_INSTANCE_0:
        FPinSetFunc(FIOPAD_AN53_PAD, FPIN_FUNC1);
        break;
    case TACHO_INSTANCE_1:
        FPinSetFunc(FIOPAD_AJ55_PAD, FPIN_FUNC1);
        break;
    case TACHO_INSTANCE_2:
        FPinSetFunc(FIOPAD_AG55_PAD, FPIN_FUNC1);
        break;
    case TACHO_INSTANCE_3:
        FPinSetFunc(FIOPAD_AE55_PAD, FPIN_FUNC1);
        break;
    case TACHO_INSTANCE_4:
        FPinSetFunc(FIOPAD_AC53_PAD, FPIN_FUNC1);
        break;
    case TACHO_INSTANCE_5:
        FPinSetFunc(FIOPAD_BA49_PAD, FPIN_FUNC1);
        break;
    case TACHO_INSTANCE_6:
        FPinSetFunc(FIOPAD_C33_PAD, FPIN_FUNC1);
        break;
    case TACHO_INSTANCE_7:
        FPinSetFunc(FIOPAD_A37_PAD, FPIN_FUNC1);
        break;
    case TACHO_INSTANCE_8:
        FPinSetFunc(FIOPAD_A41_PAD, FPIN_FUNC1);
        break;
    case TACHO_INSTANCE_9:
        FPinSetFunc(FIOPAD_A43_PAD, FPIN_FUNC1);
        break;
    case TACHO_INSTANCE_10:
        FPinSetFunc(FIOPAD_C45_PAD, FPIN_FUNC1);
        break;
    case TACHO_INSTANCE_11:
        FPinSetFunc(FIOPAD_A29_PAD, FPIN_FUNC1);
        break;
    case TACHO_INSTANCE_12:
        FPinSetFunc(FIOPAD_C27_PAD, FPIN_FUNC1);
        break;
    case TACHO_INSTANCE_13:
        FPinSetFunc(FIOPAD_AA45_PAD, FPIN_FUNC1);
        break;
    case TACHO_INSTANCE_14:
        FPinSetFunc(FIOPAD_AA47_PAD, FPIN_FUNC1);
        break;
    case TACHO_INSTANCE_15:
        FPinSetFunc(FIOPAD_G55_PAD, FPIN_FUNC1);
        break;
#endif
    default:
        FASSERT(0);
        break;
    }
}

FError FTachoFunctionInit(u8 id,boolean tacho_mode)
{
    u32 ret;
    tachocfg.id = id;
    tachocfg.edge_mode = FTACHO_RISING_EDGE;/* Not open operation interface for cmd */
    tachocfg.jitter_level = FTACHO_JITTER_LEVEL0;/* Not open operation interface for cmd */
    tachocfg.bits32 = FTIMER_32_BITS;/* Use capture mode, Not open operation interface for cmd.*/
    tachocfg.restart_mode = FTIMER_RESTART;/* Use capture mode, Not open operation interface for cmd.*/
    tachocfg.plus_num = TACHO_PERIOD;
    if (tacho_mode)
    {
        tachocfg.work_mode = FTIMER_WORK_MODE_TACHO;
        FTachoSetMaxMin(TACHO_MAX,TACHO_MIN);/* Not open operation interface for cmd */
    }
    else
    {
        tachocfg.work_mode = FTIMER_WORK_MODE_CAPTURE;
    }

    FTachoSetIoMux(tachocfg.id);
    
    ret = FTachoCfgInit(&tachocfg);
    if (ret != FT_SUCCESS)
    {
        return ret;
    }

    TachoEnableIntr(&tacho);

    FTimerStart(&tacho);
}

static void FTachoSetMaxMin(u32 over_limt,u32 under_limt)
{
    FTachoSetOverLimit(&tacho, over_limt);
    FTachoSetUnderLimit(&tacho, under_limt);
}

FError FTachoGetRPM(void)
{
    u32 TachoRPM;
    u32 ret = FTIMER_TACHO_SUCCESS;

    ret = FTachoGetFanRPM(&tacho,&TachoRPM);
    if (ret != FTIMER_TACHO_SUCCESS)
    {
        printf("Tachometer get error,please check init.\r\n");
        return ret;
    }

    printf("Tachometer RPM :%d .\r\n",TachoRPM);

    return ret;
}

void FTachoPrintCaptureCnt(void)
{
    u32 cnt;
    cnt = FTachoGetCaptureCnt(&tacho);
    printf("****Get CaptureCnt is :%d./r/n",cnt);
}

void FTachoDeinitTest(void)
{
    /* disable tacho irq */
    TachoDisableIntr(&tacho);
    FTachoDeInit(&tacho);
    return;
}

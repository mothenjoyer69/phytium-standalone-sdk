/*
 * Copyright : (C) 2022 Phytium Information Technology, Inc.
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
 * FilePath: timer.c
 * Date: 2022-08-23 09:17:20
 * LastEditTime: 2022-08-23 09:17:20
 * Description:  This file is for provide the timer for test
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------  -------- --------------------------------------
 *  1.0  Wangzq     2022/12/20  Modify the format and establish the version
 */

/***************************** Include Files *********************************/

#include "fgeneric_timer.h"
#include "finterrupt.h"
#include "ftypes.h"
#include "fparameters.h"
#include "lv_port_disp.h"

/************************** Variable Definitions *****************************/
#ifdef __aarch64__
    volatile u64 timer_hz = 1000;
#else
    volatile u32 timer_hz = 1000;
#endif

/************************** Function Prototypes ******************************/
static void GenericTimerIrq(s32 vector, void *param)
{

    lv_tick_inc(1);
    GenericTimerSetTimerValue(GENERIC_TIMER_ID0, GenericTimerFrequecy() / timer_hz);
}

static void TimerSetup(void)
{
    u32 cntFrq;

    /* disable timer and get system frequency */
    GenericTimerStop(GENERIC_TIMER_ID0);
    cntFrq = GenericTimerFrequecy();

    /* set tick rate */
    GenericTimerSetTimerValue(GENERIC_TIMER_ID0, cntFrq / timer_hz);
    GenericTimerInterruptEnable(GENERIC_TIMER_ID0);
}

static void TimerSetupInterrupts(void)
{
    /* set generic timer intrrupt */
    InterruptSetPriority(GENERIC_TIMER_NS_IRQ_NUM, 0);

    /* install tick handler */
    InterruptInstall(GENERIC_TIMER_NS_IRQ_NUM, GenericTimerIrq,
                     (void *)timer_hz, "GenericTimerTick");
}

void TimerInit(void)
{
    TimerSetup();
    TimerSetupInterrupts();
}

void TimerEnable(void)
{
    /* enable intrrupt */
    InterruptUmask(GENERIC_TIMER_NS_IRQ_NUM);
    GenericTimerStart(GENERIC_TIMER_ID0);
}

void TimerDisable(void)
{
    /* enable intrrupt */
    InterruptMask(GENERIC_TIMER_NS_IRQ_NUM);
    GenericTimerStop(GENERIC_TIMER_ID0);
}

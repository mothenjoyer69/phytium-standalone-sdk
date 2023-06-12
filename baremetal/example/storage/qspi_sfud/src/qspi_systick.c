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
 * FilePath: qspi_systick.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:46:24
 * Description:  This file is for the qspi systick functions
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   wangxiaodong  2022/3/29    first release
 * 1.1   wangxiaodong  2022/6/17    improve functions
 */

#include "fgeneric_timer.h"
#include "finterrupt.h"

#define SYS_TICKRATE_HZ 100
#define SYS_TICKINTR_PRIORITY  IRQ_PRIORITY_VALUE_11

static volatile u32 generic_tick;

static void FQspiTimerHandler(s32 vector, void *param)
{
    generic_tick++;
    GenericTimerSetTimerValue(GENERIC_TIMER_ID0, GenericTimerFrequecy() / SYS_TICKRATE_HZ);
}

void FQspiSetupSystick()
{
    /* stop timer */
    GenericTimerStop(GENERIC_TIMER_ID0);
    
    /* setup and enable intrrupt */
    InterruptSetPriority(GENERIC_TIMER_NS_IRQ_NUM, SYS_TICKINTR_PRIORITY);
    InterruptInstall(GENERIC_TIMER_NS_IRQ_NUM, FQspiTimerHandler, NULL, NULL);
    InterruptUmask(GENERIC_TIMER_NS_IRQ_NUM);
    GenericTimerInterruptEnable(GENERIC_TIMER_ID0);

	GenericTimerSetTimerValue(GENERIC_TIMER_ID0, GenericTimerFrequecy() / SYS_TICKRATE_HZ);

	GenericTimerStart(GENERIC_TIMER_ID0);

}

u32 FQspiGetTick()
{
    return generic_tick;
}

u32 FQspiTickCastSeconds(u32 tick)
{
    return (u32)(tick / (u32)SYS_TICKRATE_HZ);
}

u32 FQspiTickCastMilliSec(u32 tick)
{
    return (u32)(tick % (u32) SYS_TICKRATE_HZ / (((u32)SYS_TICKRATE_HZ * 1 + 999) / 1000));
}
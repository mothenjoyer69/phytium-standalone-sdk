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
 * FilePath: fgeneric_timer.c
 * Date: 2022-02-10 14:53:41
 * LastEditTime: 2022-02-17 17:32:59
 * Description:  This file provides the common helper routines for the generic timer API's 
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 *  1.0  huanghe	2021/11/13		initialization
 *  1.1  zhugengyu 2022/6/3     add tick api
 */

#include "fparameters.h"
#include "fgeneric_timer.h"
#include "faarch64.h"
#include "sdkconfig.h"

#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#ifdef CONFIG_USE_SYS_TICK
    #include "fassert.h"
    #include "finterrupt.h"

    static volatile u64 genericTick;
    static GenericTimerTickHandler usr_tick_handler = NULL;
#endif

void GenericTimerStart(void)
{
    u64 ctrl = AARCH64_READ_SYSREG(cntp_ctl_el0);

    if (!(ctrl & (1 << 0)))
    {
        ctrl |= (1 << 0);
        AARCH64_WRITE_SYSREG(cntp_ctl_el0, ctrl);
        DSB();
        ISB();
    }
}

void GenericTimerStop(void)
{
    u64 ctrl = AARCH64_READ_SYSREG(cntp_ctl_el0);
    if ((ctrl & (1 << 0)))
    {
        ctrl &= ~(1 << 0);
        AARCH64_WRITE_SYSREG(cntp_ctl_el0, ctrl);
        DSB();
        ISB();
    }
}

void GenericTimerInterruptEnable(void)
{
    u64 ctrl = AARCH64_READ_SYSREG(cntp_ctl_el0);

    if (ctrl & (1 << 1))
    {
        ctrl &= ~(1 << 1);
        AARCH64_WRITE_SYSREG(cntp_ctl_el0, ctrl);
        DSB();
        ISB();
    }
}

void GenericTimerInterruptDisable(void)
{
    u64 ctrl = AARCH64_READ_SYSREG(cntp_ctl_el0);
    if (!(ctrl & (1 << 1)))
    {
        ctrl |= (1 << 1);
        AARCH64_WRITE_SYSREG(cntp_ctl_el0, ctrl);
        DSB();
        ISB();
    }
}

u64 GenericTimerFrequecy(void)
{
    u64 rate = AARCH64_READ_SYSREG(cntfrq_el0);
    return (rate != 0) ? rate : 1000000;
}

u64 GenericTimerRead(void)
{
    return AARCH64_READ_SYSREG(cntpct_el0);
}

void GenericTimerCompare(u64 interval)
{
    AARCH64_WRITE_SYSREG(cntp_tval_el0, interval);
    DSB();
    ISB();
}

#ifdef CONFIG_USE_SYS_TICK
static void GenericTimerClearTickIntr(u64 tickRateHz)
{
    GenericTimerCompare(GenericTimerFrequecy() / tickRateHz);
}

static void GenericTimerTickIntrHandler(s32 vector, void *param)
{
    u64 tickRateHz = (u64)param;
    (void)vector;
    genericTick++;                         /* tick */
    GenericTimerClearTickIntr(tickRateHz); /* clear tick intrrupt */

    if (usr_tick_handler) /* execute user handler */
    {
        usr_tick_handler();
    }
}
#endif

void GenericTimerSetupSystick(u64 tickRateHz, GenericTimerTickHandler tickHandler, u32 intrPrority)
{
#ifdef CONFIG_USE_SYS_TICK
    u32 cntFrq;

    /* disable timer and get system frequency */
    GenericTimerStop();
    cntFrq = GenericTimerFrequecy();

    /* set tick rate */
    GenericTimerCompare(cntFrq / tickRateHz);
    GenericTimerInterruptEnable();

    /* set generic timer intrrupt */
    InterruptSetPriority(GENERIC_TIMER_NS_IRQ_NUM, intrPrority);

    /* install tick handler */
    usr_tick_handler = tickHandler;
    InterruptInstall(GENERIC_TIMER_NS_IRQ_NUM, GenericTimerTickIntrHandler,
                     (void *)tickRateHz, "GenericTimerTick");

    /* enable intrrupt */
    InterruptUmask(GENERIC_TIMER_NS_IRQ_NUM);
    GenericTimerStart();
#endif
}

u64 GenericGetTick(void)
{
#ifdef CONFIG_USE_SYS_TICK
    return genericTick;
#else
    return 0xffULL;
#endif
}
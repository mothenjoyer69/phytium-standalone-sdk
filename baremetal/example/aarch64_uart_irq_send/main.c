/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-06-22 10:23:24
 * @LastEditTime: 2021-06-30 21:12:16
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include "fsleep.h"
#include <stdio.h>
#include "parameters.h"
#include "gicv3.h"
#include "exception.h"
#include "trap.h"
#include "generic_timer.h"
#include "interrupt.h"
#include "ft_assert.h"
#include "stdio.h"

extern void Uart1Init(void);
extern void Uart1TestIrq(void);

void float_test()
{
    float a = 0;
    float b = 0;
    float c;

    /*  trap an floating exception */
    c = 0.0 / 0.0;

    printf("a %f, b %f, c %f\n", a, b, c);
}

void common_trap_handler(exception_frame *exc)
{
    if ((exc->exc_type & 0xff) == AARCH64_EXC_SYNC_SPX)
    {
        // printf("AARCH64_EXC_SYNC_SPX)\r\n");
        SerrHandle(exc);
    }

    if ((exc->exc_type & 0xff) == AARCH64_EXC_IRQ_SPX)
    {
        // printf("AARCH64_EXC_IRQ_SPX)\r\n");
        IrqHandleException(exc);
    }
    return;
}

static void irq_timer(void *param)
{
    printf("irq is under process \r\n");
    GenericTimerCompare(48000000 * 2);
}

u32 PlatformGetGicDistBase(void)
{
    return GICV3_BASEADDRESS;
}

void irq_test_init(void)
{
    /* interrupt init */
    ArmGicRedistAddressSet(0, GICV3_RD_BASEADDRESS + 0, 0);
    InterruptInit();

    ArmGicDumpType(0);
    ArmGicDump(0);

    // GenericTimerCompare(48000000 * 2);
    // Aarch64TimerStart();
    // Aarch64TimerInterruptEnable();

    // InterruptSetPriority(30, 0);
    // InterruptInstall(30, irq_timer, NULL, "tick");
    // InterruptUmask(30);
}

void vMainAssertCalled(const char *pcFileName, uint32_t ulLineNumber)
{
    printf("Assert Error is %s : %d \r\n", pcFileName, ulLineNumber);
    for (;;)
        ;
}

static void AssertCallback(const char *File, s32 Line)
{
    printf("Assert Error is %s : %d \r\n", File, Line);
}

int main(void)
{
    FtAssertSetCb((FtAssertCallback)AssertCallback);
    irq_test_init();
    float_test();
    Uart1Init();
    Uart1TestIrq();
    while (1)
    {
    }
}
/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-07-01 15:45:48
 * @LastEditTime: 2021-07-01 15:47:10
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#include <stdio.h>
#include "parameters.h"
#include "ft_types.h"
#include "generic_timer.h"
#include "gicv3.h"
#include "interrupt.h"

const u32 tickRateHz = GENERIC_TIMER_CLK_FREQ * 2; // set as 2 sec pre tick
const u32 irqPriority = 50;
const u32 irqID = 30;

void TickHandler(s32 vector, void *param)
{
    printf("irq ticked\r\n");
    Aarch32TimerCompare(tickRateHz);
}

u32 PlatformGetGicDistBase(void)
{
    return GICV3_BASEADDRESS;
}

void ArchTimerTest()
{
    Aarch32TimerCompare(tickRateHz); 
    Aarch32TimerStart();
    Aarch32TimerInterruptEnable();

    printf("timer init done\r\n");
    
    ArmGicRedistAddressSet(0, GICV3_RD_BASEADDRESS + 0, 0);
    InterruptInit();
    InterruptSetPriority(irqID, irqPriority);
    InterruptInstall(irqID, TickHandler, NULL, "tick");

    InterruptUmask(irqID);

    while (1)
    {
        
    }
}
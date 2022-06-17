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
 * Date: 2022-04-20 13:47:01
 * LastEditTime: 2022-04-20 13:47:01
 * Description:  This file is for 
 * 
 * Modify History: 
 *  Ver Who      Date        Changes
 * ----- ------     --------    --------------------------------------
 */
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
 * Date: 2022-04-11 15:01:13
 * LastEditTime: 2022-04-11 15:01:13
 * Description:  This file is for 
 * 
 * Modify History: 
 *  Ver Who      Date        Changes
 * ----- ------     --------    --------------------------------------
 */

#include "f_printk.h"
#include "lwip_port.h"
#include "generic_timer.h"
#include "interrupt.h"
#include "ft_types.h"
#include "parameters.h"

#ifdef __aarch64__
volatile u64 timer_hz = 1000 ;
#else
volatile u32 timer_hz = 1000 ;
#endif

extern volatile u32 timer_irq_cnt;
extern struct netif *echo_netif;

static void GenericTimerIrq(s32 vector, void *param)
{

    timer_irq_cnt++;

    GenericTimerCompare(GenericTimerFrequecy() / timer_hz);
}

static void TimerSetup(void)
 {
    u32 cntFrq;

    /* disable timer and get system frequency */
    GenericTimerStop();
    cntFrq = GenericTimerFrequecy();

    /* set tick rate */
    GenericTimerCompare(cntFrq / timer_hz);
    GenericTimerInterruptEnable();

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
    GenericTimerStart();
 }

void TimerDisable(void)
{
    /* enable intrrupt */
    InterruptMask(GENERIC_TIMER_NS_IRQ_NUM);
    GenericTimerStop();
}

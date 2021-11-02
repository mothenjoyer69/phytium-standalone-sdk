/*
 * Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-07-09 08:08:39
 * @LastEditTime: 2021-10-27 14:10:56
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include <stdio.h>
#include <stdlib.h>
#include "ft_types.h"
#include "generic_timer.h"
#include "aarch32.h"
#include "interrupt.h"
#include "parameters.h"

volatile static int done = 0;
volatile static int error = 0 ;

static void tskTestRand(s32 vector, void *param)
{
    int l;
    srand(0x1234);
    l = rand();
    printf("Rand1: %d\n", l);
    if (l != 869320854) {
        error++;
    }
    l = rand();
    printf("Rand2: %d\n", l);
    if (l != 1148737841) {
        error++;
    }
    done++;
    GenericTimerInterruptDisable() ;
}



void TestLibRandInit(void)
{
    u32 cntFrq ;
    int l;
    /* disable timer and get system frequency */
    GenericTimerStop();
    cntFrq = GenericTimerFrequecy();

    /* set tick rate */
    GenericTimerCompare(cntFrq / 1);
    GenericTimerInterruptEnable();

    InterruptSetPriority(GENERIC_TIMER_NS_IRQ_NUM, 0);
    InterruptInstall(GENERIC_TIMER_NS_IRQ_NUM, (IrqHandler)tskTestRand, NULL, "timer_isr");
    InterruptUmask(GENERIC_TIMER_NS_IRQ_NUM);
    
    
    GenericTimerStart();
    while(done == 0)
    {
    }
    srand(0x1234);
    l = rand();
    printf("Loop Rand1: %d\n", l);
    if (l != 869320854) {
        error++;
    }
    l = rand();
    printf("Loop Rand2: %d\n", l);
    if (l != 1148737841) {
        error++;
    }
    done++;

    printf("rand test is over") ;
}

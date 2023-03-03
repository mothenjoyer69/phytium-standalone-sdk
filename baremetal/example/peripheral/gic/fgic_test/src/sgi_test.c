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
 * FilePath: sgi_test.c
 * Date: 2022-04-08 13:17:09
 * LastEditTime: 2022-04-08 13:17:10
 * Description: This file is for software generated interrupts test function implementation.
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   huanghe  2022/4/8   init commit
 */
#include "ftypes.h"
#include "share_resource.h"
#include "finterrupt.h"
#include "fexception.h"
#include "fcache.h"
#include "fdebug.h"

#define FGIC_SGI_TEST_DEBUG_TAG "FGIC_SGI_TEST"

#define FGIC_SGI_TEST_DEBUG_I(format, ...) FT_DEBUG_PRINT_I(FGIC_SGI_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGIC_SGI_TEST_DEBUG_W(format, ...) FT_DEBUG_PRINT_W(FGIC_SGI_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGIC_SGI_TEST_DEBUG_E(format, ...) FT_DEBUG_PRINT_E(FGIC_SGI_TEST_DEBUG_TAG, format, ##__VA_ARGS__)


#define FGIC_SGI_0_VECT 0
#define FGIC_SGI_1_VECT 1
#define FGIC_SGI_2_VECT 2

#define FGIC_SGI_0_PRIORITY IRQ_PRIORITY_VALUE_12
#define FGIC_SGI_1_PRIORITY IRQ_PRIORITY_VALUE_8
#define FGIC_SGI_2_PRIORITY IRQ_PRIORITY_VALUE_0

typedef enum
{
    FGIC_SGI_SELF_TEST = 0,
    FGIC_SGI_OTHER_TEST,
    FGIC_SGI_PREEMPT_TEST,
} FGIC_SGI_TEST_MODE;

/* share buffer */

static u32 *share_flg_pointor ;
static u8 *share_recv_buffer;

static FGIC_SGI_TEST_MODE test_mode;
static u32 sgi_preempt_state ; /* 0 is initialization state ,1 is FGIC_SGI_1_VECT  finish test ,2 is FGIC_SGI_2_VECT  finish test */
static u32 sgi_self_test_flg ; /* 0 is initialization state ,1 is the state of receiving the correct feedback from FGIC SGI 0 PRIORITY  */

void FSgiTestIrqHandler(s32 vector, void *param)
{
    FGIC_SGI_TEST_DEBUG_I("FSgiTestIrqHandler");
    if (test_mode == FGIC_SGI_PREEMPT_TEST)
    {
        if (vector == FGIC_SGI_2_VECT)
        {
            FGIC_SGI_TEST_DEBUG_I("GET sgi 2 irq");
            sgi_preempt_state = 2;
            FGIC_SGI_TEST_DEBUG_I("Exit sgi2");
        }
        else if (vector == FGIC_SGI_1_VECT)
        {
            FGIC_SGI_TEST_DEBUG_I("GET sgi 1 irq");

            /* Enable the nested interrupts to allow preemption */ 
            INTERRUPT_NESTED_ENABLE();

            InterruptCoreInterSend(FGIC_SGI_2_VECT, 1 << MASTER_CORE_ID);
            FGIC_SGI_TEST_DEBUG_I("Exit sgi1");
            while (sgi_preempt_state != 2)
                ;
            sgi_preempt_state = 1;
            /* Disable the nested interrupt before exiting IRQ mode */
            INTERRUPT_NESTED_DISABLE();
            
            FGIC_SGI_TEST_DEBUG_I("Exit sgi1 is out");
        }
        else if (vector == FGIC_SGI_0_VECT)
        {

            FGIC_SGI_TEST_DEBUG_I("GET sgi 0 irq");

            /* Enable the nested interrupts to allow preemption */     
            INTERRUPT_NESTED_ENABLE();

            InterruptCoreInterSend(FGIC_SGI_1_VECT, 1 << MASTER_CORE_ID);
            while (sgi_preempt_state != 1)
                ;

            /* Disable the nested interrupt before exiting IRQ mode */
            INTERRUPT_NESTED_DISABLE();

            FGIC_SGI_TEST_DEBUG_I("Exit sgi0");
        }
    }
    else if (test_mode == FGIC_SGI_SELF_TEST)
    {
        sgi_self_test_flg = 1;
    }
    else
    {
        FGIC_SGI_TEST_DEBUG_E("Error test_mode %x", test_mode);
    }

    
}

int FGicSgiInit(void)
{
    InterruptSetPriorityGroupBits(IRQ_GROUP_PRIORITY_5); /* use  gggg.ssss group field */
    InterruptSetPriorityMask(IRQ_PRIORITY_MASK_15); /* Allow all interrupts to be answered  */

    InterruptMask(FGIC_SGI_0_VECT);
    InterruptMask(FGIC_SGI_1_VECT);
    InterruptMask(FGIC_SGI_2_VECT);

    InterruptSetPriority(FGIC_SGI_0_VECT, FGIC_SGI_0_PRIORITY);
    InterruptSetPriority(FGIC_SGI_1_VECT, FGIC_SGI_1_PRIORITY);
    InterruptSetPriority(FGIC_SGI_2_VECT, FGIC_SGI_2_PRIORITY);

    InterruptInstall(FGIC_SGI_0_VECT, FSgiTestIrqHandler, NULL, "sgi_0");
    InterruptInstall(FGIC_SGI_1_VECT, FSgiTestIrqHandler, NULL, "sgi_1");
    InterruptInstall(FGIC_SGI_2_VECT, FSgiTestIrqHandler, NULL, "sgi_2");

    InterruptUmask(FGIC_SGI_0_VECT);
    InterruptUmask(FGIC_SGI_1_VECT);
    InterruptUmask(FGIC_SGI_2_VECT);

    return 0;
}

static int FGicSgiPreemptStartUp(void)
{
    u32 cnt = 0;
    test_mode = FGIC_SGI_PREEMPT_TEST;
    sgi_preempt_state = 0;
    InterruptCoreInterSend(FGIC_SGI_0_VECT, 1 << MASTER_CORE_ID);

    while (sgi_preempt_state != 1)
    {
        if ((cnt++) >= 0xfffffff)
        {
            FGIC_SGI_TEST_DEBUG_E("FGicSgiPreemptStartUp timeout");
            return -1;
        }
    }

    FGIC_SGI_TEST_DEBUG_I("Sgi preempt test is ok");
    return 0;
}


static int FGicSgiSelfStartUp(void)
{
    u32 cnt = 0;
    test_mode = FGIC_SGI_SELF_TEST;
    sgi_self_test_flg = 0;
    InterruptCoreInterSend(FGIC_SGI_0_VECT, 1 << MASTER_CORE_ID);

    while (sgi_self_test_flg == 0)
    {
        if ((cnt++) >= 0xffffff)
        {
            FGIC_SGI_TEST_DEBUG_E("FGicSgiSelfStartUp timeout");
            return -1;
        }
    }

    FGIC_SGI_TEST_DEBUG_I("Sgi self test is ok");
    return 0;
}

static int FGicSgiOtherStartUp(void)
{
    u32 cnt = 0;
    test_mode = FGIC_SGI_OTHER_TEST;
    *share_flg_pointor = 0;
    FCacheDCacheFlushLine((intptr)share_flg_pointor);
    InterruptCoreInterSend(FGIC_SGI_0_VECT, 1 << SLAVE_CORE_ID);

    while (*share_flg_pointor != SHARE_BUFFER_FLG_FROM_SLAVE)
    {
        if ((cnt++) >= 0xffffff)
        {
            FGIC_SGI_TEST_DEBUG_E("FGicSgiOtherStartUp timeout %x", *share_flg_pointor);
            return -1;
        }

        FCacheDCacheInvalidateLine((intptr)share_flg_pointor);
    }
    FGIC_SGI_TEST_DEBUG_I("Sgi other test is ok ");
    return 0;
}


int FGicSgiStartUp(unsigned int priority)
{
    FGIC_SGI_TEST_DEBUG_I("sgi is start");
    FGicSgiInit();

    if (FGicSgiSelfStartUp() != 0)
    {
        return -1;
    }

    if (FGicSgiPreemptStartUp() != 0)
    {
        return -1;
    }


    if (FGicSgiOtherStartUp() != 0)
    {
        return -1;
    }

    return 0;
}

int FGicSgiEarlyInit(void)
{
    share_flg_pointor = (u32 *)SHARE_BUFFER_BASE;
    share_recv_buffer = (u8 *)SHARE_BUFFER_BASE + SHARE_BUFFER_DATA_OFFSET;
}


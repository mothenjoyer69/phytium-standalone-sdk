/*
 * Copyright (C) 2023, Phytium Technology Co., Ltd.   All Rights Reserved.
 *
 * Licensed under the BSD 3-Clause License (the "License"); you may not use
 * this file except in compliance with the License. You may obtain a copy of
 * the License at
 *
 *     https://opensource.org/licenses/BSD-3-Clause
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 *
 * FilePath: nested_interrupt_timer_example.c
 * Date: 2023-05-56 08:37:22
 * LastEditTime: 2023-05-27 11:00:53
 * Description:  This file is for nested interrupt generic timer test example functions.
 * Modify History:
 *  Ver      Who        Date         Changes
 * -----    ------     --------     --------------------------------------
 * 1.0   wangxiaodong   2023/9/21    first commit 
 */

#include <stdio.h>
#include "fparameters.h"
#include "finterrupt.h"
#include "fexception.h"
#include "fprintk.h"
#include "ftypes.h"
#include "fgeneric_timer.h"
#include "fsleep.h"

/* timer beats per second */
#define PBEATS_PER_SEC	10

/* timer beats per second */
#define VBEATS_PER_SEC	50

#define TEST_TIMES 10

static u32 p_ticks_per_beat;
static u32 p_count = 0;

static u32 v_ticks_per_beat;
static u32 v_count = 0;

static boolean physical_intr_calling = FALSE;
static boolean nest_occur = FALSE;

static unsigned long FEmulDivision(u64 val, u64 div)
{
	unsigned long cnt = 0;

	while (val > div) 
	{
		val -= div;
		cnt++;
	}
	return cnt;
}

_UNUSED static u64 FTicksToNs(u64 ticks)
{
	return FEmulDivision(ticks * 1000,
			     GenericTimerFrequecy() / 1000 / 1000);
}


static void FGenericPhysicalTimerFunc(void)
{
	physical_intr_calling = TRUE;
	GenericTimerStart(GENERIC_TIMER_ID1);
	p_count++;

	GenericTimerSetTimerValue(GENERIC_TIMER_ID0, p_ticks_per_beat);

	if(p_count == TEST_TIMES)
	{
		GenericTimerStop(GENERIC_TIMER_ID0);
		InterruptMask(GENERIC_TIMER_NS_IRQ_NUM);
		GenericTimerInterruptDisable(GENERIC_TIMER_ID0);
		return;
	}
	physical_intr_calling = FALSE;
}


static void FGenericPhysicalTimerHandler(s32 vector, void *param)
{
	static fsize_t value[3] = {0};

	if (vector != GENERIC_TIMER_NS_IRQ_NUM)
		return;

	FInterruptNestedEnable(value);

	/* A function operation must be used between interrupt nesting enable and disable */
	FGenericPhysicalTimerFunc();

	FInterruptNestedDisable(value);
}

static void FGenericVirtualTimerHandlerFunc(void)
{
	if(physical_intr_calling == TRUE)
	{
		nest_occur = TRUE;
	}
	
	v_count++;

	GenericTimerSetTimerValue(GENERIC_TIMER_ID1, v_ticks_per_beat);
	
	if(v_count == TEST_TIMES)
	{
		GenericTimerStop(GENERIC_TIMER_ID1);
		InterruptMask(GENERIC_VTIMER_IRQ_NUM);
		GenericTimerInterruptDisable(GENERIC_TIMER_ID1);
		return;
	}

	GenericTimerStop(GENERIC_TIMER_ID1);	
}


static void FGenericVirtualTimerHandler(s32 vector, void *param)
{
	static fsize_t value[3] = {0};

	if (vector != GENERIC_VTIMER_IRQ_NUM)
		return;

	FInterruptNestedEnable(value);

	/* A function operation must be used between interrupt nesting enable and disable */
	FGenericVirtualTimerHandlerFunc();

	FInterruptNestedDisable(value);
}

void FNestedIntrTimerExample(void)
{
	p_count = 0;
	v_count = 0;

	physical_intr_calling = FALSE;
	nest_occur = FALSE;

	/* stop timer */
	GenericTimerStop(GENERIC_TIMER_ID0);
	GenericTimerStop(GENERIC_TIMER_ID1);

	GenericTimerInterruptDisable(GENERIC_TIMER_ID0);
	GenericTimerInterruptDisable(GENERIC_TIMER_ID1);

    /* setup and enable interrupt */
    InterruptSetPriority(GENERIC_TIMER_NS_IRQ_NUM, 0x6);
	InterruptSetPriority(GENERIC_VTIMER_IRQ_NUM, 0x3);

    InterruptInstall(GENERIC_TIMER_NS_IRQ_NUM, FGenericPhysicalTimerHandler, NULL, NULL);
	InterruptInstall(GENERIC_VTIMER_IRQ_NUM, FGenericVirtualTimerHandler, NULL, NULL);
	
    InterruptUmask(GENERIC_TIMER_NS_IRQ_NUM);
	InterruptUmask(GENERIC_VTIMER_IRQ_NUM);

	p_ticks_per_beat = GenericTimerFrequecy() / PBEATS_PER_SEC;

	v_ticks_per_beat = 200;/* GENERIC_TIMER_ID1 immediate trigger interrupt */

	GenericTimerSetTimerValue(GENERIC_TIMER_ID0, p_ticks_per_beat);
	GenericTimerInterruptEnable(GENERIC_TIMER_ID0);
	GenericTimerStart(GENERIC_TIMER_ID0);

	GenericTimerSetTimerValue(GENERIC_TIMER_ID1, v_ticks_per_beat);
	GenericTimerInterruptEnable(GENERIC_TIMER_ID1);

	/* Execution time */
	u32 time_delay = TEST_TIMES / PBEATS_PER_SEC + 1;

	fsleep_seconds(time_delay);

	if(nest_occur == TRUE)
	{
		printf("\n%s@%d:nested_interrupt_timer_example [success].\r\n",__func__,__LINE__);
	}
	else
	{
		printf("\n%s@%d:nested_interrupt_timer_example [failure].\r\n",__func__,__LINE__);
	}
}

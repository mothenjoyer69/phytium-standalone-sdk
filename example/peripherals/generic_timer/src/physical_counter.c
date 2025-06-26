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
 * FilePath: physical_counter.c
 * Date: 2023-05-56 08:37:22
 * LastEditTime: 2023-05-27 11:00:53
 * Description:  This file is for the physical timer counter test example functions.
 * Modify History:
 *  Ver      Who        Date         Changes
 * -----    ------     --------     --------------------------------------
 * 1.0   wangxiaodong   2023/5/27    first commit 
 */

#include <stdio.h>
#include "fparameters.h"
#include "finterrupt.h"
#include "fprintk.h"
#include "ftypes.h"
#include "fgeneric_timer.h"
#include "fsleep.h"
#include "sdkconfig.h"

/* timer beats per second */
#define BEATS_PER_SEC	1

/*timer interrupt compare type */
#define SET_TIMER_VALUE 1

#if defined(CONFIG_TARGET_PS2316)
#define GENERIC_TIMER_DELTA		400U
#else
#define GENERIC_TIMER_DELTA		50U
#endif

static u64 ticks_per_beat;
static volatile u64 expected_ticks;
static u32 count = 0;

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

static void FGenericPhysicalTimerHandler(s32 vector, void *param)
{
	
	static u64 delta_old;
	u64 delta;
	
	if (vector != GENERIC_TIMER_NS_IRQ_NUM)
		return;

	count++;
	
	delta = GenericTimerRead(GENERIC_TIMER_ID0);

	expected_ticks = delta + ticks_per_beat;

#if SET_TIMER_VALUE
	GenericTimerSetTimerValue(GENERIC_TIMER_ID0, ticks_per_beat);
#else	
	GenericTimerSetTimerCompareValue(GENERIC_TIMER_ID0, expected_ticks);
#endif

	if(count == 1)
		goto next;

	if((delta - delta_old - GenericTimerFrequecy()) > GENERIC_TIMER_DELTA)
	{
		GenericTimerStop(GENERIC_TIMER_ID0);
		InterruptMask(GENERIC_TIMER_NS_IRQ_NUM);
		printf("\nphysical_counter example [failure].\r\n");
		goto next;
	}

	if(count == 20)
	{
		GenericTimerStop(GENERIC_TIMER_ID0);
		InterruptMask(GENERIC_TIMER_NS_IRQ_NUM);
		printf("\nphysical_counter example [success].\r\n");
	}
	f_printk("Physical Timer count: %ld, interval ticks: %lld\r\n",
			 count,
			 delta - delta_old);
	
next:
	
	delta_old = delta;
}

void FGenericPhysicalTimerStart(void)
{
	count = 0;
	/* stop timer */
	GenericTimerStop(GENERIC_TIMER_ID0);
    
    /* setup and enable interrupt */
    InterruptSetPriority(GENERIC_TIMER_NS_IRQ_NUM, 2);
    InterruptInstall(GENERIC_TIMER_NS_IRQ_NUM, FGenericPhysicalTimerHandler, NULL, NULL);
    InterruptUmask(GENERIC_TIMER_NS_IRQ_NUM);

	f_printk("Initializing physical timer, freq = %ld...\r\n", GenericTimerFrequecy());

	ticks_per_beat = GenericTimerFrequecy() / BEATS_PER_SEC;

	expected_ticks = GenericTimerRead(GENERIC_TIMER_ID0) + ticks_per_beat;

	GenericTimerSetTimerValue(GENERIC_TIMER_ID0, ticks_per_beat);
	GenericTimerInterruptEnable(GENERIC_TIMER_ID0);
	GenericTimerStart(GENERIC_TIMER_ID0);
	fsleep_millisec(500);
}

void FGenericPhysicalTimerStop(void)
{
	GenericTimerStop(GENERIC_TIMER_ID0);
}
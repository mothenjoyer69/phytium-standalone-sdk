/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-11-18 13:23:21
 * @LastEditTime: 2021-11-22 15:56:11
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#include <stdio.h>
#include <fsleep.h>
#include <time.h>

#include "llcbench.h"

#include "generic_timer.h"

#include "frtc.h"
#include "frtc_hw.h"

#include "fwdt.h"
#include "fwdt_hw.h"

static FRtcCtrl rtc_ctrl;
static FWdtCtrl wdt_ctrl;

int timer_init(void)
{
    rtc_ctrl.config = *FRtcLookupConfig();

	/* the time want set to rtc */
    FRtcDateTime date_time_set = {2021, 11, 18, 14, 46, 0};

    /* set rtc time */
    FRtcSetDateTime(&rtc_ctrl, &date_time_set);   

    wdt_ctrl.config = *FWdtLookupConfig(0);

	GenericTimerStart();  
}

unsigned int alarm(unsigned int seconds)
{
    FWdtSetTimeout(&wdt_ctrl, seconds);
    FWdtStart(&wdt_ctrl);    
}

void wdt_handler(int32_t vector, void *param)
{
    FT_ASSERTVOID(param != NULL);
    FWdtRefresh(&wdt_ctrl);
}

sighandler_t m_signal(int signum, sighandler_t handler)
{
	FWdtSetupInterrupt(&wdt_ctrl, handler);
	return handler;
}

static unsigned long long cycles_per_second()
{
	double seconds;
	unsigned long long starttick, endtick;
	unsigned long long starttime, endtime;
	time_t sec = 0, msec = 0;

	FRtcReadTimeStamp(&rtc_ctrl, &sec, &msec);
    starttime = sec * 1000 + msec; /* ms */
	while (1)
	{
		FRtcReadTimeStamp(&rtc_ctrl, &sec, &msec);
		endtime = sec * 1000 + msec; /* ms */
		if (endtime != starttime)
		{
			break;
		}
	}

	while (1)
	{
		FRtcReadTimeStamp(&rtc_ctrl, &sec, &msec);
		endtime = sec * 1000 + msec; /* ms */
		if ((endtime - starttime) > 1)
		{
            starttick = GenericTimerRead();
			break;
		}
	}

	starttime = endtime;
	while (1)
	{
		FRtcReadTimeStamp(&rtc_ctrl, &sec, &msec);
		endtime = sec * 1000 + msec; /* ms */
		if ((endtime - starttime) > 1000)
		{
			endtick = GenericTimerRead();
			break;
		}
	}

	return (endtick - starttick);    
}

static unsigned long long cps = 0;
static double t1, t2;

void timer_start(void)
{
    time_t sec = 0, msec = 0;
    FRtcReadTimeStamp(&rtc_ctrl, &sec, &msec);
    t1 = (double)sec * 1000000000.0 + (double)msec * 1000000.0;    
}

void timer_stop(void)
{
    time_t sec = 0, msec = 0;
    FRtcReadTimeStamp(&rtc_ctrl, &sec, &msec);
    t2 = (double)sec * 1000000000.0 + (double)msec * 1000000.0;    
}

double timer_elapsed(void)
{
	if (t2 - t1 <= 0.0)
	{
		printf("Warning! The timer is not precise enough. Consider increasing\nthe iteration count or changing the timer in timer.c\n");
		return (0.0);
	}
	return ((t2 - t1) / 1000.0);    
}
/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-07-09 08:08:39
 * @LastEditTime: 2021-07-09 13:55:27
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#include <stdio.h>
#include <fsleep.h>
#include <time.h>
#include "frtc.h"
#include "frtc_hw.h"

FRtcCtrl rtc_ctrl;

int main(void)
{
    u32 count = 0;
    char* s = NULL;
    time_t t;
    printf("ft rtc test.\n");
    FRtcCtrl *pctrl = &rtc_ctrl;
    pctrl->config = *FRtcLookupConfig();

    /* the time want set to rtc */
    FRtcDate date_set = {2021, 11, 5};
    FRtcTime time_set = {15, 46, 0};

    /* set rtc time */
    FRtcSetTime(pctrl, &date_set, &time_set);

    while(1)
    {
        t = FRtcReadTime(pctrl);
        s = ctime(&t);
        printf("count=%d, time=%s\n", count, s);
        fsleep_millisec(1000);
        count++;
    }
    return 0;
}

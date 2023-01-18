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
 * FilePath: cmd_rtc.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:46:37
 * Description:  This file is for rtc commands to users
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0  wangxiaodong   2021/12/10  init
 * 1.1  zhugengyu   2022/02/17  add license
 */

#include <string.h>
#include <stdio.h>
#include "strto.h"
#include "ftypes.h"
#include "fdebug.h"
#include "fsleep.h"

#include "../src/shell.h"

#include "frtc.h"
#include "frtc_hw.h"

static FRtcCtrl rtc_ctrl;

static void RtcTickUsage(void)
{
    printf("Usage:\r\n");
    printf("    rtctick set <year> <month> <day> <hour> <minute> <second>\r\n");
    printf("        -- Start rtc tick from input <year> <month> <day> <hour> <minute> <second>\r\n");
    printf("    rtctick get \r\n");
    printf("        -- Get rtc tick \r\n");
}

static int RtcTickSet(int argc, char *argv[])
{
    FRtcDateTime date_time = {2021, 11, 22, 15, 10, 5};
    int exit_time = 10;
    FRtcCtrl *pctrl = &rtc_ctrl;
    FError err = FRTC_SUCCESS;
    time_t sec, msec;

    if (argc == 8)
    {
        date_time.year = (int)simple_strtoul(argv[2], NULL, 10);
        date_time.month = (int)simple_strtoul(argv[3], NULL, 10);
        date_time.mday = (int)simple_strtoul(argv[4], NULL, 10);
        date_time.hour = (int)simple_strtoul(argv[5], NULL, 10);
        date_time.minute = (int)simple_strtoul(argv[6], NULL, 10);
        date_time.second = (int)simple_strtoul(argv[7], NULL, 10);
        printf("year: %d, month: %d, day: %d, hour: %d, minute: %d, second: %d\r\n",
               date_time.year,
               date_time.month,
               date_time.mday,
               date_time.hour,
               date_time.minute,
               date_time.second);
    }
    else if (argc < 8)
    {
        RtcTickUsage();
        return -1;
    }

    pctrl->config = *FRtcLookupConfig();

    err = FRtcSetDateTime(pctrl, &date_time);
    if (FRTC_SUCCESS != err)
    {
        printf("Set date time failed 0x%x\r\n", err);
        return -2;
    }

    while (exit_time-- > 0)
    {
        sec = 0;
        msec = 0;
        err = FRtcGetDateTime(pctrl, &date_time);
        if (FRTC_SUCCESS != err)
        {
            printf("Get date time failed 0x%x\r\n", err);
            break;
        }
        FRtcReadTimeStamp(pctrl, &sec, &msec);

        printf("time_stamp: %s\r\n", ctime(&sec)); /* 从时间戳获取当前时间 */
        printf("date_time: %d-%d-%d %d:%d:%d\r\n",
               date_time.year,
               date_time.month,
               date_time.mday,
               date_time.hour,
               date_time.minute,
               date_time.second); /* 从FRtcGetDateTime获取当前时间 */
        fsleep_millisec(1000);
    }

    return 0;
}


static int RtcTickGet(void)
{
    FRtcDateTime date_time;
    int exit_time = 10;
    FRtcCtrl *pctrl = &rtc_ctrl;
    FError err = FRTC_SUCCESS;
    time_t sec, msec;

    pctrl->config = *FRtcLookupConfig();

    while (exit_time-- > 0)
    {
        sec = 0;
        msec = 0;
        err = FRtcGetDateTime(pctrl, &date_time);
        if (FRTC_SUCCESS != err)
        {
            printf("Get date time failed 0x%x\r\n", err);
            break;
        }
        FRtcReadTimeStamp(pctrl, &sec, &msec);

        printf("time_stamp: %s\r\n", ctime(&sec)); /* 从时间戳获取当前时间 */
        printf("date_time: %d-%d-%d %d:%d:%d\r\n",
               date_time.year,
               date_time.month,
               date_time.mday,
               date_time.hour,
               date_time.minute,
               date_time.second); /* 从FRtcGetDateTime获取当前时间 */
        fsleep_millisec(1000);
    }

    return 0;
}



static int RtcTickCmdEntry(int argc, char *argv[])
{
    if (!strcmp(argv[1], "set"))
    {
        RtcTickSet(argc, argv);
    }
    else if (!strcmp(argv[1], "get"))
    {
        RtcTickGet();
    }
    else
    {
        RtcTickUsage();
    }
}

SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), rtctick, RtcTickCmdEntry, frtc driver test);
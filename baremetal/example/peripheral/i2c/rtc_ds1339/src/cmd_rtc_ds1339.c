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
 * FilePath: cmd_rtc_ds1339.c
 * Date: 2022-06-23 17:13:09
 * LastEditTime: 2022-06-23 17:13:09
 * Description:  This file is for ds1339_rtc commands to users
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0  liushengming    2022/06/23     init
 */

#include <string.h>
#include <stdio.h>
#include "strto.h"
#include "ftypes.h"
#include "fdebug.h"
#include "fsleep.h"
#include "../src/shell.h"
#include "ds1339_rtc.h"

FRtcDateTimer rtc_timer;

static void RtcTickUsage(void)
{
    printf("Usage:\r\n");
    printf("    rtctick init\r\n");
    printf("        -- init rtc device.\r\n");
    printf("    rtctick set <year> <month> <day> <week> <hour> <minute> <second>\r\n");
    printf("        -- start rtc tick from input <year> <month> <day> <week> <hour> <minute> <second> .\r\n");
    printf("    rtctick get \r\n");
    printf("        -- get rtc tick. \r\n");
}

static int RtcDs1339TickCmdEntry(int argc, char *argv[])
{
    FRtcDateTimer date_time = {2022, 06, 23, 4, 18, 49, 30};
    int exit_time = 5;
    FError err = FDSRTC_SUCCESS;

    if (!strcmp(argv[1], "init"))
    {
        if (argc == 2)
        {
            return FDs1339RtcInit();
        }
    }
    else if (!strcmp(argv[1], "set"))
    {
        printf("argc:%d.\r\n", argc);
        if (argc == 9)
        {
            date_time.year = (int)simple_strtoul(argv[2], NULL, 10);
            date_time.month = (int)simple_strtoul(argv[3], NULL, 10);
            date_time.day_of_month = (int)simple_strtoul(argv[4], NULL, 10);
            date_time.day_of_week = (int)simple_strtoul(argv[5], NULL, 10);
            date_time.hour = (int)simple_strtoul(argv[6], NULL, 10);
            date_time.minute = (int)simple_strtoul(argv[7], NULL, 10);
            date_time.second = (int)simple_strtoul(argv[8], NULL, 10);
            printf("year: %d, month: %d, day: %d,week: %d, hour: %d, minute: %d, second: %d\r\n",
                   date_time.year,
                   date_time.month,
                   date_time.day_of_month,
                   date_time.day_of_week,
                   date_time.hour,
                   date_time.minute,
                   date_time.second);
            return FDs1339RtcSet(&date_time);
        }
        else if (argc == 2)
        {
            printf("year: %d, month: %d, day: %d,week: %d, hour: %d, minute: %d, second: %d\r\n",
                   date_time.year,
                   date_time.month,
                   date_time.day_of_month,
                   date_time.day_of_week,
                   date_time.hour,
                   date_time.minute,
                   date_time.second);
            return FDs1339RtcSet(&date_time);
        }
        else
        {
            RtcTickUsage();
        }
    }
    else if (!strcmp(argv[1], "get"))
    {
        while (exit_time-- > 0)
        {
            err = FDs1339RtcGet(&date_time);
            if (FDSRTC_SUCCESS != err)
            {
                printf("Get date time failed 0x%x\r\n", err);
                break;
            }
            printf("date_time: %d-%d-%d week:%d time:%d:%d:%d\r\n",
                   date_time.year,
                   date_time.month,
                   date_time.day_of_month,
                   date_time.day_of_week,
                   date_time.hour,
                   date_time.minute,
                   date_time.second); /* 从FRtcGetDateTime获取当前时间 */
            fsleep_millisec(1000);
        }
    }
    else if (!strcmp(argv[1], "auto"))
    {
        printf("RTC_init......\r\n");
        err = FDs1339RtcInit();
        if (err != FDSRTC_SUCCESS)
        {
            return err;
        }
        printf("Set:year: %d, month: %d, day: %d,week: %d, hour: %d, minute: %d, second: %d\r\n",
               date_time.year,
               date_time.month,
               date_time.day_of_month,
               date_time.day_of_week,
               date_time.hour,
               date_time.minute,
               date_time.second);
        err = FDs1339RtcSet(&date_time);
        if (err != FDSRTC_SUCCESS)
        {
            return err;
        }
        printf("Set success!!!\r\n");
        while (exit_time-- > 0)
        {
            err = FDs1339RtcGet(&date_time);
            if (FDSRTC_SUCCESS != err)
            {
                printf("Get date time failed 0x%x\r\n", err);
                break;
            }
            printf("date_time: %d-%d-%d week:%d time:%d:%d:%d\r\n",
                   date_time.year,
                   date_time.month,
                   date_time.day_of_month,
                   date_time.day_of_week,
                   date_time.hour,
                   date_time.minute,
                   date_time.second); /* 从FRtcGetDateTime获取当前时间 */
            fsleep_millisec(1000);
        }
    }
    else
    {
        RtcTickUsage();
    }
}

SHELL_EXPORT_EXIT_MSG(rtcdstick) =
{
    {0, "Success"},
    {-1, "Input args is not enough"},
    {-2, "Invalid input args"},
    {-3, "Invalid output"},
    {FI2C_ERR_INVAL_PARM, "rtcdstick invalid input parameters"},
    {FI2C_ERR_NOT_READY, "rtcdstick driver not ready"},
    {FI2C_ERR_TIMEOUT, "rtcdstick wait timeout"},
    {FI2C_ERR_NOT_SUPPORT, "rtcdstick non support operation"},
    {FI2C_ERR_INVAL_STATE, "rtcdstick invalid state"},
};

SHELL_EXPORT_CMD_MSG(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), rtcdstick, RtcDs1339TickCmdEntry, frtc driver test);
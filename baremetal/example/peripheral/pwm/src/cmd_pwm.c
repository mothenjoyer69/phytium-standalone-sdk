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
 * FilePath: cmd_pwm.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-07-17 17:48:42
 * Description: This file is for pwm test command list.
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   wangxiaodong  2022/7/17   init commit
 */

#include <string.h>
#include <stdio.h>
#include "strto.h"
#include "ftypes.h"
#include "fdebug.h"
#include "pwm_example.h"
#include "../src/shell.h"
#include "fpwm.h"

static void FPwmCmdUsage(void)
{
    printf("Usage:\r\n");
    printf("    pwm probe [id]\r\n");
    printf("        -- Probe and init pwm 'id'\r\n");
    printf("        -- Default id=0\r\n");
    printf("    pwm config [div] [period] [pulse]\r\n");
    printf("        -- Set pwm 'div', 'period' and 'pulse'\r\n");
    printf("        -- Default div=500, period=10000, pulse=2000\r\n");
    printf("    pwm pulse [channel] [pulse]\r\n");
    printf("        -- Set pwm 'channel' 'pulse'\r\n");
    printf("        -- Default channel=0, pulse=2000\r\n");
    printf("    pwm start [channel]\r\n");
    printf("        -- Start pwm [channel]\r\n");
    printf("    pwm stop [channel]\r\n");
    printf("        -- Stop pwm [channel]\r\n");
    printf("    pwm debug\r\n");
    printf("        -- View pwm information\r\n");
    printf("    pwm intr-init [channel]\r\n");
    printf("        -- Init pwm 'channel' intr\r\n");
    printf("    pwm intr-deinit [channel]\r\n");
    printf("        -- Deinit pwm 'channel' intr\r\n");
    printf("    pwm deinit\r\n");
    printf("        -- Deinit pwm\r\n");
    printf("    pwm auto [id]\r\n");
    printf("        -- Automatic test pwm 'id'\r\n");
    printf("        -- Default id=0\r\n");
}

static int FPwmCmdEntry(int argc, char *argv[])
{
    int ret = 0;
    u32 pwm_id = 0;
    u16 div = 0;
    u16 period = 0;
    u16 duty = 0;
    u32 channel = 0;

    if (argc < 2)
    {
        FPwmCmdUsage();
        return -1;
    }

    if (!strcmp(argv[1], "probe"))
    {
        if (argc >= 3)
        {
            pwm_id = (u32)simple_strtoul(argv[2], NULL, 10);
        }
        else
        {
            pwm_id = 0;
        }
        ret = FPwmInitTest(pwm_id);
    }
    else if (!strcmp(argv[1], "config"))
    {
        if (argc >= 6)
        {
            channel = (u32)simple_strtoul(argv[2], NULL, 10);
            div = (u16)simple_strtoul(argv[3], NULL, 10);
            period = (u16)simple_strtoul(argv[4], NULL, 10);
            duty = (u16)simple_strtoul(argv[5], NULL, 10);
        }
        else
        {
            channel = 0;
            div = 500 - 1;
            period = 10000;
            duty = 2000;
        }
        ret = FPwmConfigTest(channel, div, period, duty);
    }
    else if (!strcmp(argv[1], "pulse"))
    {
        if (argc >= 4)
        {
            channel = (u32)simple_strtoul(argv[2], NULL, 10);
            duty = (u16)simple_strtoul(argv[3], NULL, 10);
        }
        else
        {
            channel = 0;
            duty = 2000;
        }
        FPwmPulseSetTest(channel, duty);
    }
    else if (!strcmp(argv[1], "start"))
    {
        if (argc >= 3)
        {
            channel = (u32)simple_strtoul(argv[2], NULL, 10);
        }
        else
        {
            channel = 0;
        }
        FPwmStartTest(channel);
    }
    else if (!strcmp(argv[1], "stop"))
    {
        if (argc >= 3)
        {
            channel = (u32)simple_strtoul(argv[2], NULL, 10);
        }
        else
        {
            channel = 0;
        }
        FPwmStopTest(channel);
    }
    else if (!strcmp(argv[1], "debug"))
    {
        FPwmDebug();
    }
    else if (!strcmp(argv[1], "intr-init"))
    {
        if (argc >= 3)
        {
            channel = (u32)simple_strtoul(argv[2], NULL, 10);
        }
        else
        {
            channel = 0;
        }
        FPwmInterruptInitTest(channel);
    }
    else if (!strcmp(argv[1], "intr-deinit"))
    {
        if (argc >= 3)
        {
            channel = (u32)simple_strtoul(argv[2], NULL, 10);
        }
        else
        {
            channel = 0;
        }
        FPwmInterruptDeinitTest(channel);
    }
    else if (!strcmp(argv[1], "deinit"))
    {
        FPwmDeinitTest();
    }
    else if (!strcmp(argv[1], "auto"))
    {
        if (argc >= 3)
        {
            pwm_id = (u32)simple_strtoul(argv[2], NULL, 10);
        }
        else
        {
            pwm_id = 0;
        }
        ret = FPwmAutoTest(pwm_id);
    }

    return ret;
}

SHELL_EXPORT_EXIT_MSG(pwm) =
{
    {-1, "cmd input arg invalid"},
    {FPWM_SUCCESS, "success"},
    {FPWM_ERR_INVAL_PARM, "invalid parameter"},
    {FPWM_ERR_NOT_READY, "pwm not ready"},
    {FPWM_ERR_TIMEOUT, "pwm operations wait timeout"},
    {FPWM_ERR_NOT_SUPPORT, "pwm not support operation"},
    {FPWM_ERR_CMD_FAILED, "pwm operations fail"}

};
SHELL_EXPORT_CMD_MSG(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), pwm, FPwmCmdEntry, test pwm);
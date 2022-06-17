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
 * LastEditTime: 2022-02-17 17:48:42
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#include <string.h>
#include <stdio.h>
#include "strto.h"
#include "ft_types.h"
#include "ft_debug.h"
#include "pwm_example.h"
#include "../src/shell.h"
#include "fpwm.h"

static void FPwmCmdUsage(void)
{
	printf("usage:\r\n");
	printf("    pwm probe [id]\r\n");
    printf("        -- probe and init pwm 'id'\r\n");
    printf("        -- default id=0\r\n");
    printf("    pwm config [div] [period] [pulse]\r\n");
    printf("        -- set pwm 'div', 'period' and 'pulse'\r\n");
    printf("        -- default div=500, period=10000, pulse=2000\r\n");
    printf("    pwm pulse [pulse]\r\n");
    printf("        -- set pwm 'pulse'\r\n");
    printf("        -- default pulse=2000\r\n");
    printf("    pwm start\r\n");
    printf("        -- start pwm \r\n");
    printf("    pwm stop\r\n");
    printf("        -- stop pwm\r\n");
    printf("    pwm debug\r\n");
    printf("        -- view pwm information\r\n");
    printf("    pwm intr-init\r\n");
    printf("        -- init pwm intr\r\n");
    printf("    pwm intr-deinit\r\n");
    printf("        -- deinit pwm intr\r\n");
    printf("    pwm deinit\r\n");
    printf("        -- deinit pwm\r\n");
}

static int FPwmCmdEntry(int argc, char *argv[])
{
    int ret = 0;
    u8 pwm_id = 0;
    u16 div = 0;
    u16 period = 0;
    u16 duty = 0;
    u8 n = 0;

    if (argc < 2)
	{
		FPwmCmdUsage();
        return -1;
	} 

    if (!strcmp(argv[1], "probe"))
    {
        if (argc >= 3)
        {
            pwm_id = (u8)simple_strtoul(argv[2], NULL, 10);            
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
            n = (u8)simple_strtoul(argv[2], NULL, 10);
            div = (u16)simple_strtoul(argv[3], NULL, 10);
            period = (u16)simple_strtoul(argv[4], NULL, 10);
            duty = (u16)simple_strtoul(argv[5], NULL, 10);
        }
        else
        {
            n = 0;
            div = 500 - 1;
            period = 10000;
            duty = 2000;
        }
        ret = FPwmConfigTest(n, div, period, duty);
    }
    else if (!strcmp(argv[1], "pulse"))
    {
        if (argc >= 4)
        {
            n = (u8)simple_strtoul(argv[2], NULL, 10);
            duty = (u16)simple_strtoul(argv[3], NULL, 10);   
        }
        else
        {
            n = 0;
            duty = 2000;
        }
        FPwmPulseSetTest(n, duty);
    }
    else if (!strcmp(argv[1], "start"))
    {
        if (argc >= 3)
        {
            n = (u8)simple_strtoul(argv[2], NULL, 10);
        }
        else
        {
            n = 0;
        }
        FPwmStartTest(n);
    }
    else if (!strcmp(argv[1], "stop"))
    {
        if (argc >= 3)
        {
            n = (u8)simple_strtoul(argv[2], NULL, 10);
        }
        else
        {
            n = 0;
        }
        FPwmStopTest(n);
    }
    else if (!strcmp(argv[1], "debug"))
    {
        FPwmDebug();
    }
    else if (!strcmp(argv[1], "intr-init"))
    {
        FPwmInterruptInitTest();
    }
    else if (!strcmp(argv[1], "intr-deinit"))
    {
        FPwmInterruptDeinitTest();
    }
    else if (!strcmp(argv[1], "deinit"))
    {
        FPwmDeinitTest();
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
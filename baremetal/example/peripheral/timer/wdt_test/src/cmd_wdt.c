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
 * FilePath: cmd_wdt.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:48:42
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include <stdio.h>
#include <fsleep.h>
#include <string.h>
#include "strto.h"
#include <generic_timer.h>
#include "ft_assert.h"
#include "ft_types.h"
#include "../src/shell.h"
#include "parameters.h"
#include "fwdt.h"
#include "fwdt_hw.h"
#include "wdt_example.h"

static void FWdtCmdUsage(void)
{
	printf("usage:\r\n");
	printf("    wdt probe [id]\r\n");
    printf("        -- probe and init wdt 'id'\r\n");
    printf("    wdt version\r\n");
    printf("        -- read wdt version and code\r\n");
    printf("    wdt timeout [value]\r\n");
    printf("        -- set wdt timeout 'value' seconds\r\n");
    printf("    wdt start\r\n");
    printf("        -- start wdt \r\n");
    printf("    wdt stop\r\n");
    printf("        -- stop wdt\r\n");
    printf("    wdt debug\r\n");
    printf("        -- view wdt information\r\n");
    printf("    wdt deinit\r\n");
    printf("        -- deinit wdt\r\n");
}

static int FWdtCmdEntry(int argc, char *argv[])
{
    int ret = 0;
    u32 wdt_id = 0;
    u32 timeout = 0;

    if (argc < 2)
	{
		FWdtCmdUsage();
        return -1;
	} 

    if (!strcmp(argv[1], "probe"))
    {
        if (argc < 3)
        {
            FWdtCmdUsage();
            return -1;            
        }
       
        wdt_id = (u32)simple_strtoul(argv[2], NULL, 10);
        ret = FWdtInit(wdt_id);
    }
    else if (!strcmp(argv[1], "version"))
    {
        ret = FWdtReadVersion();
    }
    else if (!strcmp(argv[1], "timeout"))
    {
        if (argc < 3)
        {
            FWdtCmdUsage();
            return -1;            
        }
       
        timeout = (u32)simple_strtoul(argv[2], NULL, 10);
        FWdtSetTimeoutTest(timeout);
    }
    else if (!strcmp(argv[1], "start"))
    {
        FWdtStartTest();
    }
    else if (!strcmp(argv[1], "stop"))
    {
        FWdtStopTest();
    }
    else if (!strcmp(argv[1], "debug"))
    {
        FWdtDebug();
    }
    else if (!strcmp(argv[1], "deinit"))
    {
        FWdtDeinitTest();
    }

    return ret;
}

SHELL_EXPORT_EXIT_MSG(wdt) =
{
    {-1, "cmd input arg invalid"},
    {FWDT_SUCCESS, "success"},
    {FWDT_ERR_INVAL_PARM, "invalid parameter"},
    {FWDT_NOT_READY, "wdt not ready"},
    {FWDT_NOT_SUPPORT, "wdt not support operation"},
    {FWDT_TIMEOUT, "wdt operations wait timeout"}
};
SHELL_EXPORT_CMD_MSG(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), wdt, FWdtCmdEntry, test wdt);
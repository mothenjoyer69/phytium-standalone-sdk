/*
 * Copyright : (C) 2022 Phytium Information Technology, Inc. 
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
 * FilePath: cmd_lwip.c
 * Date: 2022-04-11 16:05:49
 * LastEditTime: 2022-04-11 16:05:49
 * Description:  This file is for 
 * 
 * Modify History: 
 *  Ver Who      Date        Changes
 * ----- ------     --------    --------------------------------------
 */

#include <string.h>
#include <stdio.h>
#include "strto.h"
#include "ft_types.h"
#include "../src/shell.h"
#include "lwip_echo_example.h"

static void LwipCmdUsage(void)
{
	printf("usage:\r\n");
	printf("    lwip probe \r\n");
    printf("        -- probe lwip \r\n");
    printf("    lwip ping <times>\r\n");
    printf("        -- ping other host \r\n");
    printf("        -- <times> ping times \r\n");
    printf("    lwip deinit \r\n");
    printf("        -- deinit lwip \r\n");
}

static int LwipCmdEntry(int argc, char *argv[])
{
    int ret = 0;
    int ping_times;
    u32 id = 0;

    if (argc < 2)
    {
		LwipCmdUsage();
        return -1;
	}

    if (!strcmp(argv[1], "probe"))
    {
        if (argc >= 3)
        {
            id = (u32)simple_strtoul(argv[2], NULL, 10);
        }
        else
        {
            id = 0;
        }
        ret = LwipEchoInit(id);
    }
    else if (!strcmp(argv[1], "ping"))
    {
        if (argc >= 3)
        {
            ping_times = (int)simple_strtoul(argv[2], NULL, 10);
        }
        else
        {
            ping_times = 10;
        }

       LwipEchoPing(ping_times);
    }
    else if (!strcmp(argv[1], "deinit"))
    {
        
    }
    else if (!strcmp(argv[1], "debug"))
    {
       
    }

    return ret;
}

SHELL_EXPORT_EXIT_MSG(lwip) =
{
    {-1, "cmd input arg invalid"},
    {-2, "error adding network interface"},
    {0, "success"}
};
SHELL_EXPORT_CMD_MSG(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), lwip, LwipCmdEntry, test lwip);
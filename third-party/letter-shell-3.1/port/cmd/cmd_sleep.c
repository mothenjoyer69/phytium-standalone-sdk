/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-09-22 15:17:35
 * @LastEditTime: 2021-09-22 15:25:48
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "../src/shell.h"
#include "ft_io.h"
#include "ft_types.h"
#include "fsleep.h"

static void SleepCmdUsage()
{
	printf("usage:\r\n");
	printf("    sleep [-s | -m | -u] [num] \r\n");
    printf("         sleep for num of seconds (-s), mill-seconds(-m), micro-seconds (-u)\r\n");
}

static int SleepCmdEntry(int argc, char *argv[])
{
    u32 time = 0;

    if (argc < 3)
    {
		SleepCmdUsage();
        return -1;
	}

    if(!strcmp(argv[1], "-s"))
    {
        time = strtoul(argv[2], NULL, 0);
        fsleep_seconds(time);
    }
    else if(!strcmp(argv[1], "-m"))
    {
        time = strtoul(argv[2], NULL, 0);
        fsleep_millisec(time);
    }
    else if(!strcmp(argv[1], "-u"))
    {
        time = strtoul(argv[2], NULL, 0);
        fsleep_microsec(time);
    }
    else
    {
        return -2;
    }

    return 0;
}
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), sleep, SleepCmdEntry, blocking sleep for a period of time);
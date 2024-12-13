/*
 * Copyright : (C) 2024 Phytium Information Technology, Inc.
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
 * FilePath: load_echo_cmd.c
 * Created Date: 2024-04-29 14:49:04
 * Last Modified: 2024-11-29 14:07:29
 * Description:  This file is for load_echo command.
 * 
 * Modify History:
 *  Ver      Who        Date               Changes
 * -----  ----------  --------  ---------------------------------
 */
#include <stdio.h>
#include <string.h>
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif
#include "openamp_configs.h"
#include "master_example.h"

#ifdef CONFIG_USE_LETTER_SHELL
#include "shell.h"
#include "strto.h"

/* usage info function for can example */
static void FRpmsgEchoUsage(void)
{
    printf("Usage:\r\n");
    printf("openamp start0 \r\n");
    printf("-- [1] This application loads the remoteproc service for core %d and starts the echo application.\r\n",SLAVE_CORE_00);
#ifndef CONFIG_TARGET_E2000D
    printf("openamp start1 \r\n");
    printf("-- [2] This application loads the remoteproc service for core %d and starts the echo application.\r\n",SLAVE_CORE_01);
#endif
    printf("openamp exit0 \r\n");
    printf("-- [3] This application exits the remoteproc service for core %d.\r\n",SLAVE_CORE_00);
#ifndef CONFIG_TARGET_E2000D
    printf("openamp exit1 \r\n");
    printf("-- [4] This application exits the remoteproc service for core %d.\r\n",SLAVE_CORE_01);
#endif
}

/* entry function for can example */
static int FRpmsgEchoExampleEntry(int argc, char *argv[])
{
    /* check input args of example, exit if invaild */
    if (argc < 2)
    {
        FRpmsgEchoUsage();
        return -1;
    }

    /* parser example input args and run example */
    if (!strcmp(argv[1], "start0"))
    {
        if(!master_00_init())
        {
            master_00_ept_create();
        }
    }
#ifndef CONFIG_TARGET_E2000D
    else if(!strcmp(argv[1], "start1"))
    {
        if(!master_01_init())
        {
            master_01_ept_create();
        }
    }
#endif
    else if (!strcmp(argv[1], "exit0"))
    {
        master_00_destroy_remoteproc(RPMSG_SERVICE_00_NAME) ;
    }
#ifndef CONFIG_TARGET_E2000D
    else if (!strcmp(argv[1], "exit1"))
    {
        master_01_destroy_remoteproc(RPMSG_SERVICE_01_NAME) ;
    }
#endif
    else
    {
        printf("Invalid input arg\n");
        FRpmsgEchoUsage();
        return -1;
    }
    return 0;
}

/* register command for can example */
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), openamp, FRpmsgEchoExampleEntry, rpmsg echo);
#endif
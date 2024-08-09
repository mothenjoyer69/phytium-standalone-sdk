/*
 * Copyright : (C) 2023 Phytium Information Technology, Inc.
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
 * FilePath: cmd_lwip_sntp.c
 * Created Date: 2024-07-30 15:16:18
 * Last Modified: 2024-07-30 17:36:18
 * Description:  This file is for lwip sntp example cmd catalogue.
 * 
 * Modify History:
 *  Ver      Who         Date               Changes
 * -----  ----------   --------    ---------------------------------
 *  1.0   huangjin     2024/07/30          first release
 */

#include <stdio.h>
#include <string.h>

#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#ifdef CONFIG_USE_LETTER_SHELL
#include "shell.h"
#include "strto.h"

#include "lwip_sntp_example.h"

#define EXAMPLE_IDLE 0
#define SNTP_EXAMPLE_RUNNING 1

static u32 init_flag_mask = EXAMPLE_IDLE;

static void  LwipSntpExampleCheckState(void)
{
    switch(init_flag_mask)
    {
        case SNTP_EXAMPLE_RUNNING:
            printf("Lwip sntp example is running, we need to deinitialize it first! \r\n");
            LwipSntpDeinit();
            init_flag_mask = EXAMPLE_IDLE;
            break;
        default:
            break;
    }
}

/* usage info function for lwip sntp example */
static void LwipSntpExampleUsage(void)
{
    printf("Usage:\r\n");
    printf("lwip sntp\r\n");
    printf("-- run lwip sntp example to initialize mac controller and run sntp test\r\n");
}

/* entry function for lwip sntp example */
static int LwipSntpExampleEntry(int argc, char *argv[])
{
    int ret = 0;

    /* check input args of example, exit if invaild */
    if (argc < 2)
    {
        LwipSntpExampleUsage();
        return -1;
    }

    /* parser example input args and run example */
    if (!strcmp(argv[1], "sntp"))
    {
        LwipSntpExampleCheckState();
        ret = LwipSntpCreate();
        init_flag_mask = SNTP_EXAMPLE_RUNNING;       
    }

    return ret;
}

/* register command for lwip sntp example */
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), lwip, LwipSntpExampleEntry, lwip sntp example);
#endif
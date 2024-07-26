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
 * FilePath: cmd_mac_frame.c
 * Created Date: 2024-07-17 11:25:44
 * Last Modified: 2024-07-17 15:41:48
 * Description:  This file is for mac frame loopback example cmd catalogue.
 * 
 * Modify History:
 *  Ver      Who         Date               Changes
 * -----  ----------   --------  ---------------------------------
 *  1.0   huangjin     2024/7/17          first release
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

#include "mac_frame_loopback_example.h"

/* usage info function for mac frame loopback example */
static void LwipStartupExampleUsage(void)
{
    printf("Usage:\r\n");
    printf("mac_frame loopback\r\n");
    printf("-- run mac frame loopback example\r\n");
}

/* entry function for mac frame loopback example */
static int LoopbackExampleEntry(int argc, char *argv[])
{
    int ret = 0;

    /* check input args of example, exit if invaild */
    if (argc < 2)
    {
        LwipStartupExampleUsage();
        return -1;
    }

    /* parser example input args and run example */
    else if (!strcmp(argv[1], "loopback"))
    {
        ret = FXmacDmaIntrLoopbackExample();
    }    

    return ret;
}

/* register command for mac frame loopback example */
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), mac_frame, LoopbackExampleEntry, mac frame loopback example);
#endif
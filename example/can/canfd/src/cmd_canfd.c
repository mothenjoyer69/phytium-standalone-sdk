/*
 * Copyright : (C) 2023 Phytium Information Technology, Inc.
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
 * FilePath: cmd_canfd.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:46:03
 * Description:  This file is for canfd cmd catalogue
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhangyan   2023/2/24   first release
 */

/***************************** Include Files *********************************/
#include <stdio.h>
#include <string.h>
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#ifdef CONFIG_USE_LETTER_SHELL
#include "shell.h"
#include "strto.h"

#include "canfd_polled_loopback_mode_example.h"
#include "canfd_id_filter_example.h"

/* usage info function for canfd example */
static void FCanfdExampleUsage(void)
{
    printf("Usage:\r\n");
    printf("canfd polled \r\n");
    printf("-- run canfd polled loopback mode example at controller\r\n");
    printf("canfd filter_fd \r\n");
    printf("-- run canfd id filter example at controller\r\n");
}

/* entry function for canfd example */
static int FCanfdExampleEntry(int argc, char *argv[])
{
    int ret = 0;
    u32 id = 0U;

    /* check input args of example, exit if invaild */
    if (argc < 2)
    {
        FCanfdExampleUsage();
        return -1;
    }

    if (!strcmp(argv[1], "polled"))
    {
        ret = FCanfdPolledLoopbackExample();
    }

    if (!strcmp(argv[1], "filter"))
    {
        ret = FCanfdIdFilterExample();
    }

    return ret;
}

/* register command for xxx example */
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), canfd, FCanfdExampleEntry, canfd example);
#endif
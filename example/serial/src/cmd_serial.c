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
 * FilePath: cmd_serial.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:46:03
 * Description:  This file is for serial example cmd catalogue.
 *
 * Modify History:
 *  Ver     Who          Date             Changes
 * -----   ------      --------    --------------------------------------
 *  1.0   liuzhihong   2023/4/12        first release
 */

/***************************** Include Files *********************************/
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#ifdef CONFIG_USE_LETTER_SHELL
#include "shell.h"
#include "strto.h"
#include "serial_poll_example.h"
#include "serial_intr_example.h"

/* usage info function for serial example */
static void FSerialExampleUsage(void)
{
    printf("Usage:\r\n");
    printf("uart poll\r\n");
    printf("-- use poll mode to communicate.\r\n");
    printf("uart intr\r\n");
    printf("-- use intr mode to communicate.\r\n");
}


/* entry function for serial example */
static int FSerialExampleEntry(int argc, char *argv[])
{
    int ret = 0;
    /* check input args of example, exit if invaild */
    if (argc < 2)
    {
        FSerialExampleUsage();
        return -1;
    }

    /* parser example input args and run example */
    if (!strcmp(argv[1], "poll"))
    {
        ret = FSerialPollExample();
    }
    else if (!strcmp(argv[1], "intr"))
    {
        ret = FSerialIntrExample();    
    }

    return ret;
}

/* register command for serial example */
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), uart, FSerialExampleEntry, serial example);
#endif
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
 * FilePath: cmd_can_spi.c
 * Date: 2025-02-24 14:53:42
 * LastEditTime: 2022-03-31 17:46:03
 * Description:  This file is for can_spi cmd catalogue.
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   liyilun   2025/3/31   first release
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

#include "can_spi_polled_loopback_mode_example.h"
#include "can_spi_intr_loopback_mode_example.h"


/* usage info function for can example */
static void FCanSpiExampleUsage(void)
{
    printf("Usage:\r\n");

    printf("can_spi polled \r\n");
    printf("-- run can spi polled loopback mode example at controller\r\n");

    printf("can_spi intr \r\n");
    printf("-- run can spi intr loopback mode example at controller\r\n");

}

/* entry function for can_spi example */
static int FCanSpiExampleEntry(int argc, char *argv[])
{
    int ret = 0;

    /* check input args of example, exit if invaild */
    if (argc < 2)
    {
        FCanSpiExampleUsage();
        return -1;
    }

    /* parser example input args and run example */
    if (!strcmp(argv[1], "polled"))
    {
        ret = FCanSpiPolledLoopbackModeExample();
    }
    else if (!strcmp(argv[1], "intr"))
    {
        ret = FCanSpiInterruptModeExample();
    }
    return ret;
}

/* register command for can example */
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), can_spi, FCanSpiExampleEntry, can_spi example);
#endif
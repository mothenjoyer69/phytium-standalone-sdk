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
 * FilePath: cmd_i3c.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:46:03
 * Description:  This file is for i3c demo function implmentation
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0  zhangyan    2023/9/11  first commit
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
#include "i3c_ism6dso_example.h"
#include "i3c_ds1339_rtc_example.h"
#include "i3c_at24c04_eeprom_example.h"

/* usage info function for i3c example */
static void FI3cExampleUsage(void)
{
    printf("Usage:\r\n");
    printf("i3c rtc\r\n");
    printf("-- run ds1339 rtc example at controller \r\n");
    printf("i3c eeprom \r\n");
    printf("-- run at24c04 eeprom example at controller \r\n");
    printf("i3c ism6dso \r\n");
    printf("-- run ism6dso example at controller \r\n");
}

/* entry function for i3c example */
static int FI3cExampleEntry(int argc, char *argv[])
{
    int ret = 0;
    
    /* check input args of example, exit if invaild */
    if (argc < 2)
    {
        FI3cExampleUsage();
        return -1;
    }

    /* parser example input args and run example */
    if (!strcmp(argv[1], "ism6dso"))
    {
        ret = FI3cIsm6dsoExample();
    }

    if (!strcmp(argv[1], "rtc"))
    {
        ret = FI3cDs1339RtcExample();
    }

    if (!strcmp(argv[1], "eeprom"))
    {
        ret = FAt24c04EepromExample();
    }

    return ret;
}

/* register command for i3c example */
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), i3c, FI3cExampleEntry, i3c example);
#endif

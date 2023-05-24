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
 * FilePath: cmd_pcie.c
 * Date: 2023-05-09 13:26:58
 * LastEditTime: 2023-05-09 17:23:07
 * Description:  This file is for PCIe example cmd catalogue.
 *
 * Modify History:
 *  Ver       Who        Date         Changes
 * -----    ------     --------    --------------------------------------
 *  1.0   liqiaozhong  2023/5/9    add basic three examples, finish PCIe probe, config 
 *                                 space reading and writing function
 */

/***************************** Include Files *********************************/
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#ifdef CONFIG_USE_LETTER_SHELL
#include "shell.h"
#include "strto.h"
#include <stdio.h>
#include <string.h>

#include "pcie_probe_example.h"
#include "pcie_config_read_example.h"
#include "pcie_config_write_example.h"
/* usage info function for PCIe example */
static void FPcieExampleUsage(void)
{
    printf("Usage:\r\n");
    printf("pcie probe_example\r\n");
    printf("-- run PCIe probe and enumerate example.\r\n");
    printf("pcie config_read_example\r\n");
    printf("-- run PCIe config space reading example.\r\n");
    printf("pcie config_write_example\r\n");
    printf("-- run PCIe config space data writing example.\r\n");
}

/* entry function for PCIe example */
static int FPcieExampleEntry(int argc, char *argv[])
{
    int ret = 0;

    /* check input args of example, exit if invaild */
    if (argc < 2)
    {
        FPcieExampleUsage();
        return -1;
    }

    /* parser example input args and run example */
    if (!strcmp(argv[1], "probe_example"))
    {
        ret = FPcieProbeExample();
    }
    else if (!strcmp(argv[1], "config_read_example"))
    {
        ret = FPcieConfigReadExample();
    }
    else if (!strcmp(argv[1], "config_write_example"))
    {
        ret = FPcieConfigWriteExample();
    }

    return ret;
}

/* register command for PCIe example */
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), pcie, FPcieExampleEntry, PCIe example);
#endif
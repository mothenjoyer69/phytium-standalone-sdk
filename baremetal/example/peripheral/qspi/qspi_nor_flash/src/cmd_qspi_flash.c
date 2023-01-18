/*
 * Copyright : (C) 2022 Phytium Information Technology, Inc.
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
 * FilePath: cmd_qspi_flash.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:46:11
 * Description:  This files is for the qspi command functions
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   wangxiaodong  2022/3/29  first release
 * 1.1   wangxiaodong  2022/9/9   improve functions
 * 1.2   zhangyan      2022/12/7  improve functions
 */

#include <string.h>
#include <stdio.h>
#include "strto.h"
#include "ftypes.h"
#include "fdebug.h"
#include "qspi_flash_example.h"
#include "../src/shell.h"
#include "fqspi.h"

static void FQspiFlashCmdUsage(void)
{
    printf("Usage:\r\n");
    printf("    qspi probe\r\n");
    printf("        -- Probe and init qspi flash\r\n");
    printf("    qspi write channel addr str\r\n");
    printf("        -- Write str to nor flash addr memory\r\n");
    printf("    qspi read channel addr cmd\r\n");
    printf("        -- Read from nor flash addr memory by cmd\r\n");
    printf("    qspi wprotect channel is_eff\r\n");
    printf("        -- Set qspi write protect function\r\n");
    printf("    qspi auto\r\n");
    printf("        -- Auto test qspi read and write\r\n");
}

static int FQspiFlashCmdEntry(int argc, char *argv[])
{
    int ret = 0;
    u32 offset = 0;
    boolean wprotect;
    u8 cmd = 0;
    u8 channel = 0;
    u8 cs_state = 0;
    u8 dummy = 0;
    int len = 0;

    if (argc < 2)
    {
        FQspiFlashCmdUsage();
        return -1;
    }

    if (!strcmp(argv[1], "probe"))
    {
        ret = FQspiInit();
    }
    else if (!strcmp(argv[1], "write"))
    {
        if (argc < 5)
        {
            FQspiFlashCmdUsage();
            return -1;
        }
        channel = (u32)simple_strtoul(argv[2], NULL, 16);
        offset = (u32)simple_strtoul(argv[3], NULL, 16);
        ret = NorFlashWrite(offset, &argv[4], channel);
    }
    else if (!strcmp(argv[1], "read"))
    {
        if (argc < 5)
        {
            FQspiFlashCmdUsage();
            return -1;
        }
        channel = (u32)simple_strtoul(argv[2], NULL, 16);
        offset = (u32)simple_strtoul(argv[3], NULL, 16);
        cmd = (u8)simple_strtoul(argv[4], NULL, 16);
        ret = NorFlashRead(cmd, offset, channel);
    }
    else if (!strcmp(argv[1], "wprotect"))
    {
        if (argc < 4)
        {
            FQspiFlashCmdUsage();
            return -1;
        }
        channel = (u8)simple_strtoul(argv[2], NULL, 10);
        wprotect = (u32)simple_strtoul(argv[3], NULL, 10);
        ret = FQspiWProtectTest(wprotect, channel);
    }
    else if (!strcmp(argv[1], "auto"))
    {
        ret = FQspiAutoTest();
    }

    return ret;
}

SHELL_EXPORT_EXIT_MSG(qspi) =
{
    {-1, "cmd input arg invalid"},
    {FQSPI_SUCCESS, "success"},
    {FQSPI_INVAL_PARAM, "invalid parameter"},
    {FQSPI_NOT_READY, "qspi nor ready"},
    {FQSPI_NOT_ALLIGN, "qspi addr is not aligned"},
    {FQSPI_NOT_SUPPORT, "qspi not support operation"},
    {FQSPI_TIMEOUT, "qspi operations wait timeout"}
};

SHELL_EXPORT_CMD_MSG(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), qspi, FQspiFlashCmdEntry, test qspi flash);
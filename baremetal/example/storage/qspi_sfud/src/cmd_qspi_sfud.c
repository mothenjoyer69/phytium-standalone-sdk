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
 * FilePath: cmd_qspi_sfud.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:46:11
 * Description:  This file is for the qspi sfud test command functions
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   wangxiaodong  2022/3/29    first release
 * 1.1   wangxiaodong  2022/9/9     improve functions
 */

#include <string.h>
#include <stdio.h>
#include "strto.h"
#include "ftypes.h"
#include "fdebug.h"
#include "qspi_sfud_example.h"
#include "sfud_def.h"

#include "../src/shell.h"
#define FQSPI_SFUD_IO_BUF_LEN 64
static u8 io_buf[FQSPI_SFUD_IO_BUF_LEN + 1];

static void FQspiSfudCmdUsage(void)
{
    printf("Usage:\r\n");
    printf("sf probe\r\n");
    printf("-- Probe and init qspi flash\r\n");
    printf("sf read addr size\r\n");
    printf("-- Read 'size' bytes starting at 'addr'\r\n");
    printf("sf write addr str\r\n");
    printf("-- Write some bytes 'str' to flash starting at 'addr'\r\n");
    printf("sf erase addr size\r\n");
    printf("-- Erase 'size' bytes starting at 'addr'\r\n");
    printf("sf status [<volatile> <status>]\r\n");
    printf("-- Read or write '1:volatile|0:non-volatile' 'status'\r\n");
    printf("sf bench\r\n");
    printf("-- Full chip benchmark. DANGER: It will erase full chip!\r\n");
    printf("sf auto\r\n");
    printf("-- Auto test sfud in qspi flash\r\n");
}

static int FQspiSfudCmdEntry(int argc, char *argv[])
{
    int ret = 0;

    if (argc < 2)
    {
        FQspiSfudCmdUsage();
        return -1;
    }

    if (!strcmp(argv[1], "probe"))
    {
        ret = FQspiSfudInit();
    }
    else if (!strcmp(argv[1], "read"))
    {
        if (argc < 4)
        {
            FQspiSfudCmdUsage();
            return -1;
        }

        u32 addr = (u32)simple_strtoul(argv[2], NULL, 16);
        u8 len = (u8)simple_strtoul(argv[3], NULL, 16);
        if (FQSPI_SFUD_IO_BUF_LEN < len)
        {
            printf("Failed!! max read length is %d\r\n", FQSPI_SFUD_IO_BUF_LEN);
            return -1;
        }

        memset(io_buf, 0, FQSPI_SFUD_IO_BUF_LEN);
        ret = FQspiSfudRead(addr, io_buf, len);

        if (0 == ret)
        {
            FtDumpHexByte(io_buf, len);
        }
    }
    else if (!strcmp(argv[1], "write"))
    {
        if (argc < 4)
        {
            FQspiSfudCmdUsage();
            return -1;
        }

        u32 addr = (u32)simple_strtoul(argv[2], NULL, 16);
        char *str = argv[3];
        if (FQSPI_SFUD_IO_BUF_LEN < strlen(str))
        {
            printf("Failed!! max write length is %d\r\n", FQSPI_SFUD_IO_BUF_LEN);
            return -1;
        }

        memset(io_buf, 0, FQSPI_SFUD_IO_BUF_LEN);
        memcpy(io_buf, str, strlen(str) + 1);
        ret = FQspiSfudWrite(addr, io_buf, strlen(str));
    }
    else if (!strcmp(argv[1], "erase"))
    {
        if (argc < 4)
        {
            FQspiSfudCmdUsage();
            return -1;
        }

        u32 addr = (u32)simple_strtoul(argv[2], NULL, 16);
        u8 len = (u8)simple_strtoul(argv[3], NULL, 16);
        ret = FQspiSfudErase(addr, len);
    }
    else if (!strcmp(argv[1], "status"))
    {
        if (argc < 3)
        {
            u8 status = 0;
            ret = FQspiSfudReadStatus(&status);
            if (0 == ret)
            {
                printf("Flash status: 0x%x\r\n", status);
            }
        }
        else if (argc == 4)
        {
            boolean is_volatile = (u8)simple_strtoul(argv[2], NULL, 16);
            u8 status = (u8)simple_strtoul(argv[3], NULL, 16);
            ret = FQspiSfudWriteStatus(status, is_volatile);
        }
    }
    else if (!strcmp(argv[1], "bench"))
    {
        if ((argc > 2 && strcmp(argv[2], "yes")) || argc < 3)
        {
            printf("DANGER: It will erase full chip! Please run 'sf bench yes'.\r\n");
            return -1;
        }

        /* full chip benchmark test */
        ret = FQspiSfudBench();
    }
    else if (!strcmp(argv[1], "auto"))
    {
        ret = FQspiSfudAutoTest();
    }
    return ret;
}

SHELL_EXPORT_EXIT_MSG(sf) =
{
    {-1, "cmd input arg invalid"},
    {SFUD_SUCCESS, "success"},
    {SFUD_ERR_NOT_FOUND, "not found or not supported"},
    {SFUD_ERR_WRITE, "write error"},
    {SFUD_ERR_READ, "read error"},
    {SFUD_ERR_TIMEOUT, "timeout error"},
    {SFUD_ERR_ADDR_OUT_OF_BOUND, "ddress is out of flash bound"},
    {SFUD_ERR_INIT_FAILED, "initialization is failed"},
    {SFUD_ERR_TX_BUF_OUT_OF_BOUND, "transfer buff size is not enough"}
};

SHELL_EXPORT_CMD_MSG(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), sf, FQspiSfudCmdEntry, test qspi sfud);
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
 * FilePath: cmd_sf.c
 * Date: 2022-03-30 13:42:53
 * LastEditTime: 2022-03-30 13:42:54
 * Description:  This file is for the spi and qspi sfud test command functions.
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0 wangxiaodong 2022/3/29    first release, add qspi part
 * 1.1 zhugengyu    2022/4/15    add spim part
 * 1.2 liqiaozhong  2023/2/15    merge qspi and spim
 */
/***************************** Include Files *********************************/
#include <string.h>
#include <stdio.h>
#include "strto.h"
#include "fkernel.h"

#include "sdkconfig.h"
#include "ftypes.h"
#include "fdebug.h"
#include "fassert.h"
#include "fpinctrl.h"

#include "sfud_def.h"
#include "../src/shell.h"
#include "sfud_ops.h"
/************************** Constant Definitions *****************************/
#define FSPIM_SFUD_IO_BUF_LEN 64

/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/************************** Variable Definitions *****************************/
static u8 io_buf[FSPIM_SFUD_IO_BUF_LEN + 1];

/*****************************************************************************/
static void FSfudCmdUsage()
{
    printf("Usage:\r\n");
    printf("    sf probe\r\n");
    printf("        -- Probe and init SPI flash\r\n");
    printf("    sf read device_id addr size\r\n");
    printf("        -- Read 'size' bytes starting at 'addr'\r\n");
    printf("    sf write device_id addr str\r\n");
    printf("        -- Write some bytes 'str' to flash starting at 'addr'\r\n");
    printf("    sf erase device_id addr size\r\n");
    printf("        -- Erase 'size' bytes starting at 'addr'\r\n");
    printf("    sf status device_id [<volatile> <status>]\r\n");
    printf("        -- Read or write '1:volatile|0:non-volatile' 'status'\r\n");
    printf("    sf bench device_id yes\r\n");
    printf("        -- Full chip benchmark. DANGER: It will erase full chip!\r\n");
}

static int FSfudCmdEntry(int argc, char *argv[])
{
    int ret = 0;

    if (argc < 2)
    {
        FSfudCmdUsage();
        return -1;
    }

    if (!strcmp(argv[1], "probe"))
    {
        ret = FSfudInit();
    }
    else if (!strcmp(argv[1], "deinit"))
    {
        /* no deinit operation provide by SFUD */
    }
    else if (!strcmp(argv[1], "read"))
    {
        if (argc < 5)
        {
            FSfudCmdUsage();
            return -2;
        }
        
        size_t device_idx = (size_t)simple_strtoul(argv[2], NULL, 10);
        u32 addr = (u32)simple_strtoul(argv[3], NULL, 16);
        u8 len = (u8)simple_strtoul(argv[4], NULL, 16);
        if (FSPIM_SFUD_IO_BUF_LEN < len)
        {
            printf("Failed!! max read length is %d.\r\n", FSPIM_SFUD_IO_BUF_LEN);
            return -3;
        }

        memset(io_buf, 0, FSPIM_SFUD_IO_BUF_LEN);
        ret = FSfudRead(addr, device_idx, io_buf, len);

        if (0 == ret)
        {
            FtDumpHexByte(io_buf, len);
        }
    }
    else if (!strcmp(argv[1], "write"))
    {
        if (argc < 4)
        {
            FSfudCmdUsage();
            return -2;
        }

        size_t device_idx = (size_t)simple_strtoul(argv[2], NULL, 10);
        u32 addr = (u32)simple_strtoul(argv[3], NULL, 16);
        char *str = argv[4];
        if (FSPIM_SFUD_IO_BUF_LEN < strlen(str))
        {
            printf("Failed!! max write length is %d.\r\n", FSPIM_SFUD_IO_BUF_LEN);
            return -3;
        }

        memset(io_buf, 0, FSPIM_SFUD_IO_BUF_LEN);
        memcpy(io_buf, str, strlen(str) + 1);
        ret = FSfudWrite(addr, device_idx, io_buf, strlen(str));
    }
    else if (!strcmp(argv[1], "erase"))
    {
        if (argc < 4)
        {
            FSfudCmdUsage();
            return -2;
        }

        size_t device_idx = (size_t)simple_strtoul(argv[2], NULL, 10);
        u32 addr = (u32)simple_strtoul(argv[3], NULL, 16);
        u8 len = (u8)simple_strtoul(argv[4], NULL, 16);
        ret = FSfudErase(addr, device_idx, len);
    }
    else if (!strcmp(argv[1], "status"))
    {
        if (argc < 3)
        {
            u8 status = 0;
            size_t device_idx = (size_t)simple_strtoul(argv[2], NULL, 10);
            ret = FSfudReadStatus(&status, device_idx);
            if (0 == ret)
            {
                printf("Flash status: 0x%x.\r\n", status);
            }
        }
        else if (argc == 4)
        {
            size_t device_idx = (size_t)simple_strtoul(argv[2], NULL, 10);
            boolean is_volatile = (u8)simple_strtoul(argv[3], NULL, 16);
            u8 status = (u8)simple_strtoul(argv[4], NULL, 16);
            ret = FSfudWriteStatus(status, device_idx, is_volatile);
        }
    }
    else if (!strcmp(argv[1], "bench"))
    {   
        size_t device_idx = (size_t)simple_strtoul(argv[2], NULL, 10);
        if ((argc > 3 && strcmp(argv[3], "yes")) || argc < 4)
        {
            printf("DANGER: It will erase full chip! Please run 'sf bench [device_id] yes'.\r\n");
            return -4;
        }
        /* full chip benchmark test */
        ret = FSfudBench(device_idx);
    }

    return ret;
}

SHELL_EXPORT_EXIT_MSG(sf) =
{
    {0, "success"}, 
    {-1, "cmd input arg invalid"},
    {-2, "cmd input arg invalid"},
    {-3, "transfer buff size is not enough"},
    {-4, "your operation is dangerous"}
};

SHELL_EXPORT_CMD_MSG(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), sf, FSfudCmdEntry, test spi sfud);
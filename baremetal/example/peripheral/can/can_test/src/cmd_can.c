/*
 * Copyright : (C) 2022 Phytium Information Technology, Inc.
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
 * FilePath: cmd_can.c
 * Date: 2022-04-11 16:05:49
 * LastEditTime: 2022-04-11 16:05:49
 * Description:  This file is for the can test command functions
 *
 * Modify History:
 *  Ver   Who        Date        Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   wangxiaodong  2022/5/26  first release
 * 1.1   wangxiaodong  2022/9/23  improve functions
 * 1.2   zhangyan      2022/12/7  improve functions
 */

#include <string.h>
#include <stdio.h>
#include "strto.h"
#include "ftypes.h"
#include "../src/shell.h"
#include "can_test_example.h"
#include "fdebug.h"
#include "fcan.h"

static void FCanCmdUsage(void)
{
    printf("Usage:\r\n");
    printf("    can probe <can_id> <arb_baud> <data_baud> <tran_mode>\r\n");
    printf("        -- probe can, config baudrate\r\n");
    printf("        -- <can_id> 0/1, default can_id=0 \r\n");
    printf("        -- <arb_baud> 50~1000, unit kbps, default arb_baud=1000 \r\n");
    printf("        -- <data_baud> 50~5000, unit kbps, default data_baud=1000 \r\n");
    printf("        -- <tran_mode> 0 monitor mode, 1 normal mode \r\n");
    printf("    can send <can_id> <number> <is_eff>\r\n");
    printf("        -- send number of packets, default can_id=0, number=1, is_eff=0\r\n");
    printf("        -- <can_id> 0/1 \r\n");
    printf("        -- <number> send number of times\r\n");
    printf("        -- <is_eff> 0 represents standard frame, 1 represents extended frame\r\n");
    printf("    can recv <can_id> <number>\r\n");
    printf("        -- recv number of packets, default can_id=0, number=1\r\n");
    printf("        -- <can_id> 0/1 \r\n");
    printf("        -- <number> recv number of times\r\n");
    printf("    can intrinit <can_id>\r\n");
    printf("        -- init can intr, default can_id=0\r\n");
    printf("    can intrdeinit <can_id>\r\n");
    printf("        -- deinit can intr, default can_id=0\r\n");
    printf("    can deinit <can_id>\r\n");
    printf("        -- deinit can, default can_id=0\r\n");
    printf("    can auto\r\n");
    printf("        -- can auto test by can0 and can1 loopback\r\n");

}

static int FCanCmdEntry(int argc, char *argv[])
{
    int ret = 0;
    u32 can_id = 0;
    u32 arb_baud = 0;
    u32 data_baud = 0;
    u32 send_times = 0;
    u32 recv_times = 0;
    u32 is_eff = 0;
    u32 tran_mode = 0;

    u32 offset, value;

    if (argc < 2)
    {
        FCanCmdUsage();
        return -1;
    }

    if (!strcmp(argv[1], "probe"))
    {
        if (argc >= 6)
        {
            can_id = (u32)simple_strtoul(argv[2], NULL, 10);
            arb_baud = (u32)simple_strtoul(argv[3], NULL, 10);
            data_baud = (u32)simple_strtoul(argv[4], NULL, 10);
            tran_mode = (u32)simple_strtoul(argv[5], NULL, 10);
        }
        else
        {
            can_id = 0;
            arb_baud = 1000;
            data_baud = 1000;
            tran_mode = 1;
        }
        arb_baud = arb_baud * 1000;
        data_baud = data_baud * 1000;
        ret = FCanProbe(can_id, arb_baud, data_baud, tran_mode);
    }
    else if (!strcmp(argv[1], "send"))
    {
        if (argc >= 5)
        {
            can_id = (u32)simple_strtoul(argv[2], NULL, 10);
            send_times = (u32)simple_strtoul(argv[3], NULL, 10);
            is_eff = (u32)simple_strtoul(argv[4], NULL, 10);
        }
        else
        {
            can_id = 0;
            send_times = 1;
            is_eff = 0;
        }

        ret = FCanSendTest(can_id, send_times, is_eff);
    }
    else if (!strcmp(argv[1], "recv"))
    {
        if (argc >= 4)
        {
            can_id = (u32)simple_strtoul(argv[2], NULL, 10);
            recv_times = (u32)simple_strtoul(argv[3], NULL, 10);
        }
        else
        {
            can_id = 0;
            recv_times = 1;
        }

        ret = FCanRecvTest(can_id, recv_times);
    }
    else if (!strcmp(argv[1], "intrinit"))
    {
        if (argc >= 3)
        {
            can_id = (u32)simple_strtoul(argv[2], NULL, 10);
        }
        else
        {
            can_id = 0;
        }
        FCanInterruptInitTest(can_id);
    }
    else if (!strcmp(argv[1], "intrdeinit"))
    {
        if (argc >= 3)
        {
            can_id = (u32)simple_strtoul(argv[2], NULL, 10);
        }
        else
        {
            can_id = 0;
        }
        FCanInterruptDeinitTest(can_id);
    }
    else if (!strcmp(argv[1], "deinit"))
    {
        if (argc >= 3)
        {
            can_id = (u32)simple_strtoul(argv[2], NULL, 10);
        }
        else
        {
            can_id = 0;
        }
        FCanDeInitTest(can_id);
    }
    else if (!strcmp(argv[1], "debug"))
    {
        if (argc >= 3)
        {
            can_id = (u32)simple_strtoul(argv[2], NULL, 10);
        }
        else
        {
            can_id = 0;
        }
        FCanDebugTest(can_id);
    }
    else if (!strcmp(argv[1], "auto"))
    {
        FCanAutoTest();
    }

    return ret;
}

SHELL_EXPORT_EXIT_MSG(can) =
{

    {-1, "Cmd input arg invalid."},
    {FCAN_SUCCESS, "Success."},
    {FCAN_NOT_READY, "Device not ready."},
    {FCAN_FAILURE, "Operations fail."},
    {FCAN_INVAL_PARAM, "Invalid parameter."}

};
SHELL_EXPORT_CMD_MSG(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), can, FCanCmdEntry, test can);

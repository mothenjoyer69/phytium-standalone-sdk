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
 * FilePath: cmd_adc.c
 * Date: 2022-7-10 14:53:42
 * LastEditTime: 2022-7-17 17:48:42
 * Description: This file is for adc test command list.
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   wangxiaodong  2022/7/17   init commit
 */

#include <string.h>
#include <stdio.h>
#include "strto.h"
#include "ftypes.h"
#include "fdebug.h"
#include "adc_example.h"
#include "../src/shell.h"
#include "fadc.h"

static void FAdcCmdUsage(void)
{
    printf("Usage:\r\n");
    printf("    adc probe [id]\r\n");
    printf("        -- Probe and init adc 'id'\r\n");
    printf("        -- Default id=0\r\n");
    printf("    adc config [convert_mode] [channel_mode] [convert_interval] [clock_div]\r\n");
    printf("        -- Set adc 'convert_mode' and 'div'\r\n");
    printf("    adc chan-threshold [channel] [high_threshold] [low_threshold]\r\n");
    printf("        -- Set adc 'channel', 'threshold' \r\n");
    printf("    adc chan-enable [channel] [state]\r\n");
    printf("        -- Enable or disable channel, state=0: disable, others enable\r\n");
    printf("    adc read [channel] \r\n");
    printf("        -- Read adc 'channel' value\r\n");
    printf("    adc start\r\n");
    printf("        -- Start adc \r\n");
    printf("    adc stop\r\n");
    printf("        -- Stop adc\r\n");
    printf("    adc debug\r\n");
    printf("        -- View adc information\r\n");
    printf("    adc intr-init\r\n");
    printf("        -- Init adc intr\r\n");
    printf("    adc intr-deinit\r\n");
    printf("        -- Deinit adc intr\r\n");
    printf("    adc deinit\r\n");
    printf("        -- Deinit adc\r\n");
    printf("    adc auto\r\n");
    printf("        -- Automatic test adc\r\n");

}

static int FAdcCmdEntry(int argc, char *argv[])
{
    int ret = 0;
    u32 adc_id = 0;
    u32 channel = 0;
    u8 convert_mode = 0;
    u8 channel_mode = 0;
    u32 convert_interval = 0;
    u32 clk_div = 0;
    u16 high_threshold = 0;
    u16 low_threshold = 0;
    u16 enable = 0;

    if (argc < 2)
    {
        FAdcCmdUsage();
        return -1;
    }

    if (!strcmp(argv[1], "probe"))
    {
        if (argc >= 3)
        {
            adc_id = (u32)simple_strtoul(argv[2], NULL, 10);
        }
        else
        {
            adc_id = 0;
        }
        ret = FAdcInitTest(adc_id);
    }
    else if (!strcmp(argv[1], "config"))
    {
        if (argc >= 7)
        {
            convert_mode = (u8)simple_strtoul(argv[2], NULL, 10);
            channel_mode = (u8)simple_strtoul(argv[3], NULL, 10);
            convert_interval = (u32)simple_strtoul(argv[4], NULL, 10);
            clk_div = (u32)simple_strtoul(argv[5], NULL, 10);
        }
        else
        {
            convert_mode = 0;
            channel_mode = 0;
            convert_interval = 10;
            clk_div = 8;
        }
        ret = FAdcConfigTest(convert_mode, channel_mode, convert_interval, clk_div);
    }
    else if (!strcmp(argv[1], "chan-threshold"))
    {
        if (argc >= 5)
        {
            channel = (u32)simple_strtoul(argv[2], NULL, 10);
            high_threshold = (u16)simple_strtoul(argv[3], NULL, 10);
            low_threshold = (u16)simple_strtoul(argv[4], NULL, 10);
        }
        else
        {
            channel = 0;
            high_threshold = 1000;
            low_threshold = 0;
        }
        ret = FAdcChannelThresholdSetTest(channel, high_threshold, low_threshold);
    }
    else if (!strcmp(argv[1], "chan-enable"))
    {
        if (argc >= 4)
        {
            channel = (u32)simple_strtoul(argv[2], NULL, 10);
            enable = (u16)simple_strtoul(argv[3], NULL, 10);
        }
        else
        {
            channel = 0;
            enable = 1;
        }
        boolean state = enable ? TRUE : FALSE;
        FAdcChannelEnableTest(channel, state);
    }
    else if (!strcmp(argv[1], "read"))
    {
        if (argc >= 3)
        {
            channel = (u32)simple_strtoul(argv[2], NULL, 10);
        }
        else
        {
            channel = 0;
        }
        ret = FAdcReadTest(channel);
    }
    else if (!strcmp(argv[1], "start"))
    {
        FAdcStartTest();
    }
    else if (!strcmp(argv[1], "stop"))
    {
        FAdcStopTest();
    }
    else if (!strcmp(argv[1], "debug"))
    {
        if (argc >= 3)
        {
            channel = (u32)simple_strtoul(argv[2], NULL, 10);
        }
        else
        {
            channel = 0;
        }
        FAdcDebug(channel);
    }
    else if (!strcmp(argv[1], "intr-init"))
    {
        FAdcInterruptInitTest();
    }
    else if (!strcmp(argv[1], "intr-deinit"))
    {
        FAdcInterruptDeinitTest();
    }
    else if (!strcmp(argv[1], "deinit"))
    {
        FAdcDeinitTest();
    }
    else if (!strcmp(argv[1], "auto"))
    {
        ret = FAdcAutoTest(0);
    }

    return ret;
}

SHELL_EXPORT_EXIT_MSG(adc) =
{
    {-1, "cmd input arg invalid"},
    {FADC_SUCCESS, "success"},
    {FADC_ERR_INVAL_PARM, "invalid parameter"},
    {FADC_ERR_NOT_READY, "adc not ready"},
    {FADC_ERR_TIMEOUT, "adc operations wait timeout"},
    {FADC_ERR_CMD_FAILED, "adc operations fail"}

};
SHELL_EXPORT_CMD_MSG(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), adc, FAdcCmdEntry, test adc);
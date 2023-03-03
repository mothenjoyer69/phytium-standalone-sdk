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
 * FilePath: cmd_media.c
 * Date: 2022-12-10 14:53:42
 * LastEditTime: 2023-02-20 17:48:42
 * Description:  This file is for defining the test commands
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 *  1.0  Wangzq     2022/12/20    Modify the format and establish the version
 *  1.1  Wangzq     2023/02/20     Add the multi-display config
 */
#include <string.h>
#include <stdio.h>
#include "strto.h"
#include "ftypes.h"
#include "fdebug.h"
#include "lv_stress_test.h"
#include "lv_demo_stress.h"
#include "fdc_common_hw.h"
#include "../src/shell.h"
#include "FDcDp.h"
#include "lv_port_disp.h"
#include "fdp_hw.h"


static InputParm input_config;

InputParm *InputParaReturn(void)
{
    return &input_config;
}

static void FMediaCmdUsage(void)
{
    printf("Usage:\r\n");
    printf("media test start\r\n");
    printf("--  Media\r\n");
}

static int FMediaCmdEntry(int argc, char *argv[])
{
    int ret = 0;
    u32 width = 0;
    u32 height = 0;
    u32 multi_mode = 0;
    if (argc < 2)
    {
        FMediaCmdUsage();
        return -1;
    }

    if (!strcmp(argv[1], "start"))
    {
        if (argc >= 3)
        {
            input_config.channel = (u32)simple_strtoul(argv[2], NULL, 10);
            width = (u32)simple_strtoul(argv[3], NULL, 10);
            height = (u32)simple_strtoul(argv[4], NULL, 10);
            input_config.multi_mode = (u32)simple_strtoul(argv[5], NULL, 10);
        }
        else
        {
            input_config.channel = 0;
            width = 1024;
            height = 768;
        }
        input_config.pixel_mode = FDcResToModeNum(width, height);
        stress();
    }

    return ret;
}
SHELL_EXPORT_EXIT_MSG(Media) =
{
    {-1, "cmd input arg invalid"},
    {FMEDIA_DP_SUCCESS, "success"},
    {FMEDIA_DC_SUCCESS, "success"},
    {FMEDIA_DEFAULT_PARAM_ERR, "invalid parameter"},
    {FMEDIA_ERR_PIXEL, "pixel set error "},
    {FMEDIA_ERR_EDID, "can not get the edid information"},
    {FMEDIA_AUX_CONNECT_FAILED, "aux connect failed"},
    {FMEDIA_TRAIN_TIME_ERR, "the max time of train attempt"},
    {FMEDIA_REACH_MAX_VOLTAGE, "the max voltage is reached"}

};

SHELL_EXPORT_CMD_MSG(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), Media, FMediaCmdEntry, test Media);
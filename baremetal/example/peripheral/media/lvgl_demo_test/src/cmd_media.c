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
 * FilePath: cmd_media.c
 * Date: 2022-12-06 14:53:42
 * LastEditTime: 2023-02-20 18:48:42
 * Description:  This file is for defining the test commands
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 *  1.0  Wangzq     2022/12/20    Modify the format and establish the version
 *  1.1  Wangzq     2023/02/20     Add the multi-display config
 */

/***************************** Include Files *********************************/
#include <string.h>
#include <stdio.h>
#include "strto.h"
#include "ftypes.h"
#include "fdebug.h"
#include "../src/shell.h"
#include "ferror_code.h"

#include "fdc_common_hw.h"
#include "fdcdp.h"
#include "fdp_hw.h"

#include "lv_port_disp.h"
#include "lv_obj.h"
#include "lv_conf.h"
#include "lv_demo.h"


/************************** Variable Definitions *****************************/
static InputParm input_config;

/************************** Function Prototypes ******************************/
InputParm *InputParaReturn(void)
{
    return &input_config;
}

static void FMediaCmdUsage(void)
{
    printf("Usage:\r\n");
    printf("    Media probe \r\n");
    printf("        -- probe media, config the media-ctrl\r\n");
    printf("    Media init <channel> <width> <height> <multi_mode> <color_depth> <refresh_rate\r\n");
    printf("        -- <channel> 0~2, the channel being to init ,default channel is 0\r\n");
    printf("        -- <width>  the width of screen ,default width is 1024\r\n");
    printf("        -- <height> the height of screen ,default height is 768\r\n");
    printf("        -- <multi_mode> 0~2,the mode of multi-display ,default single dp is clone,for multi-display,clone is 0, hor is 1, ver is 2\r\n");
    printf("        -- <color_depth> the color_depth of screen ,default color_depth is 32\r\n");
    printf("        -- <refresh_rate> the refresh_rate of screen ,default refresh_rate is 60\r\n");
    printf("    Media demo \r\n");
    printf("        -- a test demo for user to comprehend the driver\r\n");
    printf("    Media intrinit \r\n");
    printf("        -- init the interrupt control\r\n");
    printf("    Media intrdeinit \r\n");
    printf("        -- deinit the interrupt control\r\n");
    printf("    Media deinit <id> \r\n");
    printf("        -- <id> 0~2,the channel which user wants to deinit \r\n");
    printf("    Media debug <id> \r\n");
    printf("        -- <id> 0~2,the channel which user wants to debug\r\n");

}

static FError FMediaCmdEntry(int argc, char *argv[])
{
    FError ret = FMEDIA_DCDP_SUCCESS;
    u32 id;

    if (argc < 2)
    {
        FMediaCmdUsage();
        return -1;
    }

    if (!strcmp(argv[1], "probe"))
    {

        ret = FMediaCtrlProbe();
    }

    if (!strcmp(argv[1], "init"))
    {
        if (argc >= 3)
        {
            input_config.channel  = (u32)simple_strtoul(argv[2], NULL, 10);
            if (input_config.channel > FDCDP_INSTANCE_NUM)
            {
                printf("please insert the correct num,such as 0,1 or 2 \r\n");
            }
            input_config.width = (u32)simple_strtoul(argv[3], NULL, 10);
            input_config.height = (u32)simple_strtoul(argv[4], NULL, 10);
            input_config.multi_mode = (u32)simple_strtoul(argv[5], NULL, 10);
            input_config.color_depth = (u32)simple_strtoul(argv[6], NULL, 10);
            input_config.refresh_rate = (u32)simple_strtoul(argv[7], NULL, 10);
        }
        else
        {
            input_config.channel = 0;
            input_config.width = 1024;
            input_config.height = 768;
            input_config.multi_mode = 0;
            input_config.color_depth = 32;
            input_config.refresh_rate = 60;
        }
        ret = FMediaDispInit(input_config.channel, input_config.width, input_config.height, input_config.multi_mode, input_config.color_depth,  input_config.refresh_rate);
    }
<<<<<<< HEAD
=======
#if LV_USE_DEMO_BENCHMARK
    if (!strcmp(argv[1], "demo"))
    {
        benchmark();
    }
#endif
#if LV_USE_DEMO_STRESS
    if (!strcmp(argv[1], "demo1"))
    {
        stress();
    }

#endif

#if LV_USE_DEMO_WIDGETS
    if (!strcmp(argv[1], "demo2"))
    {
        widgets();
    }
#endif
>>>>>>> public_gitlab/master

    if (!strcmp(argv[1], "intrinit"))
    {
        FMediaInterruptInit();
    }
    if (!strcmp(argv[1], "intrdeinit"))
    {
        FMediaInterruptDeinit();
    }
<<<<<<< HEAD
    if (!strcmp(argv[1], "demo"))
    {
#if LV_USE_DEMO_BENCHMARK
        benchmark();
#endif
#if LV_USE_DEMO_STRESS
        stress();
#endif
#if LV_USE_DEMO_WIDGETS
        widgets();
#endif
    }
=======
>>>>>>> public_gitlab/master

    if (!strcmp(argv[1], "deinit"))
    {
        if (argc >= 3)
        {
            id = (u32)simple_strtoul(argv[2], NULL, 10);
        }
        FMediaChannelDeinit(id);
    }
    if (!strcmp(argv[1], "debug"))
    {
        if (argc >= 3)
        {
            id = (u32)simple_strtoul(argv[2], NULL, 10);
        }
        FMediaDebug(id);
    }
    return  ret;
}

SHELL_EXPORT_EXIT_MSG(Media) =
{
    {-1, "cmd input arg invalid"},
    {FMEDIA_DP_SUCCESS, "success"},
    {FMEDIA_DC_SUCCESS, "success"},
<<<<<<< HEAD
    {FMEDIA_DCDP_SUCCESS, "success"},
=======
    {FMEDIA_DCDP_SUCCESS,"success"},
>>>>>>> public_gitlab/master
    {FMEDIA_DEFAULT_PARAM_ERR, "invalid parameter"},
    {FMEDIA_ERR_PIXEL, "pixel set error "},
    {FMEDIA_ERR_EDID, "can not get the edid information"},
    {FMEDIA_AUX_CONNECT_FAILED, "aux connect failed"},
    {FMEDIA_TRAIN_TIME_ERR, "the max time of train attempt"},
    {FMEDIA_REACH_MAX_VOLTAGE, "the max voltage is reached"}

};

SHELL_EXPORT_CMD_MSG(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), Media, FMediaCmdEntry, test Media);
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
 * Date: 2022-12-06 14:53:42
 * LastEditTime: 2022-12-06 17:48:42
 * Description:  This files is for defining the test commands
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 *  V1.0  Wangzq     2022-12-20  Modify the format and establish the version
 * ----- ------     --------    --------------------------------------
 */
#include <string.h>
#include <stdio.h>
#include "strto.h"
#include "ftypes.h"
#include "fdebug.h"
#include "lv_benchmark_test.h"
#include "fdc_common_hw.h"
#include "../src/shell.h"
#include "fdcdp.h"
#include "lv_port_disp.h"
#include "fdp_hw.h"

u32 lvgl_static_channel;
u32 lvgl_static_mode;

extern FDcDp dcdp_config;
extern FDcConfig dc_config;
extern FDpConfig dp_config;

extern void disp_enable_update(void);
extern void disp_disable_update(void);

static void FMediaCmdUsage(void)
{
    printf("Usage:\r\n");
    printf("media test start\r\n");
    printf("-- Media\r\n");
}

extern void disp_enable_update(void);
extern void disp_disable_update(void);

static void on_benchmark_finished(void)
{
    disp_enable_update();
    printf("task is over \r\n");
}
static void lv_hpd_detect(void)
{
    u32 ret;
    FDcDp *instance_p = &dcdp_config;
    if (dcdp_config.connect_flg == 1)
    {
        /*HPD检测，当连接时，先确认是否已经连接过，link rate 不为0，则表示连接过，则不作处理，否则重新初始化*/
        if (FDpChannelRegRead(instance_p->dp_instance_p->config.dp_channe_base_addr, FDPTX_LINK_BW_SET) != 0)
        {
            printf("Dp has been setted, do not need reconnected\r\n");
        }
        else
        {
            printf("Dp has connected\r\n");
            ret = FDcDpGetDefaultConfig(&dcdp_config, lvgl_static_channel);
            if (ret != 0)
            {
                printf("Get default failed\r\n");
            }
            ret = FDcDpSetBasicParam(&dcdp_config, lvgl_static_channel, lvgl_static_mode);
            if (ret != 0)
            {
                printf("Set basic parameters failed\r\n");
            }
            ret = FDcDpInitial(&dcdp_config, lvgl_static_channel, lvgl_static_mode);
        }
        dcdp_config.connect_flg = 0;
    }
}

int benchmark(void)
{
    TimerInit();
    lv_init();
    lv_port_disp_init();

    LV_LOG("Running LVGL Benchmark...");
    LV_LOG("Please stand by...");
    LV_LOG("NOTE: You will NOT see anything until the end.");

    disp_disable_update();

    lv_demo_benchmark_set_finished_cb(&on_benchmark_finished);
    lv_demo_benchmark_set_max_speed(true);
    lv_demo_benchmark();


    TimerEnable();
    disp_enable_update();
    while (1)
    {
        lv_timer_handler(); //! run lv task at the max speed

        lv_hpd_detect();
    }
}


static int FMediaCmdEntry(int argc, char *argv[])
{
    int ret = 0;
    u32 width = 0;
    u32 height = 0;
    extern u32 lvgl_static_channel;
    extern u32 lvgl_static_mode;

    if (argc < 2)
    {
        FMediaCmdUsage();
        return -1;
    }

    if (!strcmp(argv[1], "start"))
    {
        if (argc >= 3)
        {
            lvgl_static_channel = (u32)simple_strtoul(argv[2], NULL, 10);
            width = (u32)simple_strtoul(argv[3], NULL, 10);
            height = (u32)simple_strtoul(argv[4], NULL, 10);
        }
        else
        {
            lvgl_static_channel = 0;
            width = 1024;
            height = 768;
        }
        lvgl_static_mode = FDcResToModeNum(width, height);
        benchmark();
        return ret;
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
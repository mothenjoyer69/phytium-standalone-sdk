/*
 * Copyright (C) 2023, Phytium Technology Co., Ltd.   All Rights Reserved.
 *
 * Licensed under the BSD 3-Clause License (the "License"); you may not use
 * this file except in compliance with the License. You may obtain a copy of
 * the License at
 *
 *     https://opensource.org/licenses/BSD-3-Clause
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 *
 * FilePath: i2s_dp_init.c
 * Created Date: 2023-10-07 16:48:37
 * Last Modified: 2025-07-08 15:38:05
 * Description:  This file is for the I2S DP init example function implmentation.
 *
 * Modify History:
 *  Ver       Who             Date         Changes
 * -----   ----------       --------     ---------------------------------
 *  1.0   wangzongqiang    2023/07/23    init
 *  1.1   liqiaozhong      2023/12/19    solve bdl miss intr issue
 */

#include <string.h>
#include <stdio.h>
#include "strto.h"

#include "fparameters.h"

#include "fparameters_comm.h"

#include "finterrupt.h"
#include "fcache.h"
#include "fmemory_pool.h"
#include "fcpu_info.h"

#include "fdcdp.h"
#include "fdp_hw.h"
#include "fdcdp_crtc.h"
#include "fdcdp_reg.h"

#include "i2s_dp_init.h"
/***************** Macros (Inline Functions) Definitions *********************/
static FDcDp dcdp_config;
static u8 static_frame_buffer_address[1920 * 1080 * 4] __attribute__((aligned(128))) = {0};/*Framebuffer 大小 (字节) = 屏幕宽度 (像素) × 屏幕高度 (像素) × 每像素位数 (bpp) / 8*/

typedef struct
{
    u32 bit_depth;
    u32 bpc;
    u32 color_depth;
    u32 clock_mode;
    u32 color_rep;
    u32 width;
    u32 height;
    u32 multi_mode;
} FuserCfg;

static const FuserCfg user_cfg = {
    .bit_depth = 8,
    .bpc = 8,
    .color_depth = 32,
    .clock_mode = 1,
    .color_rep = 0,
    .width = 640,
    .height = 480,
    .multi_mode = 0/*0:clone, 1 :horz, 2:vert*/
};

// 通道组合
#define CHANNEL_NONE     0x0  /*不选择*/
#define CHANNEL_DP_0        0x1  /*通道0*/
#define CHANNEL_DP_1        0x2  /*通道1*/
#define CHANNEL_DP_2        0x4  /*通道2*/
#define CHANNEL_DP_0_1      (CHANNEL_DP_0 | CHANNEL_DP_1)    /*通道0 1*/
#define CHANNEL_DP_0_2      (CHANNEL_DP_0 | CHANNEL_DP_2)    /*通道0 2*/
#define CHANNEL_DP_1_2      (CHANNEL_DP_1 | CHANNEL_DP_2)    /*通道1 2*/
#define CHANNEL_DP_ALL      (CHANNEL_DP_0 | CHANNEL_DP_1 | CHANNEL_DP_2)  /*通道0 1 2*/

static u32 channel_mask = CHANNEL_DP_0_1;  /* 默认选择双通道*/
/***************** functions*************************************************/
/**
 * @name: FMediaChannelIsSelected
 * @msg:  the channel for testing the media
 * @return Null
 */
u8 FMediaChannelIsSelected(u32 channel_index) {
    if (channel_index < FDP_INSTANCE_NUM) {
        return (channel_mask >> channel_index) & 0x1;
    }
    return 0;
}

/**
 * @name: FMediaCtrlProbe
 * @msg:  init the media control
 * @return ret,FMEDIA_DP_SUCCESS means success
 */
FError FMediaCtrlProbe(void)
{
    FError ret = FDP_SUCCESS;
    u32 index;

   for (index = 0; index < FDC_INSTANCE_NUM; index ++)
    {
        FDcDpCfgInitialize(&dcdp_config, index);
        dcdp_config.dc_instance_p[index].config = *FDcLookupConfig(index);
    }
    for (index = 0; index < FDP_INSTANCE_NUM; index ++)
    {
        dcdp_config.dp_instance_p[index].config = *FDpLookupConfig(index);
    }
    return ret;
}

/**
 * @name: FMediaInit
 * @msg:  init the media control
 * @return ret,FMEDIA_DP_SUCCESS means success
 */
FError FMediaInit(void)
{
    FError ret = FDP_SUCCESS;
    u32 index;

    ret = FMediaCtrlProbe();
    if (ret != FDP_SUCCESS)
    {
        printf("FMediaCtrlProbe probe error.\r\n");
    }
    /*设置用户参数*/
  for (index = 0; index < FDP_INSTANCE_NUM; index ++)
    {
        if (FMediaChannelIsSelected(index))
        {
            dcdp_config.dp_instance_p[index].trans_config.bit_depth = user_cfg.bit_depth;

            dcdp_config.dc_instance_p[index].crtc.bpc = user_cfg.bpc;

            dcdp_config.dc_instance_p[index].color_depth = user_cfg.color_depth;

            dcdp_config.dp_instance_p[index].trans_config.clock_mode = user_cfg.clock_mode;

            dcdp_config.dp_instance_p[index].trans_config.color_rep_format = user_cfg.color_rep;

            dcdp_config.dc_instance_p[index].channel = index;

            dcdp_config.dp_instance_p[index].port = index;

            dcdp_config.dc_instance_p[index].fb_addr = (uintptr)static_frame_buffer_address ;/*当前例程虚拟地址和物理地址一致，实际需要根据需要进行映射*/

            dcdp_config.dc_instance_p[index].fb_virtual = (uintptr)static_frame_buffer_address ;/*当前例程虚拟地址和物理地址一致，实际需要根据需要进行映射*/

            FDcDpGeneralCfgInitial(&dcdp_config, index);
        }
    }

    for (index = 0; index < FDP_INSTANCE_NUM; index ++)
    {
        if (FMediaChannelIsSelected(index))
        {
            FDcDpInitial(&dcdp_config, index, 640, 480);
        }
    }

    return ret;
}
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
 * FilePath: media_test_example_v2.c
 * Date: 2023-08-05 16:05:49
 * LastEditTime: 2023-08-10 16:05:49
 * Description:  This file is for lighting up the screen  and providing a example
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 *  1.0  Wangzq     2023/08/10   Modify the format and establish the version
 */

/***************************** Include Files *********************************/
#include <string.h>
#include "finterrupt.h"
#include "fcpu_info.h"
#include "fparameters.h"
#include "fdebug.h"
#include "fio.h"
#include "fsleep.h"
#include "fassert.h"
#include "fmmu.h"

#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
#warning "Please include sdkconfig.h"
#endif

#include "fdp_v2_hw.h"
#include "fdcdp_v2.h"
#include "fdcdp_v2_reg.h"

#include "media_test_example.h"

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
/************************** Variable Definitions *****************************/
static FDcDp dcdp_config;
static GraphicsTest blt_buffer;
static u8 static_frame_buffer_address[1920 * 1080 * 4] __attribute__((aligned(128))) = {0};/*Framebuffer 大小 (字节) = 屏幕宽度 (像素) × 屏幕高度 (像素) × 每像素位数 (bpp) / 8*/
static void FMediaHpdBreakCallback(void *args, u32 index);
static void FMediaHpdConnectCallback(void *args, u32 index);
static void FMediaAuxTimeoutCallback(void *args, u32 index);
static void FMediaAuxErrorCallback(void *args, u32 index);
static void FMediaIrqSet(FDcDp *instance);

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

/************************** Function Prototypes ******************************/
/**
 * @name: FMediaHpdDetect
 * @msg:  detect the hpd status
 * @return Null
 */
void FMediaHpdDetect(void)
{
    FDcDp *instance = &dcdp_config;
    u32 ret;
    u8 index;
    instance->multi_mode = user_cfg.multi_mode;
    for (index = 0; index < FDP_INSTANCE_NUM; index++)
    {
        if (FMediaChannelIsSelected(index))
        {
            if ((instance->connect_flg[index] == FDCDP_DISCONNCET_TO_CONNECT) && instance->has_train_dp[index] == FDCDP_NOT_TRAIN)
            {
                FDcDpV2CfgInitialize(instance, index);
                ret = FDcDpV2Initial(instance, index, user_cfg.width, user_cfg.height);
                if (ret != FDP_SUCCESS)
                {
                    printf("Hotplug failed\r\n");
                }
                instance->connect_flg[index] = 0;
            }
        }
    }
}

/**
 * @name: FMediaHpdConnectCallback
 * @msg:  the hpd connect event
 * @param  {void} *args is the instance of dcdp
 * @param  {u32} index is the channel
 * @return Null
 */
static void FMediaHpdConnectCallback(void *args, u32 index)
{
    FASSERT(args != NULL);
    FDcDp *instance = (FDcDp *)args;
    uintptr addr = instance->dp_instance_p[index].config.dp_channe_base_addr;
    FDpV2ChannelRegRead(addr, PHYTIUM_DP_INTERRUPT_STATUS); /*clear interrupt*/
    FDcDpV2HotPlug(instance, index, FDCDP_DISCONNCET_TO_CONNECT);
    instance->connect_flg[index] = 1;
    printf("FMediaHpdConnectCallback\r\n", index);
}

/**
 * @name: FMediaHpdBreakCallback
 * @msg:  the hpd disconnect event
 * @param  {void} *args is the instance of dcdp
 * @param  {u32} index is the channel
 * @return Null
 */
static void FMediaHpdBreakCallback(void *args, u32 index)
{
    FASSERT(args != NULL);
    FDcDp *instance = (FDcDp *)args;
    uintptr addr = instance->dp_instance_p[index].config.dp_channe_base_addr;
    FDpV2ChannelRegRead(addr, PHYTIUM_DP_INTERRUPT_STATUS); /*clear interrupt*/
    FDcDpV2HotPlug(instance, index, FDCDP_CONNECT_TO_DISCONNCET);
    instance->connect_flg[index] = 0;
    printf("FMediaHpdBreakCallback\r\n", index);
}

/**
 * @name: FMediaAuxTimeoutCallback
 * @msg:  the aux timeout  event
 * @param  {void} *args is the instance of dcdp
 * @param  {u32} index is the channel
 * @return Null
 */
static void FMediaAuxTimeoutCallback(void *args, u32 index)
{
    FASSERT(args != NULL);
    FDcDp *instance = (FDcDp *)args;
    uintptr addr = instance->dp_instance_p[index].config.dp_channe_base_addr;
    FDpV2ChannelRegRead(addr, PHYTIUM_DP_INTERRUPT_STATUS); /*clear interrupt*/
    printf("Dp:%d aux connect timeout\r\n", index);
}

/**
 * @name: FMediaAuxErrorCallback
 * @msg:  the aux error  event
 * @param  {void} *args is the instance of dcdp
 * @param  {u32} index is the channel
 * @return Null
 */
static void FMediaAuxErrorCallback(void *args, u32 index)
{
    FASSERT(args != NULL);
    FDcDp *instance = (FDcDp *)args;
    uintptr addr = instance->dp_instance_p[index].config.dp_channe_base_addr;
    FDpV2ChannelRegRead(addr, PHYTIUM_DP_INTERRUPT_STATUS); /*clear interrupt*/
    printf("Dp:%d aux connect error\r\n", index);
}

/**
 * @name: FMediaAuxRecievedCallback
 * @msg:  the aux replay intr
 * @param  {void} *args is the instance of dcdp
 * @param  {u32} index is the channel
 * @return Null
 */
_UNUSED static void FMediaAuxRecievedCallback(void *args, u32 index)
{
    FASSERT(args != NULL);
    FDcDp *instance = (FDcDp *)args;
    uintptr addr = instance->dp_instance_p[index].config.dp_channe_base_addr;
    FDpV2ChannelRegRead(addr, PHYTIUM_DP_INTERRUPT_STATUS); /*clear interrupt*/
    printf("Dp:%d aux reply recieved\r\n", index);
}

/**
 * @name: FMediaIrqSet
 * @msg:  set the irq event and instance
 * @param {FDcDp} *instance is the instance of dcdp
 * @return Null
 */
static void FMediaIrqSet(FDcDp *instance)
{
    FASSERT(instance != NULL);

    u32 cpu_id;
    FDcDpIntrConfig intr_config;
    memset(&intr_config, 0, sizeof(intr_config));

    GetCpuId(&cpu_id);
    u32 index;

    for (index = 0; index < FDC_INSTANCE_NUM; index ++)
    {   if (FMediaChannelIsSelected(index))
        {
            InterruptSetTargetCpus(instance->dp_instance_p[index].config.irq_num, cpu_id);/*the dc0 and dc1 have the same num of irq_num*/

            InterruptSetPriority(instance->dp_instance_p[index].config.irq_num, 0);/*the dp0 and dp1 have the same irq_num*/
            InterruptInstall(instance->dp_instance_p[index].config.irq_num, FDcDpV2InterruptHandler, instance, "");
            InterruptUmask(instance->dp_instance_p[index].config.irq_num);
        }
    }

    FDcDpV2RegisterHandler(instance, FDCDP_HPD_IRQ_CONNECTED, FMediaHpdConnectCallback, (void *)instance);
    FDcDpV2RegisterHandler(instance, FDCDP_HPD_IRQ_DISCONNECTED, FMediaHpdBreakCallback, (void *)instance);
    FDcDpV2RegisterHandler(instance, FDCDP_AUX_REPLY_TIMEOUT, FMediaAuxTimeoutCallback, (void *)instance);
    FDcDpV2RegisterHandler(instance, FDCDP_AUX_REPLY_ERROR, FMediaAuxErrorCallback, (void *)instance);

}

static void FMediaIrqAllEnable(FDcDp *instance)
{
    int index = 0;
    FDcDpIntrEventType event_type = FDCDP_HPD_IRQ_CONNECTED;
    for (index = 0; index < FDP_INSTANCE_NUM; index++)
    {
        for (event_type = 0; event_type < FDCDP_INTR_MAX_NUM; event_type++)
        {
            FDcDpV2IrqEnable(instance, index, event_type);
        }
    }
}

void FMediaInterruptInit(void)
{
    /* set media irq handler */
    FMediaIrqSet(&dcdp_config);
    FMediaIrqAllEnable(&dcdp_config);
}

/**
 * @name: PhyFramebufferWrite
 * @msg:  write the rgb to the dc
 * @param {FDcCtrl} *instance is the struct of dc
 * @param {uintptr} offset is the addr
 * @param {u32} length is the length of the pixel
 * @param {void*} config is rgb value
 * @return Null
 */
static void PhyFramebufferWrite(FDcCtrl *instance, uintptr offset, u32 length,  void *config)
{
    u32 Index;
    for (Index = 0; Index < length; Index++)
    {
        FtOut32(instance->fb_virtual + offset + Index * 4, *((u32 *)(config + Index * 4))) ;
    }
    return;
}

/**
 * @name: BltVideoToFill
 * @msg:  fill the rgb into the dc
 * @param {FDcCtrl} *instance is the struct of dc
 * @param {GraphicsTest} config is the RGB value
 * @param {u32} width is the width of screen
 * @return Null
 */
static void BltVideoToFill(FDcCtrl *instance, GraphicsTest *config, u32 width, u32 height)
{
    FASSERT(instance  != NULL);
    FASSERT(config  != NULL);

    u32  Stride;
    u32  I;
    u32  J;
    u32  Blt;

    Stride = FDcV2WidthToStride(width, 32, 0);
    memcpy(&Blt, config, sizeof(GraphicsTest));
    for (I = 0; I < (height); I++)
    {
        for (J = 0; J < (width * 2); J++)
        {
            PhyFramebufferWrite(instance, I * Stride + J * 4, 1, &Blt);
        }
    }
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
    {   if (FMediaChannelIsSelected(index))
        {
            FDcDpV2CfgInitialize(&dcdp_config, index);
            dcdp_config.dc_instance_p[index].config = *FDcV2LookupConfig(index);
        }
    }

    for (index = 0; index < FDP_INSTANCE_NUM; index ++)
    {
        if (FMediaChannelIsSelected(index))
        {
            dcdp_config.dp_instance_p[index].config = *FDpV2LookupConfig(index);
        }
    }
    return ret;
}

/**
 * @name: FMediaChannelIsSelected
 * @msg:  the channel for testing the media
 * @return Null
 */
u8 FMediaChannelIsSelected(u32 channel_index)
{
    if (channel_index < FDP_INSTANCE_NUM) {
        return (channel_mask >> channel_index) & 0x1;
    }
    return 0;
}

/**
 * @name: FMediaDisplayDemo
 * @msg:  the demo for testing the media
 * @return Null
 */
void FMediaDisplayDemo(u32 index)
{
    blt_buffer.Red = 0x0;
    blt_buffer.Green = 0xff;
    blt_buffer.Blue = 0xff;
    blt_buffer.reserve = 0;
    BltVideoToFill(&dcdp_config.dc_instance_p[index], &blt_buffer, 640, 480);

    return ;
}

FError FMediaExample(void)
{
    FError ret = FDP_SUCCESS;
    u32 index;

    ret = FMediaCtrlProbe();
    if (ret != FDP_SUCCESS)
    {
        printf("FMediaCtrlProbe probe error!\n");
        goto err;
    }
    for (index = 0; index < FDP_INSTANCE_NUM; index ++)
    {
        if (FMediaChannelIsSelected(index))
        {
            dcdp_config.dp_instance_p[index].trans_config.bit_depth = user_cfg.bit_depth;

            dcdp_config.dc_instance_p[index].crtc.bpc = user_cfg.bpc;

            dcdp_config.dc_instance_p[index].color_depth = user_cfg.color_depth;

            dcdp_config.dp_instance_p[index].trans_config.clock_mode = user_cfg.clock_mode;

            dcdp_config.dp_instance_p[index].trans_config.color_rep_format = user_cfg.color_rep;

            dcdp_config.dp_instance_p[index].trans_config.phy_mode = FDP_PHY_MODE_DPX4;

            dcdp_config.dc_instance_p[index].channel = index;

            dcdp_config.dp_instance_p[index].port = index;

            dcdp_config.dc_instance_p[index].fb_addr = (uintptr)static_frame_buffer_address ;/*当前例程虚拟地址和物理地址一致，实际需要根据需要进行映射*/

            dcdp_config.dc_instance_p[index].fb_virtual = (uintptr)static_frame_buffer_address ;/*当前例程虚拟地址和物理地址一致，实际需要根据需要进行映射*/

            FDcDpV2GeneralCfgInitial(&dcdp_config, index);
        }
    }

    for (index = 0; index < FDP_INSTANCE_NUM; index ++)
    {
        if (FMediaChannelIsSelected(index))
        {
            FDcDpV2Initial(&dcdp_config, index, 640, 480);
            FMediaDisplayDemo(index);
        }
    }

    FMediaInterruptInit();
err:
    /* print message on example run result */
    if (FDP_SUCCESS == ret)
    {
        printf("%s@%d: Media poll example success !!! \r\n", __func__, __LINE__);
    }
    else
    {
        printf("%s@%d: Media poll example failed !!!, ret = %d \r\n", __func__, __LINE__, ret);
    }
    return ret;
}

void FMediaDeInit(u32 index)
{
    FDcDpV2DeInitialize(&dcdp_config, index);
}

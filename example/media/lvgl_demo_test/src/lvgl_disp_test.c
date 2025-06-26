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
 * FilePath: lvgl_disp_test.c
 * Created Date: 2023-06-07 09:19:18
 * Last Modified: 2023-10-31 16:45:42
 * Description:  This file is for test the lvgl demo
 *
 * Modify History:
 *   Ver      Who        Date               Changes
 * -----  ----------  --------  ---------------------------------
 *  1.0       Wangzq     2023/06/09         Modify the format and establish the version
 */
#include <string.h>
#include <stdio.h>
#include "strto.h"
#include "ftypes.h"
#include "fparameters.h"
#include "ferror_code.h"
#include "fassert.h"
#include "finterrupt.h"
#include "fcpu_info.h"

#include "fdc.h"
#include "fdp.h"
#include "fdcdp.h"
#include "fdp_hw.h"
#include "fdc_hw.h"
#include "fdcdp_crtc.h"
#include "fdcdp_reg.h"
#include "lv_port_disp.h"

#include "lvgl_disp_test.h"

typedef struct
{
    u32 bit_depth;
    u32 bpc;
    u32 color_depth;
    u32 clock_mode;
    u32 color_rep;
    u32 width;
    u32 height;
} FuserCfg;

static const FuserCfg user_cfg = {
    .bit_depth = 8,
    .bpc = 8,
    .color_depth = 32,
    .clock_mode = 1,
    .color_rep = 0,
    .width = 640,
    .height = 480
};
/************************** static definition ******************************/
static FDcDp dcdp_config;
static u8 static_frame_buffer_address[1920 * 1080 * 4] __attribute__((aligned(128))) = {0};/*Framebuffer 大小 (字节) = 屏幕宽度 (像素) × 屏幕高度 (像素) × 每像素位数 (bpp) / 8*/

static void FMediaHpdBreakCallback(void *args, u32 index);
static void FMediaHpdConnectCallback(void *args, u32 index);
static void FMediaAuxTimeoutCallback(void *args, u32 index);
static void FMediaAuxErrorCallback(void *args, u32 index);
static void FMediaIrqSet(FDcDp *instance);

/************************** Function Prototypes ******************************/
/**
 * @name: lv_hpd_detect
 * @msg:  to detect the hpd event
 * @return Null
 */
void lv_hpd_detect(void)
{
    FDcDp *instance = &dcdp_config;
    u32 ret;
    u32 index;

    for (index = 0; index < FDCDP_INSTANCE_NUM; index++)
    {
        if (instance->connect_flg[index] == 1)
        {
            FDcDpCfgInitialize(instance, index);
            ret = FDcDpInitial(instance, index, user_cfg.width, user_cfg.height);
            if (ret != FDP_SUCCESS)
            {
                printf("Hotplug failed\r\n");
            }
            instance->connect_flg[index] = 0;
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
    FDpChannelRegRead(addr, PHYTIUM_DP_INTERRUPT_STATUS); /*clear interrupt*/
    FDcDpHotPlug(instance, index, FDCDP_DISCONNCET_TO_CONNECT);
    instance->connect_flg[index] = 1;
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
    FDpChannelRegRead(addr, PHYTIUM_DP_INTERRUPT_STATUS); /*clear interrupt*/
    FDcDpHotPlug(instance, index, FDCDP_CONNECT_TO_DISCONNCET);
    instance->connect_flg[index] = 0;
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
    FDpChannelRegRead(addr, PHYTIUM_DP_INTERRUPT_STATUS); /*clear interrupt*/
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
    FDpChannelRegRead(addr, PHYTIUM_DP_INTERRUPT_STATUS); /*clear interrupt*/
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
    FDpChannelRegRead(addr, PHYTIUM_DP_INTERRUPT_STATUS); /*clear interrupt*/
    printf("Dp:%d aux reply recieved\r\n", index);
}

/**
 * @name: FMediaCtrlProbe
 * @msg:  init the media control
 * @return ret,FMEDIA_DP_SUCCESS means success
 */
FError FMediaCtrlProbe(void)
{
    FError ret = FT_SUCCESS;
    u32 index;

    for (index = 0; index < FDCDP_INSTANCE_NUM; index ++)
    {
        FDcDpCfgInitialize(&dcdp_config, index);
        dcdp_config.dc_instance_p[index].config = *FDcLookupConfig(index);
        dcdp_config.dp_instance_p[index].config = *FDpLookupConfig(index);
    }
    return ret;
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
    InterruptSetTargetCpus(instance->dp_instance_p[0].config.irq_num, cpu_id);/*the dc0 and dc1 have the same num of irq_num*/

    FDcDpRegisterHandler(instance, FDCDP_HPD_IRQ_CONNECTED, FMediaHpdConnectCallback, (void *)instance);
    FDcDpRegisterHandler(instance, FDCDP_HPD_IRQ_DISCONNECTED, FMediaHpdBreakCallback, (void *)instance);
    FDcDpRegisterHandler(instance, FDCDP_AUX_REPLY_TIMEOUT, FMediaAuxTimeoutCallback, (void *)instance);
    FDcDpRegisterHandler(instance, FDCDP_AUX_REPLY_ERROR, FMediaAuxErrorCallback, (void *)instance);

    InterruptSetPriority(instance->dp_instance_p[0].config.irq_num, 0);/*the dp0 and dp1 have the same irq_num*/
    InterruptInstall(instance->dp_instance_p[0].config.irq_num, FDcDpInterruptHandler, instance, "media");
    InterruptUmask(instance->dp_instance_p[0].config.irq_num);
}

/**
 * @name: FDcDpIrqAllEnable
 * @msg:  enable the irq
 * @param  {FDcDp} *instance is the instance of dcdp
 * @return Null
 */
static void FDcDpIrqAllEnable(FDcDp *instance)
{
    int index = 0;
    FDcDpIntrEventType event_type = FDCDP_HPD_IRQ_CONNECTED;
    for (index = 0; index < FDCDP_INSTANCE_NUM; index++)
    {
        for (event_type = 0; event_type < FDCDP_INTR_MAX_NUM; event_type++)
        {
            FDcDpIrqEnable(instance, index, event_type);
        }
    }
}

/**
 * @name: FMediaInterrupInit
 * @msg:  test the irq
 * @param  {FDcDp} *instance is the instance of dcdp
 * @return Null
 */
void FMediaInterruptInit(void)
{
    /* set media irq handler */
    FMediaIrqSet(&dcdp_config);
    FDcDpIrqAllEnable(&dcdp_config);
}

/**
 * @name: FMediaInterruptDeinit
 * @msg:  disable the irq
 * @return Null
 */
void FMediaInterruptDeinit(void)
{
    /* interrupt deinit,dp0 and dp1 have the same irq_num */
    InterruptMask(dcdp_config.dp_instance_p[0].config.irq_num);
}

/**
 * @name: FMediaChannelDeinit
 * @msg:  deinit the dc
 * @param {u32} id is the channel_num of dc
 * @return Null
 */
FError FMediaChannelDeinit(u32 id)
{
    FError ret;
    ret =  FDcDpDeInitialize(&dcdp_config, id);
    return ret;
}


/**
 * @name: FMediaDispInit
 * @msg:  init the media
 * @param {u32} channel_num is the channel of dc
 * @param {u32} width is the width of sync
 * @param {u32} height is the height of sync
 * @param {u32} multi_mode is the multi_mode of sync
 * @return ret,FMEDIA_DP_SUCCESS means success
 */
FError FMediaDispInit(void)
{
    FError ret = FDP_SUCCESS;
    u32 index;
    u32 start_index;
    u32 end_index;

    ret = FMediaCtrlProbe();
    if (ret != FDP_SUCCESS)
    {
        printf("FMediaCtrlProbe probe error!\n");
        return ret;
    }
    /*设置用户参数*/
    u32 channel = 2;/* 0 or 1 or 2*/
    if (channel == FDCDP_INSTANCE_NUM)
    {
        start_index = 0;
        end_index = FDCDP_INSTANCE_NUM;
    }
    else
    {
        start_index = channel;
        end_index = channel + 1;
    }
    for (index = start_index; index < end_index; index ++)
    {
        dcdp_config.dp_instance_p[index].trans_config.bit_depth = user_cfg.bit_depth;

        dcdp_config.dc_instance_p[index].crtc.bpc = user_cfg.bpc;

        dcdp_config.dc_instance_p[index].color_depth = user_cfg.color_depth;

        dcdp_config.dp_instance_p[index].trans_config.clock_mode = user_cfg.clock_mode;

        dcdp_config.dp_instance_p[index].trans_config.color_rep_format = user_cfg.color_rep;

        dcdp_config.dc_instance_p[index].channel = index;

        dcdp_config.dc_instance_p[index].fb_addr = (uintptr)static_frame_buffer_address ;/*当前例程虚拟地址和物理地址一致，实际需要根据需要进行映射*/

        dcdp_config.dc_instance_p[index].fb_virtual = (uintptr)static_frame_buffer_address ;/*当前例程虚拟地址和物理地址一致，实际需要根据需要进行映射*/

        FDcDpGeneralCfgInitial(&dcdp_config, index);
    }

    for (index = start_index; index < end_index; index ++)
    {
        ret = FDcDpInitial(&dcdp_config, index, 640, 480);
    }
    if((dcdp_config.is_initialized[0]) | (dcdp_config.is_initialized[1]))
    {
        return FDP_SUCCESS;
    }
    else
    {
        return FDP_FAILED;
    }

    FMediaInterruptInit();
    return ret;
}

FError FMediaLvConfig(void)
{
    FError ret = FDP_SUCCESS;
    u32 index;
    FMediaLvgldispInit();
    for (index = 0; index < FDCDP_INSTANCE_NUM; index ++)
    {
        FMediaDispFramebuffer(&dcdp_config);
    }
    return ret;
}

void FMediaLvInit(void)
{
    lv_init();
    return;
}





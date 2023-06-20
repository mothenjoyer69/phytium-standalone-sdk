/*
 * Copyright : (C) 2023 Phytium Information Technology, Inc.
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
 * FilePath: lv_disp_test.c
 * Created Date: 2023-06-07 09:19:18
 * Last Modified: 2023-06-13 09:47:02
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

#include "fdcdp.h"
#include "fdc.h"
#include "fdp_hw.h"
#include "fdc_hw.h"
#include "fdc_common_hw.h"
#include "fdcdp_multi_display.h"
#include "lv_port_disp.h"
#include "lv_disp_test.h"

static void FMediaHpdBreakCallback(void *args, u32 index);
static void FMediaHpdConnectCallback(void *args, u32 index);
static void FMediaAuxTimeoutCallback(void *args, u32 index);
static void FMediaAuxErrorCallback(void *args, u32 index);
static void FMediaIrqSet(FDcDp *instance_p);


static FDcDp dcdp_config;
static InputParm input_config;
static disp_parm *disp_config;
/************************** Function Prototypes ******************************/
/**
 * @name: lv_hpd_detect
 * @msg:  to detect the hpd event
 * @return Null
 */
void lv_hpd_detect(void)
{
    FDcDp *instance_p = &dcdp_config;
    u32 ret;
    u32 index;
    u32 mode_id;

    for (index = 0; index < FDCDP_INSTANCE_NUM; index++)
    {
        if (instance_p->connect_flg[index] == 1)
        {
            /*HPD检测，当连接时，先确认是否已经连接过，link rate 不为0，则表示连接过，则不作处理，否则重新初始化*/
            if (FDpChannelRegRead(instance_p->dp_instance_p[index].config.dp_channe_base_addr, FDPTX_LINK_BW_SET) != 0)
            {
                printf("Dp:%d have been setted, do not need reconnected.\r\n", index);
            }
            else
            {
                mode_id = FDcResToModeNum(input_config.width, input_config.height);
                ret = FDcDpInitial(instance_p, index, input_config.width, input_config.height, input_config.color_depth, input_config.multi_mode);
                FMediaDispFramebuffer(disp_config);
                if (ret != FMEDIA_DP_SUCCESS)
                {
                    printf("Initial failed\r\n");
                }
            }
            instance_p->connect_flg[index] = 0;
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
    FDcDp *instance_p = (FDcDp *)args;
    FDpChannelRegRead(instance_p->dp_instance_p[index].config.dp_channe_base_addr, FDP_TX_INTERRUPT); /*clear interrupt*/
    FDcDpHotPlug(instance_p, index, FDCDP_DISCONNCET_TO_CONNECT);
    instance_p->connect_flg[index] = 1;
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
    FDcDp *instance_p = (FDcDp *)args;
    FDpChannelRegRead(instance_p->dp_instance_p[index].config.dp_channe_base_addr, FDP_TX_INTERRUPT); /*clear interrupt*/
    FDcDpHotPlug(instance_p, index, FDCDP_CONNECT_TO_DISCONNCET);
    instance_p->connect_flg[index] = 0;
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
    FDcDp *instance_p = (FDcDp *)args;
    FDpChannelRegRead(instance_p->dp_instance_p[index].config.dp_channe_base_addr, FDP_TX_INTERRUPT); /*clear interrupt*/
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
    FDcDp *instance_p = (FDcDp *)args;
    FDpChannelRegRead(instance_p->dp_instance_p[index].config.dp_channe_base_addr, FDP_TX_INTERRUPT); /*clear interrupt*/
    printf("Dp:%d aux connect error\r\n", index);
}

/**
 * @name: FMediaAuxRecievedCallback
 * @msg:  the aux replay intr
 * @param  {void} *args is the instance of dcdp
 * @param  {u32} index is the channel
 * @return Null
 */
static void FMediaAuxRecievedCallback(void *args, u32 index)
{
    FASSERT(args != NULL);
    FDcDp *instance_p = (FDcDp *)args;
    FDpChannelRegRead(instance_p->dp_instance_p[index].config.dp_channe_base_addr, FDP_TX_INTERRUPT); /*clear interrupt*/
    printf("Dp:%d aux reply recieved\r\n", index);
}

/**
 * @name: FMediaCtrlProbe
 * @msg:  init the media control
 * @return ret,FMEDIA_DP_SUCCESS means success
 */
FError FMediaCtrlProbe(void)
{
    u32 mode_id;
    FError ret;
    FDcDpCfgInitialize(&dcdp_config);
    ret = FDcDpGetDefaultConfig(&dcdp_config);
    if (ret != FMEDIA_DP_SUCCESS)
    {
        printf("Get default failed\r\n");
        return FMEDIA_DEFAULT_PARAM_ERR;
    }
    return ret;
}

/**
 * @name: FMediaIrqSet
 * @msg:  set the irq event and instance
 * @param {FDcDp} *instance_p is the instance of dcdp
 * @return Null
 */
static void FMediaIrqSet(FDcDp *instance_p)
{
    FASSERT(instance_p != NULL);

    u32 cpu_id;
    u32 index;
    FMediaIntrConfig intr_config;
    memset(&intr_config, 0, sizeof(intr_config));
    GetCpuId(&cpu_id);
    InterruptSetTargetCpus(instance_p->dp_instance_p[0].config.irq_num, cpu_id);/*the dc0 and dc1 have the same num of irq_num*/

    FDcDpRegisterHandler(instance_p, FDCDP_HPD_IRQ_CONNECTED, FMediaHpdConnectCallback, (void *)instance_p);
    FDcDpRegisterHandler(instance_p, FDCDP_HPD_IRQ_DISCONNECTED, FMediaHpdBreakCallback, (void *)instance_p);
    FDcDpRegisterHandler(instance_p, FDCDP_AUX_REPLY_TIMEOUT, FMediaAuxTimeoutCallback, (void *)instance_p);
    FDcDpRegisterHandler(instance_p, FDCDP_AUX_REPLY_ERROR, FMediaAuxErrorCallback, (void *)instance_p);

    InterruptSetPriority(instance_p->dp_instance_p[0].config.irq_num, 0);/*the dp0 and dp1 have the same irq_num*/
    InterruptInstall(instance_p->dp_instance_p[0].config.irq_num, FDcDpInterruptHandler, instance_p, "media");
    InterruptUmask(instance_p->dp_instance_p[0].config.irq_num);
}

/**
 * @name: FDcDpIrqAllEnable
 * @msg:  enable the irq
 * @param  {FDcDp} *instance_p is the instance of dcdp
 * @return Null
 */
static void FDcDpIrqAllEnable(FDcDp *instance_p)
{
    int index = 0;
    FDcDpIntrEventType event_type = FDCDP_HPD_IRQ_CONNECTED;
    for (index = 0; index < FDCDP_INSTANCE_NUM; index++)
    {
        for (event_type = 0; event_type < FDCDP_INSTANCE_NUM; event_type++)
        {
            FDcDpIrqEnable(instance_p, index, event_type);
        }
    }
}

/**
 * @name: FMediaInterrupInit
 * @msg:  test the irq
 * @param  {FDcDp} *instance_p is the instance of dcdp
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
 * @name: FMediaDebug
 * @msg:  debug the dc
 * @param {u32} id is the channel_num of dc
 * @return Null
 */
void FMediaDebug(u32 id)
{
    u32 index;
    if (id == FDCDP_INSTANCE_NUM)
    {
        for (index = 0; index < FDCDP_INSTANCE_NUM; index ++)
        {
            FDcDump(dcdp_config.dc_instance_p[index].config.dcch_baseaddr);
            FDpDump(dcdp_config.dp_instance_p[index].config.dp_channe_base_addr);
        }
    }
    else
    {
        FDcDump(dcdp_config.dc_instance_p[id].config.dcch_baseaddr);
        FDpDump(dcdp_config.dp_instance_p[id].config.dp_channe_base_addr);
    }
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
FError FMediaDispInit(u32 channel, u32 width, u32 height, u32 multi_mode, u32 color_depth, u32 refresh_rate)
{
    u32 mode_id;
    FError ret;
    u32 index ;
    u32 start_index;
    u32 end_index;

    mode_id = FDcResToModeNum(width, height);

    ret = FDcDpSetBasicParam(&dcdp_config, width, height, color_depth, refresh_rate);
    if (ret != FMEDIA_DP_SUCCESS)
    {
        printf("Set basic parameters failed\r\n");
        return FMEDIA_DEFAULT_PARAM_ERR;
    }

    ret = FDcDpInitial(&dcdp_config, channel, width, height, color_depth, multi_mode);
    if (ret != FMEDIA_DP_SUCCESS)
    {
        printf("FDcDpInitial failed\r\n ");
        return ret;
    }
    FMediaIrqSet(&dcdp_config);

    /*save the parm for detect or other function*/
    input_config.channel = channel;
    input_config.width = width;
    input_config.height = height;
    input_config.multi_mode = multi_mode;
    input_config.color_depth = color_depth;
    input_config.refresh_rate = refresh_rate;

    return ret;
}

FError FMediaLvConfig(void)
{
    FError ret = FMEDIA_DP_SUCCESS;
    disp_config = FDcDpMultiDisplayFrameBufferSet(input_config.channel, input_config.width, input_config.height, input_config.color_depth, input_config.multi_mode);
    FMediaLvgldispInit(disp_config);

    return ret;
}

void FMediaLvInit(void)
{
    lv_init();
    return;
}





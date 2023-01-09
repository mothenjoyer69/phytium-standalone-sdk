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
 * FilePath: media_test_example.c
 * Date: 2022-12-06 16:05:49
 * LastEditTime: 2022-12-06 16:05:49
 * Description:  This file is for lighting up the screen  and providing a example
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 *  V1.0  Wangzq     2022-12-20  Modify the format and establish the version
 * ----- ------     --------    --------------------------------------
 */

#include "fpinctrl.h"
#include "finterrupt.h"
#include "fcpu_info.h"
#include "fparameters.h"
#include "fdebug.h"
#include <string.h>
#include "fsleep.h"
#include "fassert.h"
#include "fdcdp.h"
#include "fdp_hw.h"
#include "fdcdp_param.h"
#include "media_test_example.h"

FDcDp dcdp_config;
FDcConfig dc_config;
FDpConfig dp_config;

u32 static_channel;
u32 static_mode;

/************************** Function Prototypes ******************************/
static void FMediaIrqEventCallBack(void *args, FDCDP_CALL_BACK_EVENT event)
{
    u32 index;
    extern u32 static_channel;
    extern u32 static_mode;
    FDpChannelRegRead(FDP0_CHANNEL_BASE_OFFSET, FDP_TX_INTERRUPT); /*clear interrupt*/
    switch (event)
    {
        case FDCDP_HPD_IRQ_CONNECTED:
            printf("Dp connect\r\n");
            if (dcdp_config.connect_flg == 0)
            {
                dcdp_config.connect_changed_flg = 1;
            }
            dcdp_config.connect_flg = 1;
            break;
        case FDCDP_HPD_IRQ_DISCONNECTED:
            dcdp_config.connect_flg = 0;
            printf("Dp disconnect\r\n");
            break;
        case FDCDP_AUX_REPLY_ERROR:
            printf("Hpd is on ,but can not receive from aux\r\n");
            break;
        case FDCDP_AUX_REPLY_TIMEOUT:
            printf("Hpd is on ,receive from aux timeout\r\n");
            break;
        default:
            break;
    }
}

/**
 * @name: FDcDpInterruptInit
 * @msg:  init the intr
 * @param {FDcDp} *instance_p is struct of dcdp
 * @return Null
 */
static void FDcDpInterruptInit(FDcDp *instance_p)
{
    FASSERT(instance_p != NULL);
    u32 cpu_id;
    FDpPrivateParams *FDpParams = &instance_p->dp_instance_p;
    /*read update,enable the Hpd interrupt register*/
    u32 vall = FDpChannelRegRead(FDpParams->config.dp_channe_base_addr, FDP_TX_INTERRUPT_MASK);
    vall &= 0xfffffffc;
    FDpChannelRegWrite(FDpParams->config.dp_channe_base_addr, FDP_TX_INTERRUPT_MASK, vall);

    GetCpuId(&cpu_id);
    InterruptSetTargetCpus(FDpParams->config.irq_num, cpu_id);
    FDcDpRegisterHandler(&instance_p, FMediaIrqEventCallBack, NULL);
    InterruptSetPriority(FDpParams->config.irq_num, 0);
    InterruptInstall(FDpParams->config.irq_num, FDcDpInterruptHandler, &instance_p, "fmedia");
    InterruptUmask(FDpParams->config.irq_num);
}

/**
 * @name: FMediaDisplayTest
 * @msg:  test the media
 * @param {u32} channel_num is the channel of dc
 * @param {u32} mode_id is the mode of sync
 * @return Null
 */
FError FMediaDisplayTest(u32 channel_num, u32 mode_id)
{
    FASSERT(channel_num < FDCDP_PATH_NUM);
    FASSERT(mode_id < DP_GOP_MAX_MODENUM);
    u32 ret;
    extern u32 static_channel;
    extern u32 static_mode;
    static_channel = channel_num;/*to detect the Hpd status*/
    static_mode = mode_id;
    memset(&dcdp_config, 0, sizeof(dcdp_config));
    // initialize dcdp
    TimerInit();
    ret = FDcDpGetDefaultConfig(&dcdp_config, channel_num);
    if (ret != FMEDIA_DP_SUCCESS)
    {
        printf("Get default failed\r\n");
        return FMEDIA_DEFAULT_PARAM_ERR;
    }
    ret = FDcDpSetBasicParam(&dcdp_config, channel_num, mode_id);
    if (ret != FMEDIA_DP_SUCCESS)
    {
        printf("Set basic parameters failed\r\n");
        return FMEDIA_DEFAULT_PARAM_ERR;
    }
    FDcDpInterruptInit(&dcdp_config);
    TimerEnable();
    ret = FDcDpInitial(&dcdp_config, channel_num, mode_id);
    if (ret != FMEDIA_DP_SUCCESS)
    {
        printf("DcDp initial failed");
    }
    return ret;
}

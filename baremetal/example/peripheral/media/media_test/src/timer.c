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
 * FilePath: timer.c
 * Date: 2022-04-11 15:01:13
 * LastEditTime: 2022-04-11 15:01:13
 * Description:  This file is for provide the timer for test
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 *  1.0  Wangzq     2022/12/20   Modify the format and establish the version
 */

#include "fgeneric_timer.h"
#include "finterrupt.h"
#include "ftypes.h"
#include "fparameters.h"
#include "fdp_hw.h"
#include "fdcdp.h"
#include "fdebug.h"
#include "fdcdp_param.h"

#ifdef __aarch64__
    volatile u64 timer_hz = 1000;
#else
    volatile u32 timer_hz = 1000;
#endif

extern FDcDp dcdp_config;
extern FDcConfig dc_config;
extern FDpConfig dp_config;

extern u32 static_channel;
extern u32 static_mode;

/************************** Function Prototypes ******************************/
static void FMediaHpdDetect(void)
{
    FDcDp *instance_p = &dcdp_config;
    u32 ret;
    if (dcdp_config.connect_flg == 1)
    {
        /*HPD检测，当连接时，先确认是否已经连接过，link rate 不为0，则表示连接过，则不作处理，否则重新初始化*/
        if (FDpChannelRegRead(instance_p->dp_instance_p->config.dp_channe_base_addr, FDPTX_LINK_BW_SET) != 0)
        {
            printf("Dp have been setted, do not need reconnected\r\n");
        }
        else
        {
            printf("connected\r\n");
            ret = FDcDpGetDefaultConfig(&dcdp_config, static_channel);
            if (ret != FMEDIA_DP_SUCCESS)
            {
                printf("Get default failed\r\n");
            }
            ret = FDcDpSetBasicParam(&dcdp_config, static_channel, static_mode);
            if (ret != FMEDIA_DP_SUCCESS)
            {
                printf("Set basic parameters failed\r\n");
            }
            ret = FDcDpInitial(&dcdp_config, static_channel, static_mode);
            if (ret != FMEDIA_DP_SUCCESS)
            {
                printf("Initial failed\r\n");
            }
        }
        dcdp_config.connect_flg = 0;
    }
}

static void GenericTimerIrq(s32 vector, void *param)
{
    FMediaHpdDetect();
    GenericTimerCompare(GenericTimerFrequecy() * 5000000);
}

static void TimerSetup(void)
{
    u32 cntFrq;

    /* disable timer and get system frequency */
    GenericTimerStop();
    cntFrq = GenericTimerFrequecy();

    /* set tick rate */
    GenericTimerCompare(cntFrq * 5000000);
    GenericTimerInterruptEnable();
}

static void TimerSetupInterrupts(void)
{
    /* set generic timer intrrupt */
    InterruptSetPriority(GENERIC_TIMER_NS_IRQ_NUM, 0);

    /* install tick handler */
    InterruptInstall(GENERIC_TIMER_NS_IRQ_NUM, GenericTimerIrq,
                     (void *)timer_hz, "GenericTimerTick");
}

void TimerInit(void)
{
    TimerSetup();
    TimerSetupInterrupts();
}

void TimerEnable(void)
{
    /* enable intrrupt */
    InterruptUmask(GENERIC_TIMER_NS_IRQ_NUM);
    GenericTimerStart();
}

void TimerDisable(void)
{
    /* enable intrrupt */
    InterruptMask(GENERIC_TIMER_NS_IRQ_NUM);
    GenericTimerStop();
}

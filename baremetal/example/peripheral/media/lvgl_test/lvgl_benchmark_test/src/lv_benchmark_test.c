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
 * FilePath: lv_benchmark_test.c
 * Date: 2022-12-06 16:05:49
 * LastEditTime: 2023-02-20 16:05:49
 * Description:  This file is for testing the lvgl benchmark and providing a example
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 *  1.0  Wangzq     2022/12/20    Modify the format and establish the version
 *  1.1  Wangzq     2023/02/20     Add the multi-display config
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
#include "lv_demo_benchmark.h"
#include "lv_benchmark_test.h"
#include "fdp_hw.h"
#include "fdcdp_param.h"

extern void disp_enable_update(void);
extern void disp_disable_update(void);

static u32 task_flag = 0;
static FDcDp dcdp_config;

static void FMediaHpdBreakCallback(void *args, u32 index);
static void FMediaHpdConnectCallback(void *args, u32 index);
static void FMediaAuxTimeoutCallback(void *args, u32 index);
static void FMediaAuxErrorCallback(void *args, u32 index);
static void FMediaIrqSet(FDcDp *instance_p);
/************************** Function Prototypes ******************************/
static void on_benchmark_finished(void)
{
    disp_enable_update();
    printf("task is over \r\n");
    task_flag = 1;

}

/**
 * @name: lv_hpd_detect
 * @msg:  to detect the hpd event
 * @return Null
 */
void lv_hpd_detect(void)
{
    InputParm *input_config = InputParaReturn();
    FDcDp *instance_p = &dcdp_config;
    u32 ret;
    u32 index;

    for (index = 0; index < FDCDP_PATH_NUM; index++)
    {
        if (instance_p->connect_flg[index] == 1)
        {
            /*HPD检测，当连接时，先确认是否已经连接过，link rate 不为0，则表示连接过，则不作处理，否则重新初始化*/
            if (FDpChannelRegRead(instance_p->dp_instance_p[index].config.dp_channe_base_addr, FDPTX_LINK_BW_SET) != 0)
            {
                printf("Dp：%d have been setted, do not need reconnected.\r\n", index);
                instance_p->connect_flg[index] = 0;
            }
            else
            {
                printf("DP :%   connected.\r\n", index);
                ret = FDcDpGetDefaultConfig(instance_p, index);
                if (ret != FMEDIA_DP_SUCCESS)
                {
                    printf("Get default failed.\r\n");
                }
                ret = FDcDpSetBasicParam(instance_p, index, input_config->multi_mode);
                if (ret != FMEDIA_DP_SUCCESS)
                {
                    printf("Set basic parameters failed.\r\n");
                }
                ret = FDcDpInitial(instance_p, index, input_config->pixel_mode, input_config->multi_mode);
                if (ret != FMEDIA_DP_SUCCESS)
                {
                    printf("Initial failed.\r\n");
                }
            }
            instance_p->connect_flg[index] = 0;
        }

    }

}

/**
 * @name: benchmark
 * @msg:  the benchmark demo of lvgl
 * @return Null
 */
void benchmark(void)
{
    TimerInit();
    lv_init();
    lv_port_disp_init();

    disp_disable_update();
    lv_demo_benchmark_set_finished_cb(&on_benchmark_finished);
    lv_demo_benchmark_set_max_speed(true);

    lv_demo_benchmark();

    TimerEnable();

    disp_enable_update();

    while (task_flag == 0)
    {
        lv_timer_handler(); //! run lv task at the max speed

        lv_hpd_detect();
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
    if (instance_p->connect_flg[index] == 0)
    {
        instance_p->connect_changed_flg[index] = 1;
    }
    instance_p->connect_flg[index] = 1;

    printf("Dp:%d connect\r\n", index);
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

    dcdp_config.connect_flg[index] = 0;
    printf("Dp:%d disconnect\r\n", index);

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

    intr_config.type = FDCDP_HPD_IRQ_CONNECTED;
    intr_config.handler = FMediaHpdConnectCallback;/*hpd connect event*/
    intr_config.param = (void *)instance_p;
    FDcDpRegisterHandler(instance_p, &intr_config);
    FDcDpIrqEnable(instance_p, intr_config.type);

    intr_config.type = FDCDP_HPD_IRQ_DISCONNECTED;
    intr_config.handler = FMediaHpdBreakCallback;/*hpd disconnect event*/
    intr_config.param = (void *)instance_p;
    FDcDpRegisterHandler(instance_p, &intr_config);
    FDcDpIrqEnable(instance_p, intr_config.type);

    intr_config.type = FDCDP_AUX_REPLY_TIMEOUT;
    intr_config.handler = FMediaAuxTimeoutCallback;/*aux reply timeout event*/
    intr_config.param = (void *)instance_p;
    FDcDpRegisterHandler(instance_p, &intr_config);
    FDcDpIrqEnable(instance_p, intr_config.type);

    intr_config.type = FDCDP_AUX_REPLY_ERROR;
    intr_config.handler = FMediaAuxErrorCallback;/*aux reply error event*/
    intr_config.param = (void *)instance_p;
    FDcDpRegisterHandler(instance_p, &intr_config);
    FDcDpIrqEnable(instance_p, intr_config.type);

    InterruptSetPriority(instance_p->dp_instance_p[0].config.irq_num, 0);/*the dp0 and dp1 have the same irq_num*/
    InterruptInstall(instance_p->dp_instance_p[0].config.irq_num, FDcDpInterruptHandler, instance_p, "media");
    InterruptUmask(instance_p->dp_instance_p[0].config.irq_num);
}

/**
 * @name: FMediaInterrupInit
 * @msg:  test the irq
 * @param  {FDcDp} *instance_p is the instance of dcdp
 * @return Null
 */
static void FMediaInterrupInit(FDcDp *instance_p)
{
    /* set can irq handler */
    FMediaIrqSet(instance_p);

}

/**
 * @name: FMediaInterruptDeinit
 * @msg:  disable the irq
 * @return Null
 */
static void FMediaInterruptDeinit(void)
{
    /* interrupt deinit,dp0 and dp1 have the same irq_num */
    InterruptMask(dcdp_config.dp_instance_p[0].config.irq_num);
}

/**
 * @name: FMediaDisplayTest
 * @msg:  test the media
 * @param {u32} channel_num is the channel of dc
 * @param {u32} mode_id is the mode of sync
 * @return Null
 */
FError FMediaDisplayTest(u32 channel_num, u32 mode_id, u32 multimode)
{
    FASSERT(mode_id < DP_GOP_MAX_MODENUM);

    FError ret;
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

    FDcDpInitial(&dcdp_config, channel_num, mode_id, multimode);
    FMediaInterrupInit(&dcdp_config);

    return ret;
}
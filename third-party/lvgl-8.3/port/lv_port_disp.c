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
 * FilePath: lv_port_disp.c
 * Date: 2023-02-05 18:27:47
 * LastEditTime: 2023-02-10 11:02:47
 * Description:  This file is for providing the port of lvgl config and display
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------  -------- --------------------------------------
 *  1.0  Wangzq     2023/02/10  Modify the format and establish the version
 */

/**
 * @file lv_port_disp.c
 *
 */

/*Copy this file as "lv_port_disp.c" and set this value to "1" to enable content*/
#if 1

/*********************
 *      INCLUDES
 *********************/
#include <stdio.h>
#include <stdbool.h>
#include "ftypes.h"
#include "fparameters.h"
#include "ferror_code.h"
#include "fassert.h"
#include "finterrupt.h"
#include "fcpu_info.h"

#include "lv_port_disp.h"
#include "lv_conf.h"
#include "../lvgl.h"

#include "fdcdp.h"
#include "fdc.h"
#include "fdp_hw.h"
#include "fdc_hw.h"
#include "fdc_common_hw.h"
#include "fdcdp_multi_display.h"


#if LV_USE_DEMO_BENCHMARK
    #include "../benchmark/lv_demo_benchmark.h"

#endif

#if LV_USE_DEMO_STRESS
    #include "../stress/lv_demo_stress.h"
#endif

#if LV_USE_DEMO_WIDGETS
    #include "../widgets/lv_demo_widgets.h"
#endif

/*********************
 *      DEFINES
 *********************/

static void FMediaHpdBreakCallback(void *args, u32 index);
static void FMediaHpdConnectCallback(void *args, u32 index);
static void FMediaAuxTimeoutCallback(void *args, u32 index);
static void FMediaAuxErrorCallback(void *args, u32 index);
static void FMediaIrqSet(FDcDp *instance_p);

static FDcDp dcdp_config;

#define LV_HOR_RES_MAX (640) /* default value 320 */
#define LV_VER_RES_MAX (480) /* default value 240*/

static void FMediaDispFlush(lv_disp_drv_t *disp_drv, const lv_area_t *area, lv_color_t *color_p);

/************************** Function Prototypes ******************************/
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
    u32 mode_id;
    for (index = 0; index < FDCDP_PATH_NUM; index++)
    {
        if (instance_p->connect_flg[index] == 1)
        {
            /*the hpd detected, if the link_rate is 0,reconnect, others do nothing*/
            if (FDpChannelRegRead(instance_p->dp_instance_p[index].config.dp_channe_base_addr, FDPTX_LINK_BW_SET) != 0)
            {
                printf("Dp:%d have been setted, do not need reconnected.\r\n", index);
            }
            else
            {
                mode_id = FDcResToModeNum(input_config->width, input_config->height);
                FDcDpSetBasicParam(instance_p, mode_id, input_config->color_depth, input_config->refresh_rate);
                ret = FDcDpInitial(instance_p, index, mode_id, input_config->multi_mode);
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
    mode_id = FDcResToModeNum(width, height);
    ret = FDcDpSetBasicParam(&dcdp_config, mode_id, color_depth, refresh_rate);
    if (ret != FMEDIA_DP_SUCCESS)
    {
        printf("Set basic parameters failed\r\n");
        return FMEDIA_DEFAULT_PARAM_ERR;
    }
    ret = FDcDpInitial(&dcdp_config, channel, mode_id, multi_mode);
    if (ret != FMEDIA_DP_SUCCESS)
    {
        printf("FDcDpInitial failed\r\n ");
        return ret;
    }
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
    FDcDpDeInitialize(&dcdp_config, id);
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
 * @name: FMediaPortInit
 * @msg:  init the lv config and set the instance
 * @return null
 */
void FMediaPortInit(void)
{
    static lv_disp_draw_buf_t draw_buf_dsc_1;
    static lv_color_t buf_1[LV_HOR_RES_MAX * 10];                             /*A buffer for 10 rows*/
    lv_disp_draw_buf_init(&draw_buf_dsc_1, buf_1, NULL, LV_HOR_RES_MAX * 10); /*Initialize the display buffer*/

    static lv_disp_drv_t disp_drv; /*Descriptor of a display driver*/
    lv_disp_drv_init(&disp_drv);   /*Basic initialization*/

    /*Set the resolution of the display*/
    disp_drv.hor_res = LV_HOR_RES_MAX;
    disp_drv.ver_res = LV_VER_RES_MAX;

    /*Used to copy the buffer's content to the display*/
    disp_drv.flush_cb = FMediaDispFlush;
    /*Set a display buffer*/
    disp_drv.draw_buf = &draw_buf_dsc_1;

    /*Finally register the driver*/
    lv_disp_drv_register(&disp_drv);
    return;
}

volatile bool disp_flush_enabled = true;

/**
 * @name: disp_enable_update
 * @msg:  Enable updating the screen (the flushing process) when FMediaDispFlush() is called by LVGL
 * @return null
 */
void disp_enable_update(void)
{
    disp_flush_enabled = true;
}

/**
 * @name: disp_disable_update
 * @msg:  Disable updating the screen (the flushing process) when FMediaDispFlush() is called by LVGL
 * @return null
 */
void disp_disable_update(void)
{
    disp_flush_enabled = false;
}

/**
 * @name: FMediaDispFlush
 * @msg:  flush the framebuffer
 * @param {lv_disp_drv_t *} disp_drv is the Display Driver structure to be registered by HAL
 * @param {const lv_area_t *} area is the specific area on the display you want to flush
 * @param {lv_color_t *} color_p is the image pixel of
 * @return null
 */
static void FMediaDispFlush(lv_disp_drv_t *disp_drv, const lv_area_t *area, lv_color_t *color_p)
{
    long int location = 0;
    u32 mode ;
    if (disp_flush_enabled)
    {
        lv_color_int_t *rtt_fbp = (lv_color_int_t *)dcdp_config.fb_config[0];/*the framebuffer of dc 0*/
        lv_color_int_t *rtt_fbp1 = (lv_color_int_t *)dcdp_config.fb_config[1];/*the framebuffer of dc 1*/
        mode = dcdp_config.dc_instance_p[0].multi_mode;
        int32_t x;
        int32_t y;
        if (mode == 0)
        {
            for (y = area->y1; y <= area->y2; y++)
            {
                for (x = area->x1; x <= area->x2; x++)
                {
                    location = (x) + (y) * LV_HOR_RES_MAX;
                    rtt_fbp[location] = color_p->full;
                    color_p++;
                }
            }
        }
        else if (mode == 1)
        {
            for (y = area->y1; y <= area->y2; y++)
            {
                for (x = area->x1; x <= (area->x2); x++)
                {
                    if (x < area->x2 / 2)
                    {
                        location = (x) + (y) * (LV_HOR_RES_MAX);
                        rtt_fbp[(location) * 2] = (color_p->full);
                        rtt_fbp[(location) * 2 + 1] = (color_p->full);
                    }
                    else
                    {
                        location = (x) + (y) * (LV_HOR_RES_MAX);
                        rtt_fbp1[(location - area->x2 / 2) * 2 ] = (color_p->full);
                        rtt_fbp1[(location - area->x2 / 2) * 2 + 1 ] = (color_p->full);
                    }
                    color_p++;
                }
            }
        }
        else
        {
            for (y = area->y1; y <= area->y2; y++)
            {
                for (x = area->x1; x <= (area->x2); x++)
                {
                    if (y < LV_VER_RES_MAX / 2)
                    {
                        location = (x) + (y) * (LV_HOR_RES_MAX) * 2;
                        rtt_fbp[location] = (color_p->full);
                        rtt_fbp[(location) + LV_HOR_RES_MAX] = (color_p->full);
                    }
                    else
                    {
                        location = (x) + (y - LV_VER_RES_MAX / 2) * (LV_HOR_RES_MAX) * 2  ;
                        rtt_fbp1[(location)  ] = (color_p->full);
                        rtt_fbp1[(location)  + LV_HOR_RES_MAX] = (color_p->full);
                    }
                    color_p++;
                }
            }
        }
    }
    lv_disp_flush_ready(disp_drv);
}

#endif

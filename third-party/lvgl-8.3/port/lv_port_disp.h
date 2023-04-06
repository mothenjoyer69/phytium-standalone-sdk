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
 * FilePath: lv_port_disp.h
 * Date: 2023-02-05 18:27:47
 * LastEditTime: 2023-02-10 11:02:47
 * Description:  This file is for providing the lvgl config
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------  -------- --------------------------------------
 *  1.0  Wangzq     2023/02/10  Modify the format and establish the version
 */

/**
 * @file lv_port_disp.h
 *
 */

/*Copy this file as "lv_port_disp.h" and set this value to "1" to enable content*/
#if 1

#ifndef LV_PORT_DISP_TEMPL_H
#define LV_PORT_DISP_TEMPL_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/
#if defined(LV_LVGL_H_INCLUDE_SIMPLE)
#include "lvgl.h"
#else
#include "lvgl-8.3/lvgl.h"
#endif
#include "ftypes.h"
#include "fparameters.h"
#include "ferror_code.h"
#include "fdcdp.h"

typedef struct
{
    u32 channel;/* data */
    u32 width;
    u32 height;
    u32 multi_mode;
    u32 color_depth;
    u32 refresh_rate;
} InputParm;

InputParm *InputParaReturn(void);
/*init the media*/
FError FMediaDispInit(u32 channel, u32 width, u32 height, u32 multi_mode, u32 color_depth, u32 refresh_rate);

/*hpd event detect*/
void lv_hpd_detect(void);

/* Initialize low level display driver */
void FMediaPortInit(void);

/*init the media control*/
FError FMediaCtrlProbe(void);

/* Enable updating the screen (the flushing process) when disp_flush() is called by LVGL
 */
void disp_enable_update(void);

/* Disable updating the screen (the flushing process) when disp_flush() is called by LVGL
 */
void disp_disable_update(void);

/*init the irq*/
void FMediaInterruptInit(void);

/*disable the irq*/
void FMediaInterruptDeinit(void);

/*deinit the dc*/
FError FMediaChannelDeinit(u32 id);

#if LV_USE_DEMO_BENCHMARK
/*the benchmark demo of lvgl*/
void benchmark(void);
#endif

#if LV_USE_DEMO_WIDGETS
/*the widgets demo*/
void widgets(void);
#endif

#if LV_USE_DEMO_STRESS
/*the stress demo*/
void stress(void);
#endif
/*dump the register*/
void FMediaDebug(u32 id);

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LV_PORT_DISP_TEMPL_H*/

#endif /*Disable/Enable content*/

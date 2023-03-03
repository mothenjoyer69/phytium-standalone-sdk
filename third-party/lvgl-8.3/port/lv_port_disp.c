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
#include "lv_port_disp.h"
#include "lv_conf.h"
#include "fdcdp.h"
#include "fdc.h"
#include "fdcdp_multi_display.h"
#include "../lvgl.h"

#if LV_USE_DEMO_BENCHMARK
#include "lv_demo_benchmark.h"
#include "lv_benchmark_test.h"

#endif

#if LV_USE_DEMO_STRESS
#include "lv_demo_stress.h"
#include "lv_stress_test.h"
#endif

#if LV_USE_DEMO_WIDGETS
#include "lv_demo_widgets.h"
#include "lv_widgets_test.h"
#endif

/*********************
 *      DEFINES
 *********************/

static FDcDp dcdp_config;
static FDcDpFrameBuffer *config_p;
static InputParm *input_config;

#define LV_HOR_RES_MAX (640)
#define LV_VER_RES_MAX (480)

/*********************
 *      DEFINES
 *********************/
#ifndef MY_DISP_HOR_RES
    #warning Please define or replace the macro MY_DISP_HOR_RES with the actual screen width, default value 320 is used for now.
    #define MY_DISP_HOR_RES 640
#endif

#ifndef MY_DISP_VER_RES
    #warning Please define or replace the macro MY_DISP_HOR_RES with the actual screen height, default value 240 is used for now.
    #define MY_DISP_VER_RES 480
#endif

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/
static void disp_init(void);

static void disp_flush(lv_disp_drv_t *disp_drv, const lv_area_t *area, lv_color_t *color_p);

void lv_port_disp_init(void)
{

    disp_init();

    static lv_disp_draw_buf_t draw_buf_dsc_1;
    static lv_color_t buf_1[MY_DISP_HOR_RES * 10];                             /*A buffer for 10 rows*/
    lv_disp_draw_buf_init(&draw_buf_dsc_1, buf_1, NULL, MY_DISP_HOR_RES * 10); /*Initialize the display buffer*/

    static lv_disp_draw_buf_t draw_buf_dsc_2;
    static lv_color_t buf_2_1[MY_DISP_HOR_RES * 10];                                /*A buffer for 10 rows*/
    static lv_color_t buf_2_2[MY_DISP_HOR_RES * 10];                                /*An other buffer for 10 rows*/
    lv_disp_draw_buf_init(&draw_buf_dsc_2, buf_2_1, buf_2_2, MY_DISP_HOR_RES * 10); /*Initialize the display buffer*/

    static lv_disp_draw_buf_t draw_buf_dsc_3;
    static lv_color_t buf_3_1[MY_DISP_HOR_RES * MY_DISP_VER_RES]; /*A screen sized buffer*/
    static lv_color_t buf_3_2[MY_DISP_HOR_RES * MY_DISP_VER_RES]; /*Another screen sized buffer*/
    lv_disp_draw_buf_init(&draw_buf_dsc_3, buf_3_1, buf_3_2,
                          MY_DISP_VER_RES * LV_VER_RES_MAX); /*Initialize the display buffer*/


    static lv_disp_drv_t disp_drv; /*Descriptor of a display driver*/
    lv_disp_drv_init(&disp_drv);   /*Basic initialization*/

    /*Set up the functions to access to your display*/

    /*Set the resolution of the display*/
    disp_drv.hor_res = MY_DISP_HOR_RES;
    disp_drv.ver_res = MY_DISP_VER_RES;

    /*Used to copy the buffer's content to the display*/
    disp_drv.flush_cb = disp_flush;

    /*Set a display buffer*/
    disp_drv.draw_buf = &draw_buf_dsc_1;

    /*Required for Example 3)*/
    // disp_drv.full_refresh = 1;

    /*Finally register the driver*/
    lv_disp_drv_register(&disp_drv);
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

#include "ftypes.h"

/*Initialize your display and the required peripherals.*/
static void disp_init(void)
{
    input_config = InputParaReturn();
    
    FMediaDisplayTest(input_config->channel,input_config->pixel_mode, input_config->multi_mode);
}

volatile bool disp_flush_enabled = true;

/* Enable updating the screen (the flushing process) when disp_flush() is called by LVGL
 */
void disp_enable_update(void)
{
    disp_flush_enabled = true;
}

/* Disable updating the screen (the flushing process) when disp_flush() is called by LVGL
 */
void disp_disable_update(void)
{
    disp_flush_enabled = false;
}

/*Flush the content of the internal buffer the specific area on the display
 *You can use DMA or any hardware acceleration to do this operation in the background but
 *'lv_disp_flush_ready()' has to be called when finished.*/
static void disp_flush(lv_disp_drv_t *disp_drv, const lv_area_t *area, lv_color_t *color_p)
{
    long int location = 0;
    u32 mode ;
    config_p = FDcDpGetFramebuffer(&dcdp_config);

    if (disp_flush_enabled)
    {

        /*The most simple case (but also the slowest) to put all pixels to the screen one-by-one*/
        lv_color_int_t *rtt_fbp = (lv_color_int_t *)config_p->dp0_framebuffer;
        lv_color_int_t *rtt_fbp1 = (lv_color_int_t *)config_p->dp1_framebuffer;

        mode = config_p->multi_mode;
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


#else /*Enable this file at the top*/

/*This dummy typedef exists purely to silence -Wpedantic.*/
typedef int keep_pedantic_happy;
#endif

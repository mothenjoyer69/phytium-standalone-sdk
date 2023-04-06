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
 * FilePath: lv_demo.c
 * Date: 2023-02-05 18:27:47
 * LastEditTime: 2023-02-10 11:02:47
 * Description:  This file is for providing the port of lvgl demo
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------  -------- --------------------------------------
 *  1.0  Wangzq     2023/02/10  Modify the format and establish the version
 */

/**
 * @file demo.c
 *
 */

#include <stdio.h>
#include <stdbool.h>
#include "../lvgl.h"
#include "lv_conf.h"
#include "lv_port_disp.h"

#if LV_USE_DEMO_BENCHMARK
    #include "../benchmark/lv_demo_benchmark.h"

#endif

#if LV_USE_DEMO_STRESS
    #include "../stress/lv_demo_stress.h"
#endif

#if LV_USE_DEMO_WIDGETS
    #include "../widgets/lv_demo_widgets.h"
#endif

extern void TimerEnable();
extern void TimerInit();
extern void lv_hpd_detect(void);


#if LV_USE_DEMO_BENCHMARK

static void on_benchmark_finished(void)
{
    disp_enable_update();
    return ;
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
    FMediaPortInit();

    disp_disable_update();
    lv_demo_benchmark_set_finished_cb(&on_benchmark_finished);
    lv_demo_benchmark_set_max_speed(true);
    lv_demo_benchmark();
    TimerEnable();
    disp_enable_update();

    while (1)
    {
        if(lv_disp_get_inactive_time(NULL) < 100000)
        {
        lv_timer_handler(); //! run lv task at the max speed

        lv_hpd_detect();
        }
        else{
              printf("task is over \r\n");
            break;
        }
    }

}
#endif

#if LV_USE_DEMO_STRESS

void stress(void)
{
    TimerInit();
    lv_init();
    FMediaPortInit();
    disp_disable_update();
    lv_demo_stress();
    /* loop once to allow objects to be created */
    TimerEnable();
    disp_enable_update();
    while (1)
    {
        if(lv_disp_get_inactive_time(NULL) < 100000)
        {
        lv_timer_handler(); //! run lv task at the max speed

        lv_hpd_detect();
        }
        else{
              printf("task is over \r\n");
            break;
        }
    }
}

#endif

#if LV_USE_DEMO_WIDGETS
/**
 * @name: widgets
 * @msg:  the widgets demo of lvgl
 * @return Null
 */
void widgets(void)
{
    TimerInit();
    lv_init();
    FMediaPortInit();

    lv_demo_widgets();
    TimerEnable();
    
    while (1)
    {
        if(lv_disp_get_inactive_time(NULL) < 100000)
        {
        lv_timer_handler(); //! run lv task at the max speed

        lv_hpd_detect();
        }
        else{
              printf("task is over \r\n");
            break;
        }
      
    }

}

#endif

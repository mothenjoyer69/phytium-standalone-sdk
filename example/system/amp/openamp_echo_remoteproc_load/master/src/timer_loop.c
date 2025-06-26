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
 * FilePath: timer_loop.c
 * Created Date: 2023-09-20 11:29:05
 * Last Modified: 2024-07-02 14:23:12
 * Description:  This file is for amp loop timer function implementation.
 * 
 * Modify History:
 *  Ver      Who         Date               Changes
 * -----  ----------   --------  ---------------------------------
 *  1.0   liuzhihong   2023/10/8          first release
 */

#include <string.h>
#include <stdio.h>
#include "strto.h"
#include "fgeneric_timer.h"
#include "ftypes.h"
#include "fparameters.h"
#include "finterrupt.h"
#include "fassert.h"
#include "master_example.h"
#include "openamp_configs.h"
#include "fsleep.h"

#ifdef CONFIG_USE_LETTER_SHELL
#include "shell_port.h"
#endif

#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #error "Please include sdkconfig.h first"
#endif

#define TIMER_BASE_RATE_HZ 1000 /* 为timer_base_cnt 提供time base */
#define TIMER_INTERRUPT_PRO IRQ_PRIORITY_VALUE_3

#ifdef CONFIG_ARCH_ARMV8_AARCH64
#define MAX_TIMER_CNT 0xffffffffffffffff
#else
#define MAX_TIMER_CNT 0xffffffff
#endif

static u32 timer_base_cnt = 0;

static void GenericTimerIntrHandler(s32 vector, void *param)
{
    (void)vector;
    FASSERT(param != 0);
    u32 timer_base_freq = (u32)(uintptr)param;
    timer_base_cnt++;
    /* clear tick interrupt */
    GenericTimerSetTimerValue(GENERIC_TIMER_ID0, GenericTimerFrequecy() / timer_base_freq);
}

void TimerLoopInit(void)
{
    u32 cnt_frq;
    timer_base_cnt = 0;
    /* disable timer and get system frequency */
    GenericTimerStop(GENERIC_TIMER_ID0);
    cnt_frq = GenericTimerFrequecy();

    /* set tick rate */
    GenericTimerSetTimerValue(GENERIC_TIMER_ID0, cnt_frq / TIMER_BASE_RATE_HZ);
    GenericTimerInterruptEnable(GENERIC_TIMER_ID0);

    /* set generic timer interrupt */
    InterruptSetPriority(GENERIC_TIMER_NS_IRQ_NUM, TIMER_INTERRUPT_PRO);

    /* install tick handler */
    InterruptInstall(GENERIC_TIMER_NS_IRQ_NUM, GenericTimerIntrHandler,
                     (void *)TIMER_BASE_RATE_HZ, "GenericTimerTick");

    /* enable interrupt */
    InterruptUmask(GENERIC_TIMER_NS_IRQ_NUM);
    GenericTimerStart(GENERIC_TIMER_ID0);
}

#ifdef CONFIG_USE_LETTER_SHELL
void TimerLoop(void)
{
    u32 _5ms_appear = 0;
    u32 base_cnt_back = 0;
    TimerLoopInit();
    LSUserShellInit();
    
    while (1)
    {
        LSuserShellNoWaitLoop();
        master_00_rpmsg_echo_process() ;    
        master_01_rpmsg_echo_process() ; 
        if (((timer_base_cnt % 5) == 0) && (_5ms_appear == 0)) /*5ms task */
        {
            _5ms_appear = 1;

        }
        else if ((timer_base_cnt % 5) != 0)
        {
            _5ms_appear = 0;
        }
        if(timer_base_cnt != base_cnt_back)
        {
            base_cnt_back = timer_base_cnt;
        }
    }
}
#else
void TimerLoop(void)
{
    u32 base_cnt_back = 0;
    TimerLoopInit();
    if(!master_00_init())
    {
        master_00_ept_create();
    }
    else
    {
        printf("%s@%d: openamp_echo_remoteproc_load example [failure] !!! \r\n", __func__, __LINE__);
    }
    while (1)
    {
        master_00_rpmsg_echo_process() ;  /*轮询rpmsg消息*/
        if ((timer_base_cnt % 500) == 0) /*500ms 等待传输测试完成 */
        {
            timer_base_cnt = 0;
            break;
        }
    }
    master_00_destroy_remoteproc(RPMSG_SERVICE_00_NAME) ;
#ifndef CONFIG_TARGET_PE2202
    fsleep_millisec(100);   /*等待shutdown打印完成*/
    if(!master_01_init())
    {
        master_01_ept_create();
    }
    else
    {
        printf("%s@%d: openamp_echo_remoteproc_load example [failure] !!! \r\n", __func__, __LINE__);
    }
    while (1)
    {
        master_01_rpmsg_echo_process() ;  /*轮询rpmsg消息*/
        if ((timer_base_cnt % 500) == 0) /*500ms 等待传输测试完成 */
        {
            timer_base_cnt = 0;
            break;
        }
    }
    master_01_destroy_remoteproc(RPMSG_SERVICE_01_NAME) ;
#endif

    fsleep_millisec(100);
    printf("%s@%d: openamp_echo_remoteproc_load example [success] !!! \r\n", __func__, __LINE__);
}
#endif

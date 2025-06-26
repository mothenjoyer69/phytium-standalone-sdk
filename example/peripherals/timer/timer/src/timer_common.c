/*
 * Copyright (C) 2022, Phytium Technology Co., Ltd.   All Rights Reserved.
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
 * FilePath: timer_common.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2024-02-19 14:51:22
 * Description:  This file is for timer example common functions
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhangyan   2023/3/31   first release
 * 1.1   liusm      2024/2/19   fix bug of bit64
 */

/***************************** Include Files *********************************/

#include <string.h>
#include "fkernel.h"
#include "ftimer_tacho.h"
#include "timer_common.h"
#include "fparameters.h"
#include "fsleep.h"
#include "finterrupt.h"
#include "fassert.h"
#include "fcpu_info.h"
/************************** Constant Definitions *****************************/

/************************** Variable Definitions *****************************/
u64 CntTick = 0;
static FTimerTachoCtrl timer;
volatile int timerflag;

/************************** Function Prototypes ******************************/
static void CycCmpIntrHandler(void *param)
{
    FTimerTachoCtrl *instance_p = (FTimerTachoCtrl *)param;
    timerflag++;
    printf("The cyc intr,id: %d,times_in: %d\n\r\n", instance_p->config.id, timerflag);
}

static void OnceCmpIntrHandler(void *param)
{
    FTimerTachoCtrl *instance_p = (FTimerTachoCtrl *)param;

    FTimerSetInterruptMask(instance_p, FTIMER_EVENT_ONCE_CMP, FALSE);
    FTimerStop(instance_p);
    printf("The once cmp intr, timer id: %d\r\n", instance_p->config.id);
    timerflag = 1;
}

static void RolloverIntrHandler(void *param)
{
    FTimerTachoCtrl *instance_p = (FTimerTachoCtrl *)param;
    if (timerflag == 1 && instance_p->config.cmp_type == FTIMER_ONCE_CMP)
    {
        timerflag = 0;
    }
    else
    {
        timerflag = 1;/* Anything else that you can do.*/
    }
    printf("The roll over cmp intr, timer id: %d\r\n", instance_p->config.id);
}

/**
 * @name: TimerDisableIntr
 * @msg: 失能中断
 * @return {void}
 * @param {FTimerTachoCtrl} *instance_p 驱动控制数据结构
 */
void TimerDisableIntr(FTimerTachoCtrl *instance_p)
{
    u32 irqID = FTIMER_TACHO_IRQ_NUM(instance_p->config.id);

    InterruptMask(irqID);
}

/**
 * @name: TimerEnableIntr
 * @msg: 设置并且使能中断
 * @return {void}
 * @param  {FTimerTachoCtrl} *instance_p 驱动控制数据结构
 */
void TimerEnableIntr(FTimerTachoCtrl *instance_p)
{
    FASSERT(instance_p);

    u32 irqID = FTIMER_TACHO_IRQ_NUM(instance_p->config.id);

    u32 cpu_id;
    GetCpuId(&cpu_id);
    InterruptSetTargetCpus(irqID, cpu_id);
    /* disable timer irq */
    InterruptMask(irqID);

    /* umask timer irq */
    InterruptSetPriority(irqID, instance_p->config.irq_priority);
    InterruptInstall(irqID, FTimerTachoIntrHandler, instance_p, instance_p->config.name);

    FTimerTachoSetIntr(instance_p);
    /* enable irq */
    InterruptUmask(irqID);

    return ;
}

/**
 * @name: FTimerFunctionInit
 * @msg:  timer init.
 * @param {u8}id :use 0~37 timer
 * @param {boolean}timer_mode:单次定时还是循环定时
 * @param {u64}times:定时时间，单位us
 * @return {FError}
 */
FError FTimerFunctionInit(u8 id, boolean timer_mode, u64 times)
{
    u32 ret = FTIMER_TACHO_SUCCESS;
    FTimerTachoConfig *pconfig = &timer.config;
    memset(&timer, 0, sizeof(timer));

    FTimerGetDefConfig(id, pconfig);
    pconfig->id = id;
    pconfig->cmp_type = timer_mode;
    pconfig->force_load = TRUE;/*force load*/
    CntTick = US2TICKS(times);
    printf("\n***CntTick: %llu\r\n", CntTick);
    if (CntTick > 0xffffffff)
    {
        pconfig->timer_bits = FTIMER_64_BITS;
    }
    else
    {
        pconfig->timer_bits = FTIMER_32_BITS;
    }
    if (pconfig->cmp_type == FTIMER_CYC_CMP)
    {
        pconfig->timer_mode  = FTIMER_RESTART;/*循环模式应该工作在restart模式下*/
        FTimerRegisterEvtCallback(&timer, FTIMER_EVENT_CYC_CMP, CycCmpIntrHandler);
    }
    else
    {
        pconfig->timer_mode = FTIMER_FREE_RUN;/*单次定时模式应该工作在free run模式下*/
        FTimerRegisterEvtCallback(&timer, FTIMER_EVENT_ROLL_OVER, RolloverIntrHandler);/*翻转中断在free run模式下作用*/
        FTimerRegisterEvtCallback(&timer, FTIMER_EVENT_ONCE_CMP, OnceCmpIntrHandler);
    }

    ret = FTimerInit(&timer, pconfig);
    if (FTIMER_TACHO_SUCCESS != ret)
    {
        printf("Timer Init failed\r\n");
        return ret;
    }
    /*将时间参数us装换成计时器的ticks，我们设置StartTick，将CmpTick设置为CntTick*/
    FTimerSetStartVal(&timer, 0);/*start from 0 - CntTick, this value can be set by user.*/

    if (pconfig->timer_bits == FTIMER_32_BITS)
    {
        ret |= FTimerSetPeriod32(&timer, CntTick);
    }
    else
    {
        ret |= FTimerSetPeriod64(&timer,CntTick);/* Set CmpTick max value ,that we can easy to trigger RolloverIntr. */
    }
    return ret;
}

/**
 * @name: FTimerStartTest
 * @msg:  start timer.
 * @param {u64 times,boolean forceLoad}
 * @return {FError}
 */
FError FTimerStartTest(void)
{
    u32 ret = FTIMER_TACHO_SUCCESS;
    /*unmask intr*/
    TimerEnableIntr(&timer);

    ret = FTimerStart(&timer);
    if (FTIMER_TACHO_SUCCESS != ret)
    {
        return ret;
    }

    timerflag = 0;      /*changed in interrupt handle function*/
    if (timer.config.timer_bits == FTIMER_32_BITS)
    {
        for (size_t i = 0; i < 5; i++)
        {
            /* code */
            printf("The cur 32cnt: %x\n", FTimerGetCurCnt32(&timer));
            fsleep_millisec(500);
        }
    }
    else
    {
        for (size_t i = 0; i < 5; i++)
        {
            /* code */
            printf("The cur 64cnt: %llx\n", FTimerGetCurCnt64(&timer));
            fsleep_millisec(500);
        }
    }

    return ret;
}

/**
 * @name: FTimerStopTest
 * @msg:  stop timer.
 * @param {void}
 * @return {void}
 */
void FTimerStopTest(void)
{
    FTimerStop(&timer);
    return;
}

/**
 * @name: FTimerDeInitTest
 * @msg:  deinit timer.
 * @param {void}
 * @return {void}
 */
void FTimerDeInitTest(void)
{
    /* disable timer irq */
    TimerDisableIntr(&timer);
    FTimerDeInit(&timer);
    return;
}

/**
 * @name: FTimerDebug
 * @msg:  printf some timer registers value.
 * @param {void}
 * @return {void}
 */
void FTimerDebug(void)
{
    FTimeSettingDump(&timer);
    return;
}
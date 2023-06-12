/*
 * Copyright : (C) 2022 Phytium Information Technology, Inc.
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
 * FilePath: ppi_test.c
 * Date: 2022-04-11 11:02:35
 * LastEditTime: 2022-04-11 11:02:35
 * Description: This file is for private peripheral interrupts test function implementation.
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   huanghe  2022/4/11   init commit
 */

#include "fgeneric_timer.h"
#include "fparameters.h"
#include "finterrupt.h"
#include "fdebug.h"

#define FGIC_PPI_TEST_DEBUG_TAG "FGIC_PPI_TEST"

#define FGIC_PPI_TEST_DEBUG_I(format, ...) FT_DEBUG_PRINT_I(FGIC_PPI_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGIC_PPI_TEST_DEBUG_W(format, ...) FT_DEBUG_PRINT_W(FGIC_PPI_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGIC_PPI_TEST_DEBUG_E(format, ...) FT_DEBUG_PRINT_E(FGIC_PPI_TEST_DEBUG_TAG, format, ##__VA_ARGS__)

#define PPI_TEST_MAX_TIME_CNT 60

static u32 timer_cnt = 0 ;


static void GenericTimerTickIntrHandler(s32 vector, void *param)
{
    long tick_rate_hz = (long)param;

    if (timer_cnt ++ >= PPI_TEST_MAX_TIME_CNT)
    {
        GenericTimerStop(GENERIC_TIMER_ID0);
    }

    GenericTimerSetTimerValue(GENERIC_TIMER_ID0, GenericTimerFrequecy() / tick_rate_hz); /* clear tick intrrupt */
}


static int FGicSpiInit(u32 tick_rate_hz, u32 prority)
{
    u32 cntfrq;
    long rate_hz = 0;
    rate_hz = tick_rate_hz;
    /* disable timer and get system frequency */
    GenericTimerStop(GENERIC_TIMER_ID0);
    cntfrq = GenericTimerFrequecy();

    /* set tick rate */
    GenericTimerSetTimerValue(GENERIC_TIMER_ID0, cntfrq / tick_rate_hz);
    GenericTimerInterruptEnable(GENERIC_TIMER_ID0);

    /* set generic timer intrrupt */
    InterruptSetPriority(GENERIC_TIMER_NS_IRQ_NUM, prority);

    InterruptInstall(GENERIC_TIMER_NS_IRQ_NUM, GenericTimerTickIntrHandler,
                     (void *)rate_hz, "GenericTimerTick");

    /* enable intrrupt */
    InterruptUmask(GENERIC_TIMER_NS_IRQ_NUM);

}


static int FGicPpiTest(void)
{
    u32 temp_timer_cnt = 0, cnt = 0 ;

    timer_cnt = 0;
    GenericTimerStart(GENERIC_TIMER_ID0);

    while (timer_cnt != PPI_TEST_MAX_TIME_CNT)
    {
        if ((cnt++) >= 0xfffffff)
        {
            FGIC_PPI_TEST_DEBUG_E("FGicPpiTest timeout");
            return -1;
        }

        if (temp_timer_cnt != timer_cnt)
        {
            cnt = 0;
            temp_timer_cnt = timer_cnt;
        }
    }
    FGIC_PPI_TEST_DEBUG_I("FGicPpiTest is ok");
    return 0;
}

int FGicPpiStartUp(unsigned int tick_rate_hz, unsigned int priority)
{
    FGicSpiInit(tick_rate_hz, priority) ;
    timer_cnt = 0;

    return FGicPpiTest();
}
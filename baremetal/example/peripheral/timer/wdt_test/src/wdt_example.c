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
 * FilePath: wdt_example.c
 * Date: 2022-06-10 14:53:42
 * LastEditTime: 2022-06-17 17:48:42
 * Description: This file is for watchdog test function implementation.
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   wangxiaodong  2022/6/17   init commit
 * 1.1   wangxiaodong  2023/1/30   improve compatibility
 */

#include <stdio.h>
#include <string.h>
#include "fgeneric_timer.h"
#include "fassert.h"
#include "fparameters.h"
#include "finterrupt.h"
#include "fcpu_info.h"
#include "fwdt.h"
#include "fwdt_hw.h"
#include "fsleep.h"
#include "sdkconfig.h"

static FWdtCtrl wdt_ctrl;

/**
 * @name: FWdtHandler
 * @msg:  This function handle wdt timeout interrupt, Commonly used in wdt refresh.
 * @return {void}
 * @param  {s32} vector, the interrupt number
 * @param  {void}
 */
void FWdtHandler(s32 vector, void *param)
{
    FASSERT(param != NULL);
#if defined(CONFIG_WDT_FRESH)
    FWdtRefresh((FWdtCtrl *)param);
    u32 seconds = GenericTimerRead(GENERIC_TIMER_ID0) / GenericTimerFrequecy();
    printf("Wdt interrupt time seconds: %d\r\n", seconds);
#endif
}

/**
 * @name: FWdtInit
 * @msg:  init wdt
 * @param {u32} wdt_id, wdt id number
 * @return {u32} err code information
 */
u32 FWdtInit(u32 wdt_id)
{
    FASSERT(wdt_id < FWDT_NUM);
    u32 ret = FWDT_SUCCESS;

    memset(&wdt_ctrl, 0, sizeof(wdt_ctrl));

    FWdtConfig pconfig = *FWdtLookupConfig(wdt_id);

    /* wdt init, include reset and read */
    ret = FWdtCfgInitialize(&wdt_ctrl, &pconfig);

    if (FWDT_SUCCESS != ret)
    {
        printf("The wdt init failed\n");
    }
    else
    {
        printf("The wdt init success\n");
    }
    return ret;
}

/**
 * @name: FWdtReadVersion
 * @msg:  read wdt version.
 * @param {void}
 * @return {u32} err code information
 */
u32 FWdtReadVersion(void)
{
    u32 ret = FWDT_SUCCESS;
    FWdtIdentifier wdt_identify;
    memset(&wdt_identify, 0, sizeof(wdt_identify));

    ret = FWdtReadFWdtReadWIIDR(&wdt_ctrl, &wdt_identify);

    if (FWDT_SUCCESS != ret)
    {
        printf("The wdt init failed!!!\n");
    }
    else
    {
        printf("The wdt version = %#x, continuation_code=%#x, identity_code=%#x\n ",
               wdt_identify.version,
               wdt_identify.continuation_code,
               wdt_identify.identity_code);
    }
    return ret;
}

/**
 * @name: FWdtSetTimeoutTest
 * @msg:  set wdt timeout value.
 * @param {u32}, timeout, timeout value.
 * @return {void}
 */
void FWdtSetTimeoutTest(u32 timeout)
{
    u32 cpu_id;
    GetCpuId(&cpu_id);
    printf("cpu_id is %d \r\n",cpu_id);
    InterruptSetTargetCpus(wdt_ctrl.config.irq_num, cpu_id);

    /* interrupt init */
    FWdtConfig *pconfig = &(wdt_ctrl.config);

    /* interrupt init */
    InterruptSetPriority(pconfig->irq_num, pconfig->irq_prority);
    InterruptInstall(pconfig->irq_num, FWdtHandler, (void *)&wdt_ctrl, pconfig->instance_name);
    InterruptUmask(pconfig->irq_num);

    #if defined(TARDIGRADE)
    InterruptSetTargetCpus(wdt_ctrl.config.irq_twice_num, cpu_id);

    /* twice interrupt init */
    InterruptSetPriority(pconfig->irq_num, pconfig->irq_twice_prority);
    InterruptInstall(pconfig->irq_twice_num, FWdtHandler, (void *)&wdt_ctrl, pconfig->instance_name);
    InterruptUmask(pconfig->irq_twice_num);
    #endif

    
    FWdtSetTimeout(&wdt_ctrl, timeout);

}

/**
 * @name: WdtStartTest
 * @msg:  start wdt.
 * @param {void}
 * @return {void}
 */
void FWdtStartTest(void)
{
    FWdtStart(&wdt_ctrl);
}

/**
 * @name: FWdtStopTest
 * @msg:  stop wdt.
 * @param {void}
 * @return {void}
 */
void FWdtStopTest(void)
{
    FWdtStop(&wdt_ctrl);
}

/**
 * @name: FWdtDeinitTest
 * @msg:  deinit wdt.
 * @param {void}
 * @return {void}
 */
void FWdtDeinitTest(void)
{
    FWdtDeInitialize(&wdt_ctrl);
}

/**
 * @name: FWdtDebug
 * @msg:  printf some wdt registers value.
 * @param {void}
 * @return {void}
 */
void FWdtDebug(void)
{
    uintptr base_addr = wdt_ctrl.config.control_base_addr;
    FWdtDump(wdt_ctrl.config.refresh_base_addr);
}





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
 * FilePath: main.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:48:42
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include <stdio.h>
#include <fsleep.h>
#include <generic_timer.h>
#include "ft_assert.h"
#include "parameters.h"
#include "fwdt.h"
#include "fwdt_hw.h"

#define FWDT_TIMEOUT 6

FWdtCtrl wdt_ctrl;

/* wdt num: 0 or 1 */
u8 wdt_id = WDT_INSTANCE_0;

/**
 * @name: FWdtHandler
 * @msg:  This function handle wdt timeout interrupt, Commonly used in wdt refresh.
 * @return {void} 
 * @param  {s32} vector, the interrupt number
 * @param  {void} *param, pointer to a WdtCtrl structure that contains
  *                the configuration information for the specified wdt module.
 */
void FWdtHandler(s32 vector, void *param)
{
    FT_ASSERTVOID(param != NULL);

    #ifdef CONFIG_WDT_FRESH
    FWdtRefresh((FWdtCtrl *)param);
    printf("wdt refresh.\n");
    #endif
    
}

/**
 * @name: WdtRefreshTest
 * @msg:  Set wdt interrupt by FWdtSetupInterrupt to refresh wdt, set timeout value, start wdt.
 * @return {void} 
 * @param {WdtCtrl} *pctrl, pointer to a WdtCtrl structure that contains
  *                the configuration information for the specified wdt module.
 */

void FWdtRefreshTest(FWdtCtrl *pctrl)
{
    FT_ASSERTVOID(pctrl != NULL);
    FWdtConfig *pconfig = &pctrl->config;

    /* interrupt init */
    FWdtSetupInterrupt(pctrl, FWdtHandler);

    FWdtSetTimeout(pctrl, FWDT_TIMEOUT);
    FWdtStart(pctrl);
}

/**
 * @name: WdtNoRefreshTest
 * @msg:  Set wdt timeout value, start wdt, no refresh.
 * @return {void} 
 * @param {WdtCtrl} *pctrl,  pointer to a WdtCtrl structure that contains
  *                the configuration information for the specified wdt module.
 */
void FWdtNoRefreshTest(FWdtCtrl *pctrl)
{
    FT_ASSERTVOID(pctrl != NULL);
    FWdtConfig *pconfig = &pctrl->config;
    FWdtSetTimeout(pctrl, FWDT_TIMEOUT);
    FWdtStart(pctrl);
}

int main(void)
{
    u32 count = 0;
    u64 cur_time = 0;
    printf("ft wdt test.\n");

    FWdtCtrl *pctrl = &wdt_ctrl;
    pctrl->config = *FWdtLookupConfig(wdt_id);

    FWdtRefreshTest(pctrl);

    while (1)
    {
        printf("count=%d\n", count);
        count++;
        fsleep_millisec(1000);
    }
    return 0;
}

/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-07-09 08:08:39
 * @LastEditTime: 2021-07-09 13:55:27
 * @Description:  This files is for 
 * 
 * @Modify History: 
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
    FWdtRefresh((FWdtCtrl *)param);
    printf("wdt refresh.\n");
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

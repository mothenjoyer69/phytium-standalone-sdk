/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-11-05 10:01:59
 * @LastEditTime: 2021-11-05 10:22:41
 * @Description:  This files is for intrrupt function of wdt ctrl
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   Wangxiaodong   2021/8/25   init
 * 1.1   Wangxiaodong   2021/11/5   restruct
 */

#include "fwdt.h"
#include "interrupt.h"

/**
 * @name: FWdtSetupInterrupt
 * @msg: Set watchdog timeout interrupt
 * @return {u32} status
 * @param {WdtCtrl} *pctrl,  pointer to a WdtCtrl structure that contains
  *                the configuration information for the specified wdt module.
  *@param {FWdtIntHandler} wdt_handler, wdt timeout handle function, which is defined by user.
 */
u32 FWdtSetupInterrupt(FWdtCtrl *pctrl, FWdtIntHandler wdt_handler)
{
    FT_ASSERTNONVOID(pctrl != NULL);
    FWdtConfig *pconfig = &pctrl->config;

    /* interrupt init */
    InterruptSetPriority(pconfig->irq_num, pconfig->irq_prority);
    InterruptInstall(pconfig->irq_num, wdt_handler, (void *)pctrl, pconfig->instance_name);
    InterruptUmask(pconfig->irq_num);

    return FWDT_SUCCESS;
}
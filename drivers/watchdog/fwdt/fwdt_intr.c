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
 * FilePath: fwdt_intr.c
 * Date: 2021-11-05 10:01:59
 * LastEditTime: 2022-02-25 11:44:02
 * Description:  This files is for intrrupt function of wdt ctrl
 * 
 * Modify History: 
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
 * @param {WdtCtrl} *pctrl, instance of FWDT controller.
 * @param {FWdtIntHandler} wdt_handler, wdt timeout handle function, which is defined by user.
 * @return err code information, FWDT_SUCCESS indicates success，others indicates failed
 */
FError FWdtSetupInterrupt(FWdtCtrl *pctrl, FWdtIntHandler wdt_handler)
{
    FASSERT(pctrl != NULL);
    FWdtConfig *pconfig = &pctrl->config;

    /* interrupt init */
    InterruptSetPriority(pconfig->irq_num, pconfig->irq_prority);
    InterruptInstall(pconfig->irq_num, wdt_handler, (void *)pctrl, pconfig->instance_name);
    InterruptUmask(pconfig->irq_num);

    return FWDT_SUCCESS;
}

/**
 * @name: FWdtMaskInterrupt
 * @msg: diable watchdog timeout interrupt
 * @param {WdtCtrl} *pctrl, instance of FWDT controller.
 * @return err code information, FWDT_SUCCESS indicates success，others indicates failed
 */
FError FWdtMaskInterrupt(FWdtCtrl *pctrl)
{
    FASSERT(pctrl != NULL);

    FWdtConfig *pconfig = &pctrl->config;

    InterruptMask(pconfig->irq_num);

    return FWDT_SUCCESS;
}
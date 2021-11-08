/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-08-25 13:28:18
 * @LastEditTime: 2021-08-25 17:17:55
 * @Description:  This files is for static config of wdt ctrl 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   Wangxiaodong   2021/8/25   init
 */
#include "parameters.h"
#include "fwdt.h"

/* default configs of wdt ctrl */
const FWdtConfig FWdtConfigTbl[WDT_INSTANCE_NUM] =
    {
        {.instance_id = WDT_INSTANCE_0,
         .refresh_base_addr = WDT0_REFRESH_BASE,
         .control_base_addr = WDT0_CONTROL_BASE,
         .irq_num = WDT0_INTR_IRQ,
         .irq_prority = 0,
         .instance_name = "WDT-0"
    },

    {
        .instance_id = WDT_INSTANCE_1,
        .refresh_base_addr = WDT1_REFRESH_BASE,
        .control_base_addr = WDT1_CONTROL_BASE,
        .irq_num = WDT1_INTR_IRQ,
        .irq_prority = 0,
        .instance_name = "WDT-1"
    }   
};

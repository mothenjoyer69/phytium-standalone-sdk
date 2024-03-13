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
 * FilePath: fwdt_g.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-06-18 09:22:49
 * Description:  This file is for static config of wdt device.
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   Wangxiaodong   2021/8/25   init
 * 1.1   Wangxiaodong   2022/6/25   adapt to e2000
 */

#include "fparameters.h"
#include "fwdt.h"

/* default configs of wdt ctrl */
const FWdtConfig FWdtConfigTbl[FWDT_NUM] =
{
    [FWDT0_ID] =
    {
        .instance_id = FWDT0_ID,
        .refresh_base_addr = FWDT0_REFRESH_BASE_ADDR,
        .control_base_addr = FWDT_CONTROL_BASE_ADDR(FWDT0_REFRESH_BASE_ADDR),
        .irq_num = FWDT0_IRQ_NUM,
        .irq_prority = 0,
        .instance_name = "WDT-0"
    },
    [FWDT1_ID] =
    {
        .instance_id = FWDT1_ID,
        .refresh_base_addr = FWDT1_REFRESH_BASE_ADDR,
        .control_base_addr = FWDT_CONTROL_BASE_ADDR(FWDT1_REFRESH_BASE_ADDR),
        .irq_num = FWDT1_IRQ_NUM,
        .irq_prority = 0,
        .instance_name = "WDT-1"
    }
};

/*
 * Copyright : (C) 2024 Phytium Information Technology, Inc.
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
 * FilePath: fdcdp_g.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 08:28:45
 * Description:  This files is for the dcdp default configuration
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   wangzq  2022/5/26  first release
 */

#include "fdc.h"
#include "fdp.h"
#include "fparameters.h"

const FDcConfig fdc_config[FDCDP_INSTANCE_NUM] =
{
    [FDCDP_ID0] =
    {
        .instance_id = FDCDP_ID0,                  /* dc id */
        .dcch_base_addr = FDC0_CHANNEL_BASE_OFFSET, /* DC channel register address*/
        .dcctrl_base_addr = FDC_CTRL_BASE_OFFSET,   /* DC control register address */
        .irq_num = FDCDP_IRQ_NUM,                   /* Device interrupt id */
    },
    [FDCDP_ID1] =
    {
        .instance_id = FDCDP_ID1,                  /* dc id */
        .dcch_base_addr = FDC1_CHANNEL_BASE_OFFSET, /* DC channel register address*/
        .dcctrl_base_addr = FDC_CTRL_BASE_OFFSET,   /* DC control register address */
        .irq_num = FDCDP_IRQ_NUM,            /* Device interrupt id */
    }
};

const FDpConfig fdp_config[FDCDP_INSTANCE_NUM] =
{
    [FDCDP_ID0] =
    {
        .instance_id = FDCDP_ID0,                 /* dp id */
        .dp_channe_base_addr = FDP0_CHANNEL_BASE_OFFSET, /* DP channel register address*/
        .dp_phy_base_addr = FDP0_PHY_BASE_OFFSET,    /* DP phy register address */
        .irq_num = FDCDP_IRQ_NUM,           /* Device interrupt id */
    },

    [FDCDP_ID1] =
    {
        .instance_id = FDCDP_ID1,                 /* dp id */
        .dp_channe_base_addr = FDP1_CHANNEL_BASE_OFFSET, /* DP channel register address*/
        .dp_phy_base_addr = FDP1_PHY_BASE_OFFSET,    /* DP phy register address */
        .irq_num = FDCDP_IRQ_NUM,           /* Device interrupt id */
    }

};

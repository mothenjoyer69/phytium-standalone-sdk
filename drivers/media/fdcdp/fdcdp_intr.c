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
 * FilePath: fdcdp_intr.c
 * Date: 2024-11-20 17:31:47
 * LastEditTime: 2024/11/21 10:02:47
 * Description:  This file is for defining the dp interrupt and function
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------  -------- --------------------------------------
 *  1.0  Wangzq     2024/11/20  Modify the format and establish the version
 */
#include "fio.h"
#include "fdrivers_port.h"
#include "fassert.h"
#include "ftypes.h"

#include "fdc.h"
#include "fdp_hw.h"

#include "fdcdp.h"
#include "fdcdp_reg.h"
/***************** Macros (Inline Functions) Definitions *********************/

#define FDCDP_CALL_INTR_EVENT_HANDLDER(instance, event, index) \
    if (instance->intr_event[event].handler)                 \
        instance->intr_event[event].handler(instance->intr_event[event].param, index)

/************************** Function Prototypes ******************************/

void FDcDpRegisterHandler(FDcDp *instance, FDcDpIntrEventType type, FDCDPIntrHandler  handler, void *param)
{
    FASSERT(instance != NULL);
    FASSERT(type < FDCDP_INTR_MAX_NUM);
    instance->intr_event[type].type = type;
    instance->intr_event[type].handler = handler;
    instance->intr_event[type].param = param;
}

void FDcDpIrqEnable(FDcDp *instance, u32 index, FDcDpIntrEventType intr_event_p)
{
    FASSERT(instance != NULL);
    u32 irq_mask = 0;
    uintptr addr = instance->dp_instance_p[index].config.dp_channe_base_addr;
    switch (intr_event_p)
    {
    case FDCDP_HPD_IRQ_CONNECTED:
        irq_mask = FDpChannelRegRead(addr, PHYTIUM_DP_INTERRUPT_MASK);
        irq_mask &= ~PHYTIUM_DP_TX_HPD_EVENT_MASK;
        irq_mask &= ~PHYTIUM_DP_TX_HPD_INTR_MASK;
        break;
    case FDCDP_HPD_IRQ_DISCONNECTED:
        irq_mask = FDpChannelRegRead(addr, PHYTIUM_DP_INTERRUPT_MASK);
        irq_mask &= ~PHYTIUM_DP_TX_HPD_EVENT_MASK;
        irq_mask &= ~PHYTIUM_DP_TX_HPD_INTR_MASK;
        break;
    case FDCDP_AUX_REPLY_ERROR:
        irq_mask = FDpChannelRegRead(addr, PHYTIUM_DP_INTERRUPT_MASK);
        irq_mask &= ~PHYTIUM_DP_TX_AUX_ERROR_MASK;
        break;
    case FDCDP_AUX_REPLY_TIMEOUT:
        irq_mask = FDpChannelRegRead(addr, PHYTIUM_DP_INTERRUPT_MASK);
        irq_mask &= ~PHYTIUM_DP_TX_AUX_TIMEOUT_MASK;
        break;
    default:
        break;
    }
    FDpChannelRegWrite(addr, PHYTIUM_DP_INTERRUPT_MASK, irq_mask);
}

void FDcDpInterruptHandler(s32 vector, void *args)
{
    FASSERT(args != NULL);
    FDcDp *instance = (FDcDp *)args;
    u32 hpd_status = 0;
    u32 sink_status = 0;
    u32 hpd_mask;
    u32 index ;

    for (index = 0; index < FDCDP_INSTANCE_NUM; index++)
    {
        uintptr addr = instance->dp_instance_p[index].config.dp_channe_base_addr;
        hpd_mask = FDpChannelRegRead(addr, PHYTIUM_DP_INTERRUPT_MASK);
        hpd_status = FDpChannelRegRead(addr, PHYTIUM_DP_INTERRUPT_RAW_STATUS);
        sink_status = FDpChannelRegRead(addr, PHYTIUM_DP_SINK_HPD_STATE);

        if (0 == (hpd_mask & PHYTIUM_DP_TX_HPD_EVENT_MASK))
        {
            if ((hpd_status & PHYTIUM_DP_TX_STATUS_HPD_EVENT) && (sink_status == 1))
            {
                FDCDP_CALL_INTR_EVENT_HANDLDER(instance, FDCDP_HPD_IRQ_CONNECTED, index);
            }
            if ((hpd_status & PHYTIUM_DP_TX_STATUS_HPD_EVENT) && (sink_status == 0))
            {
                FDCDP_CALL_INTR_EVENT_HANDLDER(instance, FDCDP_HPD_IRQ_DISCONNECTED, index);
            }
        }
        if (0 == (hpd_mask & PHYTIUM_DP_TX_AUX_TIMEOUT_MASK))
        {
            if ((hpd_status & PHYTIUM_DP_TX_STATUS_AUX_TIMEOUT) && (sink_status == 1))
            {
                FDCDP_CALL_INTR_EVENT_HANDLDER(instance, FDCDP_AUX_REPLY_TIMEOUT, index);
            }
        }
        if (0 == (hpd_mask & PHYTIUM_DP_TX_AUX_ERROR_MASK))
        {
            if ((hpd_status & PHYTIUM_DP_TX_STATUS_AUX_ERROR) && (sink_status == 1))
            {
                FDCDP_CALL_INTR_EVENT_HANDLDER(instance, FDCDP_AUX_REPLY_ERROR, index);
            }
        }
    }
}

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
 * FilePath: ft_can_intr.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 08:29:10
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */


#include "ft_can.h"
#include "ft_can_hw.h"
#include "ft_assert.h"
#include "ft_types.h"

FError FCanSetHandler(FCan *instance_p, u32 handler_type, void *irq_callback_func, void *irq_callback_ref)
{
    FError status = FCAN_SUCCESS;
    FASSERT(instance_p != NULL);
    FASSERT(instance_p->is_ready == FT_COMPONENT_IS_READY);
    switch (handler_type)
    {
    case FCAN_HANDLER_SEND:
        instance_p->send_handler = irq_callback_func;
        instance_p->send_ref = irq_callback_ref;
        break;
    case FCAN_HANDLER_RECV:
        instance_p->recv_handler = irq_callback_func;
        instance_p->recv_ref = irq_callback_ref;
        break;
    case FCAN_HANDLER_ERROR:
        instance_p->error_handler = irq_callback_func;
        instance_p->error_ref = irq_callback_ref;
        break;
    default:
        status = FCAN_FAILURE;
    }

    return status;
}

/**
 * @name: FCanTxInterrupt
 * @msg: Tx Done Isr
 * @param {FCan} *instance_p
 */
static void FCanTxInterrupt(FCan *instance_p)
{
    FCanConfig *config_p = &instance_p->config;
    FCAN_SETBIT(config_p->base_address, FCAN_INTR_OFFSET, FCAN_INTR_TEIC_MASK | FCAN_INTR_REIC_MASK);

    FCAN_CLEARBIT(config_p->base_address, FCAN_CTRL_OFFSET, FCAN_CTRL_XFER_MASK);
    FCAN_SETBIT(config_p->base_address, FCAN_CTRL_OFFSET, FCAN_CTRL_TXREQ_MASK);
    FCAN_SETBIT(config_p->base_address, FCAN_CTRL_OFFSET, FCAN_CTRL_XFER_MASK);

    if (instance_p->send_handler)
    {
        instance_p->send_handler(instance_p->send_ref);
    }
}

static void FCanErrorInterrupt(FCan *instance_p, u32 isr)
{
    u32 txerr = 0, rxerr = 0;
    FCanConfig *config_p = &instance_p->config;

    rxerr = FCAN_READREG(config_p->base_address, FCAN_ERR_CNT_OFFSET) & FCAN_ERR_CNT_RFN_MASK;
    txerr = (FCAN_READREG(config_p->base_address, FCAN_ERR_CNT_OFFSET) & FCAN_ERR_CNT_TFN_MASK) >> FCAN_ERR_CNT_TFN_SHIFT;

    if (instance_p->error_handler)
    {
        instance_p->error_handler(instance_p->error_ref, isr, txerr, rxerr);
    }
}

static void FCanRxInterrupt(FCan *instance_p)
{
    if (instance_p->recv_handler)
    {
        instance_p->recv_handler(instance_p->recv_ref);
    }
}

void FCanIntrHandler(void *instance_ptr)
{
    u32 irq_status;
    FCan *instance_p = (FCan *)instance_ptr;
    FCanConfig *config_p;
    FASSERT(instance_p != NULL);
    FASSERT(instance_p->is_ready == FT_COMPONENT_IS_READY);
    config_p = &instance_p->config;
    irq_status = FCAN_READREG(config_p->base_address, FCAN_INTR_OFFSET);

    if (0 == irq_status)
    {
        return;
    }

    /* Check for the type of error interrupt and Processing it */
    if (irq_status & FCAN_INTR_TEIS_MASK)
    {
        irq_status &= ~FCAN_INTR_REIS_MASK;
        FCanTxInterrupt(instance_p);
    }

    if (irq_status & (FCAN_INTR_EIS_MASK | FCAN_INTR_RFIS_MASK |
                      FCAN_INTR_BOIS_MASK | FCAN_INTR_PEIS_MASK | FCAN_INTR_PWIS_MASK))
    {
        FCAN_SETBIT(config_p->base_address, FCAN_INTR_OFFSET, (FCAN_INTR_EIC_MASK | FCAN_INTR_RFIC_MASK | FCAN_INTR_BOIC_MASK | FCAN_INTR_PEIC_MASK | FCAN_INTR_PWIC_MASK));
        FCanErrorInterrupt(instance_p, irq_status);
    }

    if (irq_status & FCAN_INTR_REIS_MASK)
    {
        FCAN_SETBIT(config_p->base_address, FCAN_INTR_OFFSET, FCAN_INTR_REIE_MASK);
        FCanRxInterrupt(instance_p);
        FCAN_SETBIT(config_p->base_address, FCAN_INTR_OFFSET, FCAN_INTR_REIC_MASK);
        FCAN_SETBIT(config_p->base_address, FCAN_INTR_OFFSET, FCAN_INTR_REIE_MASK);
    }
}

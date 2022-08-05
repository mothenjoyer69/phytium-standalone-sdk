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
 * FilePath: fcan_intr.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 08:29:10
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include "interrupt.h"
#include "fcan.h"
#include "fcan_hw.h"
#include "ft_assert.h"
#include "ft_types.h"
#include "ft_debug.h"

#define FT_CAN_DEBUG_TAG "FT_CAN_INTR"
#define FCAN_DEBUG(format, ...) FT_DEBUG_PRINT_D(FT_CAN_DEBUG_TAG, format, ##__VA_ARGS__)
#define FCAN_INFO(format, ...) FT_DEBUG_PRINT_I(FT_CAN_DEBUG_TAG, format, ##__VA_ARGS__)
#define FCAN_WARN(format, ...) FT_DEBUG_PRINT_W(FT_CAN_DEBUG_TAG, format, ##__VA_ARGS__)
#define FCAN_ERROR(format, ...) FT_DEBUG_PRINT_E(FT_CAN_DEBUG_TAG, format, ##__VA_ARGS__)

#define FCAN_CALL_INTR_EVENT_HANDLDER(instance_p, event) \
	if (instance_p->event_handler[event])                 \
		instance_p->event_handler[event](instance_p->event_param[event])

/**
 * @name: FCanInterruptMask
 * @msg: diable can interrupt
 * @param {FCanCtrl} *pctrl, instance of FCAN controller.
 * @return err code information, FCAN_SUCCESS indicates success，others indicates failed
 */
FError FCanInterruptMask(FCanCtrl *pctrl)
{
    FASSERT(pctrl != NULL);

    FCanConfig *pconfig = &pctrl->config;

    InterruptMask(pconfig->irq_num);

    return FCAN_SUCCESS;
}

/**
 * @name: FCanInterruptUmask
 * @msg: enable can interrupt
 * @param {FCanCtrl} *pctrl, instance of FCAN controller.
 * @return err code information, FCAN_SUCCESS indicates success，others indicates failed
 */
FError FCanInterruptUmask(FCanCtrl *pctrl)
{
    FASSERT(pctrl != NULL);

    FCanConfig *pconfig = &pctrl->config;

    InterruptUmask(pconfig->irq_num);

    return FCAN_SUCCESS;
}


/**
 * @name: FCanRegisterInterruptHandler
 * @msg: register FCanCtrl interrupt handler function
 * @param {FCanCtrl} *instance_p, pointer to the Can instance
 * @param {FCanIntrEventType} event_type, interrupt event type
 * @param {FCanIntrEventHandler} handler, interrupt event handler
 * @param {void} *param, contains a pointer to the driver instance
 * @return {*}
 */
void FCanRegisterInterruptHandler(FCanCtrl *instance_p, FCanIntrEventType event_type, 
                                    FCanIntrEventHandler handler, void *param)
{
    FASSERT(instance_p);
    FASSERT(event_type < FCAN_INTR_EVENT_NUM);
    instance_p->event_handler[event_type] = handler;
	instance_p->event_param[event_type] = param;
}

/**
 * @name: FCanIntrHandler
 * @msg:  This function is the interrupt handler for the driver.
 *          It must be connected to an interrupt system by the application such that it
 *          can be called when an interrupt occurs.
 * @param vector Irq num, Don't need attention.
 * @param args  contains a pointer to the driver instance
 * @return {*}
 */
void FCanIntrHandler(s32 vector, void *args)
{
    u32 irq_status;
    FCanCtrl *instance_p = (FCanCtrl *)args;
    FCanConfig *config_p;
    FASSERT(instance_p != NULL);
    FASSERT(instance_p->is_ready == FT_COMPONENT_IS_READY);
    config_p = &instance_p->config;
    irq_status = FCAN_READ_REG32(config_p->base_address, FCAN_INTR_OFFSET);

    if (0 == irq_status)
    {
        return;
    }

    /* Check for the type of error interrupt and Processing it */
    if (irq_status & FCAN_INTR_TEIS_MASK)
    {
        irq_status &= ~FCAN_INTR_REIS_MASK;
        FCAN_SETBIT(config_p->base_address, FCAN_INTR_OFFSET, 
                        FCAN_INTR_TEIC_MASK | FCAN_INTR_REIC_MASK);
        FCAN_CLEARBIT(config_p->base_address, FCAN_CTRL_OFFSET, FCAN_CTRL_XFER_MASK);
        FCAN_SETBIT(config_p->base_address, FCAN_CTRL_OFFSET, FCAN_CTRL_TXREQ_MASK);
        FCAN_SETBIT(config_p->base_address, FCAN_CTRL_OFFSET, FCAN_CTRL_XFER_MASK);

        FCAN_CALL_INTR_EVENT_HANDLDER(instance_p, FCAN_INTR_EVENT_SEND);
    }

    if (irq_status & (FCAN_INTR_EIS_MASK | FCAN_INTR_RFIS_MASK | FCAN_INTR_TFIS_MASK |
                      FCAN_INTR_BOIS_MASK | FCAN_INTR_PEIS_MASK | FCAN_INTR_PWIS_MASK))
    {
        FCAN_CALL_INTR_EVENT_HANDLDER(instance_p, FCAN_INTR_EVENT_ERROR);
        
        FCAN_SETBIT(config_p->base_address, FCAN_INTR_OFFSET, 
            (FCAN_INTR_EIC_MASK | FCAN_INTR_RFIC_MASK | FCAN_INTR_BOIC_MASK | 
                FCAN_INTR_PEIC_MASK | FCAN_INTR_PWIC_MASK));

        /* Check for rx fifo full interrupt and output error information */
        if (irq_status & FCAN_INTR_RFIS_MASK) 
        {
            FCAN_ERROR("rx_fifo is full!!!");
            /* disable rx fifo full interrupt */
            FCAN_CLEARBIT(config_p->base_address, FCAN_INTR_OFFSET, FCAN_INTR_RFIE_MASK);
        }

        if (irq_status & FCAN_INTR_TFIS_MASK) 
        {
            FCAN_ERROR("tx_fifo is empty!!!");
            /* disable tx fifo empty interrupt */
            FCAN_CLEARBIT(config_p->base_address, FCAN_INTR_OFFSET, FCAN_INTR_TFIE_MASK);
        }
    }

    if (irq_status & FCAN_INTR_REIS_MASK)
    {
        FCAN_SETBIT(config_p->base_address, FCAN_INTR_OFFSET, FCAN_INTR_REIE_MASK);
        FCAN_SETBIT(config_p->base_address, FCAN_INTR_OFFSET, FCAN_INTR_REIC_MASK);
        FCAN_SETBIT(config_p->base_address, FCAN_INTR_OFFSET, FCAN_INTR_REIE_MASK);
        FCAN_CALL_INTR_EVENT_HANDLDER(instance_p, FCAN_INTR_EVENT_RECV);
    }
}

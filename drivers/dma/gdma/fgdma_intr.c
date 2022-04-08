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
 * FilePath: fgdma_intr.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-25 11:43:53
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include "fgdma.h"
#include "fgdma_hw.h"
#include "ft_debug.h"
#define FGDMA_IRQ_DEBUG_TAG "FGDMA_IRQ"
#define FGDMA_IRQ_ERROR(format, ...) FT_DEBUG_PRINT_E(FGDMA_IRQ_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGDMA_IRQ_DEBUG_I(format, ...) FT_DEBUG_PRINT_I(FGDMA_IRQ_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGDMA_IRQ_DEBUG_W(format, ...) FT_DEBUG_PRINT_W(FGDMA_IRQ_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGDMA_IRQ_DEBUG_E(format, ...) FT_DEBUG_PRINT_E(FGDMA_IRQ_DEBUG_TAG, format, ##__VA_ARGS__)

void FGdmaIrqHandler(s32 vector, void *args)
{
    FGdma *instance_p = (FGdma *)args;
    u32 reg_value, chan_reg_value;
    u32 i;

    reg_value = FGDMA_READREG(instance_p->config.base_address, FGDMA_GLOBAL_INTR_STATE_OFFSET);
    /* Disable DMAC inerrupts. We'll enable them after processing chanels */
    FGdmaIrqDisable(instance_p);
    for (i = 0; i < FGDMA_CHANNEL_MAX_NUM; i++)
    {
        if (!(reg_value & BIT(i)))
        {
            continue;
        }

        chan_reg_value = FGDMA_READREG(instance_p->config.dma_channel_config[i].dma_channel_addr,
                                       FGDMA_CHX_INT_STATE_OFFSET);
        chan_reg_value &= FGDMA_CHX_INT_STATE_ALL_MASK;
        FGDMA_WRITEREG(instance_p->config.dma_channel_config[i].dma_channel_addr,
                       FGDMA_CHX_INT_STATE_OFFSET,
                       FGDMA_CHX_INT_STATE_TRANS_END_MASK);

        if (chan_reg_value & FGDMA_CHX_INT_STATE_TRANS_END_MASK)
        {
            if (instance_p->irq_status_cb)
                instance_p->irq_status_cb(FGDMA_IRQ_STATUS_TRANS_END, instance_p->irq_status_args);
        }
        else if (chan_reg_value & FGDMA_CHX_INT_STATE_BDL_END_MASK)
        {
            if (instance_p->irq_status_cb)
                instance_p->irq_status_cb(FGDMA_IRQ_STATUS_BDL_END, instance_p->irq_status_args);
            FGDMA_IRQ_DEBUG_E("----dma not completed. bdl end. chan_status: %x\n",
                              chan_reg_value);
        }
        else if (chan_reg_value & FGDMA_CHX_INT_STATE_BUSY_MASK)
        {
            if (instance_p->irq_status_cb)
                instance_p->irq_status_cb(FGDMA_IRQ_STATUS_BUSY, instance_p->irq_status_args);
            FGDMA_IRQ_DEBUG_E("----dma not completed. status busy. chan_status: %x\n",
                              chan_reg_value);
        }
        else if (chan_reg_value & FGDMA_CHX_INT_STATE_FIFO_EMPTY_MASK)
        {
            if (instance_p->irq_status_cb)
                instance_p->irq_status_cb(FGDMA_IRQ_STATUS_FIFO_EMPTY, instance_p->irq_status_args);
            FGDMA_IRQ_DEBUG_E("----dma not completed. fifo empty. chan_status: %x\n",
                              chan_reg_value);
        }
        else if (chan_reg_value & FGDMA_CHX_INT_STATE_FIFO_FULL_MASK)
        {
            if (instance_p->irq_status_cb)
                instance_p->irq_status_cb(FGDMA_IRQ_STATUS_FIFO_FULL, instance_p->irq_status_args);
            FGDMA_IRQ_DEBUG_E("----dma not completed. fifo full. chan_status: %x\n",
                              chan_reg_value);
        }
        else
        {
            if (instance_p->irq_status_cb)
                instance_p->irq_status_cb(FGDMA_IRQ_STATUS_OTHER, instance_p->irq_status_args);
            FGDMA_IRQ_DEBUG_E("----dma not completed. chan_status: %x\n",
                              chan_reg_value);
        }
    }
    FGdmaIrqEnable(instance_p);
}

FError FGdmaIrqSetHandler(FGdma *instance_p, void *func_pointer, void *call_back_ref)
{
    FError status;
    FASSERT(instance_p != NULL);
    FASSERT(func_pointer != NULL);
    FASSERT(instance_p->is_ready == (u32)FT_COMPONENT_IS_READY);
    instance_p->irq_status_cb = (FGdmaChxIrqStatus)func_pointer;
    instance_p->irq_status_args = call_back_ref;
    return FT_SUCCESS;
}
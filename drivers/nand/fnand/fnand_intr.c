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
 * FilePath: fnand_intr.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 08:56:46
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */


#include "fnand.h"
#include "fnand_hw.h"
#include "ft_assert.h"
#include "ft_error_code.h"
#include "ft_debug.h"
#define FNAND_INTR_DEBUG_TAG "FNAND_INTR"
#define FNAND_INTR_ERROR(format, ...) FT_DEBUG_PRINT_E(FNAND_INTR_DEBUG_TAG, format, ##__VA_ARGS__)
#define FNAND_INTR_DEBUG_I(format, ...) FT_DEBUG_PRINT_I(FNAND_INTR_DEBUG_TAG, format, ##__VA_ARGS__)
#define FNAND_INTR_DEBUG_W(format, ...) FT_DEBUG_PRINT_W(FNAND_INTR_DEBUG_TAG, format, ##__VA_ARGS__)
#define FNAND_INTR_DEBUG_E(format, ...) FT_DEBUG_PRINT_E(FNAND_INTR_DEBUG_TAG, format, ##__VA_ARGS__)

void FNandIrqEnable(FNand *instance_p, u32 int_mask)
{
    u32 reg_value;
    FASSERT(instance_p != NULL);
    FASSERT(instance_p->is_ready == FT_COMPONENT_IS_READY);
    FNandConfig *config_p;
    config_p = &instance_p->config;

    FNAND_CLEARBIT(config_p->base_address, FNAND_INTRMASK_OFFSET, int_mask);
}

void FNandIrqDisable(FNand *instance_p, u32 int_mask)
{
    u32 reg_value;
    FASSERT(instance_p != NULL);
    FASSERT(instance_p->is_ready == FT_COMPONENT_IS_READY);
    FNandConfig *config_p;
    config_p = &instance_p->config;

    FNAND_SETBIT(config_p->base_address, FNAND_INTRMASK_OFFSET, int_mask);
}

FError FNandSetHandler(FNand *instance_p, u32 handler_type,
                       void *func_pointer, void *call_back_ref)
{
    FError status;
    FASSERT(instance_p != NULL);
    FASSERT(func_pointer != NULL);
    FASSERT(instance_p->is_ready == (u32)FT_COMPONENT_IS_READY);

    switch (handler_type)
    {
    case FNAND_CMD_FINISH_END_SELECT:
        status = (FT_SUCCESS);
        instance_p->cmd_finish_irq_callback = ((FNandIrqCallBack)(void *)func_pointer);
        instance_p->finish_irq_args = call_back_ref;
        break;
    case FNAND_NAND_FINISH_END_SELECT:
        status = (FT_SUCCESS);
        instance_p->nand_finish_irq_callback = ((FNandIrqCallBack)(void *)func_pointer);
        instance_p->nand_finish_irq_args = call_back_ref;
        break;
    case FNAND_ERR_ECC_SELECT:
        status = (FT_SUCCESS);
        instance_p->error_ecc_irq_callback = ((FNandIrqCallBack)(void *)func_pointer);
        instance_p->error_ecc_irq_args = call_back_ref;
        break;
    case FNAND_OTHER_SELECT:
        status = (FT_SUCCESS);
        instance_p->other_irq_callback = ((FNandIrqCallBack)(void *)func_pointer);
        instance_p->other_irq_args = call_back_ref;
        break;
    default:
        status = (FNAND_ERR_OPERATION);
        break;
    }
    return status;
}

void FNandIrqHandler(s32 vector, void *param)
{
    FNand *instance_p = (FNand *)param;
    FNandConfig *config_p;
    u32 status;
    u32 en_irq;
    (void)vector;
    FASSERT(instance_p != NULL);
    FASSERT(instance_p->is_ready == FT_COMPONENT_IS_READY);
    config_p = &instance_p->config;

    status = FNAND_READREG(config_p->base_address, FNAND_INTR_OFFSET);
    en_irq = (~FNAND_READREG(config_p->base_address, FNAND_INTRMASK_OFFSET)) & FNAND_INTRMASK_ALL_INT_MASK;

    if ((status & en_irq) == 0)
    {
        FNAND_INTR_DEBUG_E("No irq exit");
        return;
    }

    FNandIrqDisable(instance_p, status & FNAND_INTRMASK_ALL_INT_MASK);
    FNAND_WRITEREG(config_p->base_address, 0xfd0, 0);

    if (status & (FNAND_INTR_CMD_FINISH_MASK | FNAND_INTR_DMA_FINISH_MASK))
    {
        FNAND_WRITEREG(config_p->base_address, FNAND_INTR_OFFSET, status);
        if (instance_p->cmd_finish_irq_callback)
        {
            instance_p->cmd_finish_irq_callback(instance_p->finish_irq_args);
        }
    }
    else if (status & (FNAND_INTR_FIFO_TIMEOUT_MASK | FNAND_INTR_PGFINISH_MASK))
    {
        FNAND_WRITEREG(config_p->base_address, FNAND_INTR_OFFSET, status);
        if (instance_p->nand_finish_irq_callback)
        {
            instance_p->nand_finish_irq_callback(instance_p->nand_finish_irq_args);
        }
    }
    else if (status & FNAND_INTR_ECC_ERR_MASK)
    {
        FNAND_WRITEREG(config_p->base_address, FNAND_ERROR_CLEAR_OFFSET, FNAND_ERROR_CLEAR_ECC_ERR_CLR_MASK);
        FNAND_WRITEREG(config_p->base_address, FNAND_INTR_OFFSET, status);
        FNAND_WRITEREG(config_p->base_address, FNAND_FIFO_FREE_OFFSET, FNAND_FIFO_FREE_MASK);
        if (instance_p->error_ecc_irq_callback)
        {
            instance_p->error_ecc_irq_callback(instance_p->error_ecc_irq_args);
        }
    }
    else
    {
        FNAND_WRITEREG(config_p->base_address, FNAND_INTR_OFFSET, status);
        FNAND_INTR_DEBUG_I("status is %x ", status);
    }
}
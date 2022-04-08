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
 * FilePath: fgdma_hw.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 08:29:43
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */


#include "fgdma_hw.h"
#include "fgdma.h"
#include "fsleep.h"
#include "ft_assert.h"
#include "parameters.h"

void FGdmaDisabled(FGdma *instance_p)
{
    u32 reg_value;

    reg_value = FGDMA_READREG(instance_p->config.base_address, FGDMA_GLOBAL_CTL_OFFSET);
    reg_value &= ~FGDMA_GLOBAL_CTL_ENABLE_MASK;
    FGDMA_WRITEREG(instance_p->config.base_address, FGDMA_GLOBAL_CTL_OFFSET, reg_value);
}

void FGdmaEnable(FGdma *instance_p)
{
    u32 reg_value;
    reg_value = FGDMA_READREG(instance_p->config.base_address, FGDMA_GLOBAL_CTL_OFFSET);
    reg_value |= FGDMA_GLOBAL_CTL_ENABLE_MASK;
    FGDMA_WRITEREG(instance_p->config.base_address, FGDMA_GLOBAL_CTL_OFFSET, reg_value);
}

void FGdmaReset(FGdma *instance_p)
{
    u32 reg_value;
    reg_value = FGDMA_READREG(instance_p->config.base_address, FGDMA_GLOBAL_CTL_OFFSET);
    reg_value |= FGDMA_GLOBAL_CTL_SOFT_RESET_MASK;
    FGDMA_WRITEREG(instance_p->config.base_address, FGDMA_GLOBAL_CTL_OFFSET, reg_value);

    fsleep_microsec(10);
    reg_value &= ~FGDMA_GLOBAL_CTL_SOFT_RESET_MASK;
    FGDMA_WRITEREG(instance_p->config.base_address, FGDMA_GLOBAL_CTL_OFFSET, reg_value);
}

void FGdmaIrqEnable(FGdma *instance_p)
{
    u32 reg_value;
    FASSERT(instance_p != NULL);
    FASSERT(instance_p->is_ready == FT_COMPONENT_IS_READY);
    reg_value = FGDMA_READREG(instance_p->config.base_address, FGDMA_GLOBAL_INTR_CTRL_OFFSET);
    reg_value |= FGDMA_GLOBAL_CTRL_GLOBAL_INTR_ENABLE_MASK;
    FGDMA_WRITEREG(instance_p->config.base_address, FGDMA_GLOBAL_INTR_CTRL_OFFSET, reg_value);
}

void FGdmaIrqDisable(FGdma *instance_p)
{
    u32 reg_value;
    FASSERT(instance_p != NULL);
    FASSERT(instance_p->is_ready == FT_COMPONENT_IS_READY);
    reg_value = FGDMA_READREG(instance_p->config.base_address, FGDMA_GLOBAL_INTR_CTRL_OFFSET);
    reg_value &= ~FGDMA_GLOBAL_CTRL_GLOBAL_INTR_ENABLE_MASK;
    FGDMA_WRITEREG(instance_p->config.base_address, FGDMA_GLOBAL_INTR_CTRL_OFFSET, reg_value);
}

/* Channel */
void FGdmaChClkOn(FGdma *instance_p, FGdmaChIndex index)
{
    u32 reg_value;
    FASSERT(instance_p != NULL);
    FASSERT(instance_p->is_ready == FT_COMPONENT_IS_READY);
    FASSERT(index < FGDMA_CHANNEL_MAX_NUM);

    reg_value = FGDMA_READREG(instance_p->config.base_address, FGDMA_GLOBAL_CHANNEL_LOW_POWER_CONTROL_OFFSET);
    reg_value &= ~GENMASK(index, index);
    FGDMA_WRITEREG(instance_p->config.base_address, FGDMA_GLOBAL_CHANNEL_LOW_POWER_CONTROL_OFFSET, reg_value);
}

void FGdmaChClkOff(FGdma *instance_p, FGdmaChIndex index)
{
    u32 reg_value;
    FASSERT(instance_p != NULL);
    FASSERT(instance_p->is_ready == FT_COMPONENT_IS_READY);
    FASSERT(index < FGDMA_CHANNEL_MAX_NUM);

    reg_value = FGDMA_READREG(instance_p->config.base_address, FGDMA_GLOBAL_CHANNEL_LOW_POWER_CONTROL_OFFSET);
    reg_value |= GENMASK(index, index);
    FGDMA_WRITEREG(instance_p->config.base_address, FGDMA_GLOBAL_CHANNEL_LOW_POWER_CONTROL_OFFSET, reg_value);
}

void FGdmaChIrqDisable(FGdma *instance_p, FGdmaChIndex index)
{
    u32 reg_value;
    FASSERT(instance_p != NULL);
    FASSERT(instance_p->is_ready == FT_COMPONENT_IS_READY);
    FASSERT(index < FGDMA_CHANNEL_MAX_NUM);
    reg_value = FGDMA_READREG(instance_p->config.base_address, FGDMA_GLOBAL_INTR_CTRL_OFFSET);
    reg_value &= ~GENMASK(index, index);
    FGDMA_WRITEREG(instance_p->config.base_address, FGDMA_GLOBAL_INTR_CTRL_OFFSET, reg_value);
}

void FGdmaChIrqEnable(FGdma *instance_p, FGdmaChIndex index)
{
    u32 reg_value;
    FASSERT(instance_p != NULL);
    FASSERT(instance_p->is_ready == FT_COMPONENT_IS_READY);
    FASSERT(index < FGDMA_CHANNEL_MAX_NUM);

    FGDMA_WRITEREG(instance_p->config.dma_channel_config[index].dma_channel_addr, FGDMA_CHX_INT_CTRL_OFFSET, FGDMA_CHX_INT_CTRL_TRANS_END_ENABLE_MASK);

    reg_value = FGDMA_READREG(instance_p->config.base_address, FGDMA_GLOBAL_INTR_CTRL_OFFSET);
    reg_value |= GENMASK(index, index);
    FGDMA_WRITEREG(instance_p->config.base_address, FGDMA_GLOBAL_INTR_CTRL_OFFSET, reg_value);
}

void FGdmaChBdlIrqEnable(FGdma *instance_p, FGdmaChIndex index)
{
    u32 reg_value;
    FASSERT(instance_p != NULL);
    FASSERT(instance_p->is_ready == FT_COMPONENT_IS_READY);
    FASSERT(index < FGDMA_CHANNEL_MAX_NUM);

    FGDMA_WRITEREG(instance_p->config.dma_channel_config[index].dma_channel_addr, FGDMA_CHX_INT_CTRL_OFFSET, FGDMA_CHX_INT_CTRL_BDL_END_ENABLE_MASK);

    reg_value = FGDMA_READREG(instance_p->config.base_address, FGDMA_GLOBAL_INTR_CTRL_OFFSET);
    reg_value |= GENMASK(index, index);
    FGDMA_WRITEREG(instance_p->config.base_address, FGDMA_GLOBAL_INTR_CTRL_OFFSET, reg_value);
}

void FGdmaChIrqClear(FGdma *instance_p, FGdmaChIndex index)
{
    u32 reg_value;
    FASSERT(instance_p != NULL);
    FASSERT(instance_p->is_ready == FT_COMPONENT_IS_READY);
    FASSERT(index < FGDMA_CHANNEL_MAX_NUM);
    FGDMA_WRITEREG(instance_p->config.dma_channel_config[index].dma_channel_addr, FGDMA_CHX_INT_STATE_OFFSET, FGDMA_CHX_INT_CTRL_TRANS_END_ENABLE_MASK);
}

u32 FGdmaChIrqRead(FGdma *instance_p, FGdmaChIndex index)
{
    u32 reg_value;
    FASSERT(instance_p != NULL);
    FASSERT(instance_p->is_ready == FT_COMPONENT_IS_READY);
    FASSERT(index < FGDMA_CHANNEL_MAX_NUM);
    reg_value = FGDMA_READREG(instance_p->config.dma_channel_config[index].dma_channel_addr, FGDMA_CHX_INT_STATE_OFFSET);
    reg_value &= (0x1 << index);
    return reg_value;
}

u32 FGdmaChStatusRead(FGdma *instance_p, FGdmaChIndex index)
{
    u32 reg_value;
    FASSERT(instance_p != NULL);
    FASSERT(instance_p->is_ready == FT_COMPONENT_IS_READY);
    FASSERT(index < FGDMA_CHANNEL_MAX_NUM);
    reg_value = FGDMA_READREG(instance_p->config.dma_channel_config[index].dma_channel_addr, FGDMA_CHX_INT_STATE_OFFSET);
    reg_value &= 0x1f;
    return reg_value;
}

void FGdmaChDisable(FGdma *instance_p, FGdmaChIndex index)
{
    u32 reg_value;
    FASSERT(instance_p != NULL);
    FASSERT(instance_p->is_ready == FT_COMPONENT_IS_READY);
    FASSERT(index < FGDMA_CHANNEL_MAX_NUM);
    reg_value = FGDMA_READREG(instance_p->config.dma_channel_config[index].dma_channel_addr, FGDMA_CHX_CTL_OFFSET);
    reg_value &= ~FGDMA_CHX_CTL_ENABLE_MASK;
    FGDMA_WRITEREG(instance_p->config.dma_channel_config[index].dma_channel_addr, FGDMA_CHX_CTL_OFFSET, reg_value);
}

void FGdmaChReset(FGdma *instance_p, FGdmaChIndex index)
{
    u32 reg_value;
    FASSERT(instance_p != NULL);
    FASSERT(instance_p->is_ready == FT_COMPONENT_IS_READY);
    FASSERT(index < FGDMA_CHANNEL_MAX_NUM);
    reg_value = FGDMA_READREG(instance_p->config.dma_channel_config[index].dma_channel_addr, FGDMA_CHX_CTL_OFFSET);
    reg_value &= ~FGDMA_CHX_CTL_SOFT_RESET_MASK;
    FGDMA_WRITEREG(instance_p->config.dma_channel_config[index].dma_channel_addr, FGDMA_CHX_CTL_OFFSET, reg_value);

    fsleep_microsec(10);
    reg_value &= ~FGDMA_CHX_CTL_SOFT_RESET_MASK;
    FGDMA_WRITEREG(instance_p->config.dma_channel_config[index].dma_channel_addr, FGDMA_CHX_CTL_OFFSET, reg_value);
}

void FGdmaChEnable(FGdma *instance_p, FGdmaChIndex index)
{
    u32 reg_value;
    FASSERT(instance_p != NULL);
    FASSERT(instance_p->is_ready == FT_COMPONENT_IS_READY);
    FASSERT(index < FGDMA_CHANNEL_MAX_NUM);
    reg_value = FGDMA_READREG(instance_p->config.dma_channel_config[index].dma_channel_addr, FGDMA_CHX_CTL_OFFSET);
    reg_value |= FGDMA_CHX_CTL_ENABLE_MASK;
    FGDMA_WRITEREG(instance_p->config.dma_channel_config[index].dma_channel_addr, FGDMA_CHX_CTL_OFFSET, reg_value);
}

void FGdmaHwInit(FGdma *instance_p)
{
    u32 reg_value;
    u32 i;
    FASSERT(instance_p != NULL);
    FASSERT(instance_p->is_ready == FT_COMPONENT_IS_READY);

    FGdmaDisabled(instance_p);
    FGdmaReset(instance_p);

    FGdmaIrqEnable(instance_p);
    FGdmaEnable(instance_p);
    for (i = 0; i < FGDMA_CHANNEL_MAX_NUM; i++)
    {
        FGdmaChDisable(instance_p, i);
        FGdmaChIrqDisable(instance_p, i);
        FGdmaChReset(instance_p, i);
    }
}
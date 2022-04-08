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
 * FilePath: fgdma_option.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 08:30:29
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include "fgdma.h"
#include "fgdma_hw.h"

FError FGdmaSetOption(FGdma *instance_p, u32 options)
{
    u32 reg_value;
    FASSERT(instance_p != NULL);
    FASSERT(instance_p->is_ready == FT_COMPONENT_IS_READY);

    switch (options)
    {
    case FGDMA_OP_WRITE_QOS_MODE:
        reg_value = FGDMA_READREG(instance_p->config.base_address, FGDMA_GLOBAL_CTL_OFFSET);
        reg_value |= FGDMA_GLOBAL_CTL_WR_ARB_MASK;
        FGDMA_WRITEREG(instance_p->config.base_address, FGDMA_GLOBAL_CTL_OFFSET, reg_value);
        break;
    case FGDMA_OP_READ_QOS_MODE:
        reg_value = FGDMA_READREG(instance_p->config.base_address, FGDMA_GLOBAL_CTL_OFFSET);
        reg_value |= FGDMA_GLOBAL_CTL_RD_ARB_MASK;
        FGDMA_WRITEREG(instance_p->config.base_address, FGDMA_GLOBAL_CTL_OFFSET, reg_value);
        break;
    default:
        return FGMDA_ERR_OP;
    }

    return FT_SUCCESS;
}

FError FGdmaClearOption(FGdma *instance_p, u32 options)
{
    u32 reg_value;
    FASSERT(instance_p != NULL);
    FASSERT(instance_p->is_ready == FT_COMPONENT_IS_READY);

    switch (options)
    {
    case FGDMA_OP_WRITE_QOS_MODE:
        reg_value = FGDMA_READREG(instance_p->config.base_address, FGDMA_GLOBAL_CTL_OFFSET);
        reg_value &= ~FGDMA_GLOBAL_CTL_WR_ARB_MASK;
        FGDMA_WRITEREG(instance_p->config.base_address, FGDMA_GLOBAL_CTL_OFFSET, reg_value);
        break;
    case FGDMA_OP_READ_QOS_MODE:
        reg_value = FGDMA_READREG(instance_p->config.base_address, FGDMA_GLOBAL_CTL_OFFSET);
        reg_value &= ~FGDMA_GLOBAL_CTL_RD_ARB_MASK;
        FGDMA_WRITEREG(instance_p->config.base_address, FGDMA_GLOBAL_CTL_OFFSET, reg_value);
        break;
    default:
        return FGMDA_ERR_OP;
    }

    return FT_SUCCESS;
}

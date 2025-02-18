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
 * FilePath: fmhu_intr.c
 * Date: 2022-12-29 16:42:08
 * LastEditTime: 2022-12-29 16:42:08
 * Description:  This file is for intr mode
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 0.0.1 liushengming 2022/12/29 create file
 */

#include "fmhu_hw.h"
#include "fmhu.h"
#include "fdebug.h"



#define FMHU_INTR_DEBUG_TAG "FMHU_INTR"
#define FMHU_INTR_ERROR(format, ...)   FT_DEBUG_PRINT_E(FMHU_INTR_DEBUG_TAG, format, ##__VA_ARGS__)
#define FMHU_INTR_WARN(format, ...)   FT_DEBUG_PRINT_W(FMHU_INTR_DEBUG_TAG, format, ##__VA_ARGS__)
#define FMHU_INTR_INFO(format, ...)    FT_DEBUG_PRINT_I(FMHU_INTR_DEBUG_TAG, format, ##__VA_ARGS__)
#define FMHU_INTR_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FMHU_INTR_DEBUG_TAG, format, ##__VA_ARGS__)

/**
 * @name: FMhuGetChanIntrMask
 * @msg: get channel interrupt status
 * @param {FScmiMhu *instance_p} instance pointer
 * @return {u32} channel interrupt status
 */
u32 FMhuGetChanIntrMask(FScmiMhu *instance_p)
{
    u32 status = 0;

    status = FMHU_READ_INT_MASK(instance_p->mhu.config.base_addr);

    return status;
}

/**
 * @name: FMhuSetChanIntrMask
 * @msg: set channel interrupt status
 * @param {FScmiMhu *instance_p} instance pointer
 * @param {u32} status channel interrupt status
 * @return {void} 
 */
void FMhuSetChanIntrMask(FScmiMhu *instance_p, u32 status)
{
    FMHU_WRITE_INT_MASK(instance_p->mhu.config.base_addr, status);
    return;
}

/**
 * @name: FMhuIntrHandler
 * @msg: interrupt handler
 * @param {FScmiMhu *instance_p} instance pointer
 * @return {void} 
 */
void FMhuIntrHandler(FScmiMhu *instance_p)
{
    FASSERT(instance_p!= NULL);
    u32 status = 0;
 
    status = FMHU_READ_SE_STAT(instance_p->mhu.config.base_addr);

    if (!status)
    {
        /* code */
        FMHU_INTR_ERROR("FMhuIntrHandler: status is 0x%x\n", status);
        return;
    }
    
    /*receive data*/
    FMHU_INTR_ERROR("FMhuIntrHandler: receive data.");
    FMHU_WRITE_SE_CLR(instance_p->mhu.config.base_addr, status);
    return;
}
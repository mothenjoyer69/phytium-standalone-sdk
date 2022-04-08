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
 * FilePath: fgmac_intr.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 08:32:01
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */


/***************************** Include Files *********************************/

#include "fgmac.h"
#include "fgmac_hw.h"

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/
#define FGMAC_CALL_EVT_HANDLER(instance_p, evt)    \
    {\
        if (NULL != (instance_p)->evt_handler[(evt)]) \
        {                                        \
            (instance_p)->evt_handler[evt]((void *)(instance_p));  \
        }\
    }

/************************** Variable Definitions *****************************/

/************************** Function Prototypes ******************************/

/**
 * @name: FGmacInterruptHandler
 * @msg: FGMAC中断处理函数
 * @return {*}
 * @param {s32} vector, 中断向量号，此处没有用到
          {void} *param, 中断输入参数，此处传入的是FGMAC的驱动控制数据
 * @note 此函数运行在中断上下文
 */
void FGmacInterruptHandler(s32 vector, void *param)
{
    FASSERT(param);
    (void)vector;
    FGmac *instance_p = (FGmac *)param;
    uintptr base_addr = instance_p->config.base_addr;
    u32 dma_status = FGMAC_READ_REG32(base_addr, FGMAC_DMA_STATUS_OFFSET);

    /************ dma interrupt **************/
    if (FGMAC_DMA_STATUS_GLI & dma_status)
    {
        FGMAC_CALL_EVT_HANDLER(instance_p, FGMAC_PHY_STATUS_EVT);
    }

    if (FGMAC_DMA_STATUS_RI & dma_status) 
    {
        FGMAC_CALL_EVT_HANDLER(instance_p, FGMAC_RX_COMPLETE_EVT);
        FGMAC_SET_REG32(base_addr, FGMAC_DMA_STATUS_OFFSET, FGMAC_DMA_STATUS_RI); /* write to clear */
    }

    if (FGMAC_DMA_STATUS_TI & dma_status)
    {
        FGMAC_CALL_EVT_HANDLER(instance_p, FGMAC_TX_COMPLETE_EVT);
        FGMAC_SET_REG32(base_addr, FGMAC_DMA_STATUS_OFFSET, FGMAC_DMA_STATUS_TI); /* write to clear */
    }

    FGMAC_SET_REG32(base_addr, FGMAC_DMA_STATUS_OFFSET, FGMAC_DMA_STATUS_NIS); /* write to clear */

    if (FGMAC_DMA_STATUS_AIS & dma_status)
    {
        FGMAC_CALL_EVT_HANDLER(instance_p, FGMAC_DMA_ERR_EVT);
        FGMAC_SET_REG32(base_addr, FGMAC_DMA_STATUS_OFFSET, FGMAC_DMA_STATUS_CLR_ABLE);        
    }

    /************ gmac interrupt **************/
    if (FGMAC_ISR_STATUS_RSIS & FGMAC_READ_REG32(base_addr, FGMAC_INTR_STATUS_OFFSET))
    {
        FGMAC_CALL_EVT_HANDLER(instance_p, FGMAC_LINK_STATUS_EVT);
    }

    return;
}

/**
 * @name: FGmacRegisterEvtHandler
 * @msg: 注册FGMAC中断事件响应函数
 * @return {*}
 * @param {FGmac} *instance_p 驱动控制数据
 * @param {u32} evt 中断事件类型
 * @param {FGmacEvtHandler} handler 中断事件响应函数
 * @note 注册的函数handler会在中断上下文执行
 */
void FGmacRegisterEvtHandler(FGmac *instance_p, u32 evt, FGmacEvtHandler handler)
{
    FASSERT((NULL != instance_p) && (FGMAC_INTR_EVT_NUM > evt));
    instance_p->evt_handler[evt] = handler;
}

/**
 * @name: FGmacSetInterruptMask
 * @msg: 设置FGMAC中断屏蔽位
 * @return {*}
 * @param {FGmac} *instance_p 驱动控制数据
 * @param {u32} intr_type 中断类型 GMAC中断/DMA中断
 * @param {u32} mask 中断屏蔽标志位
 * @param {boolean} enable TRUE: 使能中断，FALSE: 去使能中断
 * @note 在FGMAC驱动初始化成功后调用此函数
 */
void FGmacSetInterruptMask(FGmac *instance_p, u32 intr_type, u32 mask, boolean enable)
{
    FASSERT(instance_p);
    FASSERT(FGMAC_MAX_INTR_TYPE > intr_type);
    u32 cur_mask = FGmacGetInterruptMask(instance_p, intr_type);
    uintptr base_addr = instance_p->config.base_addr;

    if (FGMAC_CTRL_INTR == intr_type)
    {
        /* 置 1 时, 禁止该位对应的中断信号 */
        if (TRUE == enable)
            cur_mask &= (~mask);
        else
            cur_mask |= mask;

        FGMAC_WRITE_REG32(base_addr, FGMAC_INTR_MASK_OFFSET, cur_mask);
    }
    else
    {
        /* 置 1 时, 使能该位对应的中断信号 */
        if (TRUE == enable)
            cur_mask |= mask;
        else
            cur_mask &= (~mask);

        FGMAC_WRITE_REG32(base_addr, FGMAC_DMA_INTR_OFFSET, cur_mask);
    }

    return;
}

/**
 * @name: FGmacGetInterruptMask
 * @msg: 获取当前FGMAC中断屏蔽位
 * @return {u32} 中断屏蔽位
 * @param {FGmac} *instance_p 驱动控制数据
 * @param {u32} intr_type 中断类型 GMAC中断/DMA中断
 * @note 在FGMAC驱动初始化成功后调用此函数
 */
u32 FGmacGetInterruptMask(FGmac *instance_p, u32 intr_type)
{
    FASSERT(instance_p);
    FASSERT(FGMAC_MAX_INTR_TYPE > intr_type);
    u32 mask = 0;
    uintptr base_addr = instance_p->config.base_addr;

    if (FGMAC_CTRL_INTR == intr_type)
        mask = FGMAC_READ_REG32(base_addr, FGMAC_INTR_MASK_OFFSET);
    else
        mask = FGMAC_READ_REG32(base_addr, FGMAC_DMA_INTR_OFFSET);

    return mask;    
}
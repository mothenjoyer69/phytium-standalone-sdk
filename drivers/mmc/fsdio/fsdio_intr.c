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
 * FilePath: fsdio_intr.c
 * Date: 2022-06-01 15:08:58
 * LastEditTime: 2022-06-01 15:08:58
 * Description:  This files is for SDIO interrupt related function implementation
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.1   zhugengyu  2022/6/6     modify according to tech manual.
 */
/***************************** Include Files *********************************/

#include "ft_io.h"
#include "ft_debug.h"
#include "ft_assert.h"
#include "ft_types.h"

#include "fsdio_hw.h"
#include "fsdio.h"

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/
#define FSDIO_DEBUG_TAG "FSDIO-INTR"
#define FSDIO_ERROR(format, ...)   FT_DEBUG_PRINT_E(FSDIO_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSDIO_WARN(format, ...)    FT_DEBUG_PRINT_W(FSDIO_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSDIO_INFO(format, ...)    FT_DEBUG_PRINT_I(FSDIO_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSDIO_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FSDIO_DEBUG_TAG, format, ##__VA_ARGS__)

#define FSDIO_CALL_EVT_HANDLER(instance_p, evt)                   \
    if (instance_p->evt_handlers[evt])                            \
    {                                                             \
        instance_p->evt_handlers[evt](instance_p, instance_p->evt_args[evt]); \
    }

/************************** Function Prototypes ******************************/

/*****************************************************************************/

/**
 * @name: FSdioGetInterruptMask
 * @msg: Get SDIO controller interrupt mask
 * @return {u32} interrupt mask bits
 * @param {FSdio} *instance_p, SDIO controller instance
 * @param {FSdioIntrType} type, Type of interrupt, controller/DMA interrupt
 */
u32 FSdioGetInterruptMask(FSdio *const instance_p, FSdioIntrType type)
{
    FASSERT(instance_p);
    uintptr base_addr = instance_p->config.base_addr;
    u32 mask = 0U;

    if (0 == instance_p->config.base_addr)
	{
		FSDIO_ERROR("device is not yet initialized!!!");
        return mask;
    }

    if (FSDIO_GENERAL_INTR == type)
    {
        mask = FSDIO_READ_REG(base_addr, FSDIO_INT_MASK_OFFSET);
    }
    else
    {
        mask = FSDIO_READ_REG(base_addr, FSDIO_DMAC_INT_EN_OFFSET);
    }

    return mask;   
}

/**
 * @name: FSdioSetInterruptMask
 * @msg: Enable/Disable SDIO controller interrupt
 * @return {NONE}
 * @param {FSdio} *instance_p, SDIO controller instance
 * @param {FSdioIntrType} type, Type of interrupt, controller/DMA interrupt
 * @param {u32} set_mask, interrupt mask bits
 * @param {boolean} enable, TRUE: enable interrupt mask bits
 */
void FSdioSetInterruptMask(FSdio *const instance_p, FSdioIntrType type, u32 set_mask, boolean enable)
{
    FASSERT(instance_p);
    uintptr base_addr = instance_p->config.base_addr;
    u32 mask = 0U;

    if (0 == instance_p->config.base_addr)
	{
		FSDIO_ERROR("device is not yet initialized!!!");
        return;
    }    

    mask = FSdioGetInterruptMask(instance_p, type);

    if (TRUE == enable)
    {
        mask |= set_mask;
    }
    else
    {
        mask &= ~set_mask;
    }

    if (FSDIO_GENERAL_INTR == type)
    {
        FSDIO_WRITE_REG(base_addr, FSDIO_INT_MASK_OFFSET, mask);
    }
    else
    {
        FSDIO_WRITE_REG(base_addr, FSDIO_DMAC_INT_EN_OFFSET, mask);
    }

    return;
}

/**
 * @name: FSdioCheckRawInts
 * @msg: Print raw interrrupt status and call evt handler
 * @return {NONE}
 * @param {FSdio} *instance_p, SDIO controller instance
 * @param {u32} raw_status, raw interrrupt status read out
 */
void FSdioCheckRawInts(FSdio *const instance_p, u32 raw_status)
{
    FSDIO_DEBUG("raw status: 0x%x", raw_status);

    if (FSDIO_INT_SDIO_BIT & raw_status)
    {
        FSDIO_DEBUG("   SDIO Card Interrupt");
    }

    if (FSDIO_INT_EBE_BIT & raw_status)
    {
        FSDIO_ERROR("   End Bit Read/Write Error");
    }

    if (FSDIO_INT_ACD_BIT & raw_status)
    {
        FSDIO_DEBUG("   Auto Cmd Done");
    }

    if (FSDIO_INT_SBE_BCI_BIT & raw_status)
    {
        FSDIO_ERROR("   Start Bit Error");        
    }

    if (FSDIO_INT_HLE_BIT & raw_status)
    {
        FSDIO_ERROR("   Hardware Lock Error");
    }

    if (FSDIO_INT_FRUN_BIT & raw_status)
    {
        FSDIO_ERROR("   Fifo OverRun/UnderRun Error");
    }

    if (FSDIO_INT_HTO_BIT & raw_status)
    {
        FSDIO_ERROR("   Host Timeout Error");
    }

    if (FSDIO_INT_DRTO_BIT & raw_status)
    {
        FSDIO_ERROR("   Data Read Timeout Error");        
    }

    if (FSDIO_INT_RTO_BIT & raw_status)
    {
        FSDIO_ERROR("   Response Timeout Error");        
    }

    if (FSDIO_INT_DCRC_BIT & raw_status)
    {
        FSDIO_ERROR("   Data CRC Error");         
    }

    if (FSDIO_INT_RCRC_BIT & raw_status)
    {
        FSDIO_ERROR("  Response CRC Error");
    }

    if (FSDIO_INT_RXDR_BIT & raw_status)
    {
        FSDIO_DEBUG("  RX Fifo Data Request(NON-DMA)");
    }

    if (FSDIO_INT_TXDR_BIT & raw_status)
    {
        FSDIO_DEBUG("  TX Fifo Data Request(NON-DMA)");
    }

    if (FSDIO_INT_RE_BIT & raw_status)
    {
        FSDIO_ERROR("   Response Error");
    }

    if (FSDIO_INT_CD_BIT & raw_status)
    {
        FSDIO_DEBUG("   Card Detected");
        FSDIO_CALL_EVT_HANDLER(instance_p, FSDIO_EVT_CARD_DETECTED);
    }

    if (FSDIO_INT_DTO_BIT & raw_status)
    {
        FSDIO_DEBUG("   Data Transfer Over");
        FSDIO_CALL_EVT_HANDLER(instance_p, FSDIO_EVT_DATA_TRANS_OVER);
    }

    if (FSDIO_INT_CMD_BIT & raw_status)
    {
        FSDIO_DEBUG("   Cmd Done");
        FSDIO_CALL_EVT_HANDLER(instance_p, FSDIO_EVT_CMD_DONE);
    }
}

/**
 * @name: FSdioCheckStatus
 * @msg: Print controller status and call evt handler
 * @return {NONE}
 * @param {FSdio} *instance_p, SDIO controller instance
 * @param {u32} status, controller status read out
 */
static void FSdioCheckStatus(FSdio *const instance_p, u32 status)
{
    FSDIO_INFO("status: 0x%x", status);

    if (FSDIO_STATUS_DMA_REQ & status)
    {
        FSDIO_DEBUG("    DMA Req");
    }

    if (FSDIO_STATUS_DMA_ACK & status)
    {
        FSDIO_DEBUG("    DMA Ack");
    }

    FSDIO_DEBUG("    Fifo cnt: 0x%x", FSDIO_STATUS_FIFO_CNT_GET(status));
    FSDIO_DEBUG("    Resp idx: 0x%x", FSDIO_STATUS_RESP_INDEX_GET(status));

    if (FSDIO_STATUS_DATA_BUSY & status)
    {
        FSDIO_ERROR("    Data Busy");
    }

    if (FSDIO_STATUS_DATA3_STATUS & status)
    {
        FSDIO_DEBUG("    Dat3 Check: Card in place");
    }
    else
    {
        FSDIO_DEBUG("    Dat3 Check: Card not in place");
    }

    if (FSDIO_STATUS_FIFO_FULL & status)
    {
        FSDIO_DEBUG("   Fifo Full");
    }

    if (FSDIO_STATUS_FIFO_EMPTY & status)
    {
        FSDIO_DEBUG("   Fifo Empty");
    }

    if (FSDIO_STATUS_FIFO_TX & status)
    {
        FSDIO_DEBUG("   Reach Tx Watermark");
    }

    if (FSDIO_STATUS_FIFO_RX & status)
    {
        FSDIO_DEBUG("   Reach Rx Watermark");
    }
}

/**
 * @name: FSdioCheckDMAStatus
 * @msg: Print DMA interrupt status and call evt handler
 * @return {NONE}
 * @param {FSdio} *instance_p, SDIO controller instance
 * @param {u32} dma_status, DMA interrupt status read out
 */
void FSdioCheckDMAStatus(FSdio *const instance_p, u32 dma_status)
{
    FSDIO_INFO("dma status: 0x%x", dma_status);
    u32 val;

    val = FSDIO_DMAC_STATUS_EB_GET(dma_status);
    if (FSDIO_DMAC_STATUS_EB_TX == val)
    {
        FSDIO_ERROR("   Tx Error");
    }
    else if (FSDIO_DMAC_STATUS_EB_RX == val)
    {
        FSDIO_ERROR("   Rx Error");
    }

    if (FSDIO_DMAC_STATUS_AIS & dma_status)
    {
        FSDIO_ERROR("   Bus Error/DU Error");
    }

    if (FSDIO_DMAC_STATUS_NIS & dma_status)
    {
        FSDIO_DEBUG("   Tx/Rx");
    }

    if (FSDIO_DMAC_STATUS_CES & dma_status)
    {
        FSDIO_ERROR("   Card Error");
    }

    if (FSDIO_DMAC_STATUS_DU & dma_status)
    {
        FSDIO_ERROR("   Descriptor Unreadable");
    }

    if (FSDIO_DMAC_STATUS_TI & dma_status)
    {
        FSDIO_DEBUG("   Tx done");
    }

    if (FSDIO_DMAC_STATUS_RI & dma_status)
    {
        FSDIO_DEBUG("   Rx done");
    }
}

/**
 * @name: FSdioInterruptHandler
 * @msg: Interrupt handler for SDIO instance
 * @return {NONE}
 * @param {s32} vector, Interrupt id
 * @param {void} *param, Interrupt params, is SDIO instance
 */
void FSdioInterruptHandler(s32 vector, void *param)
{
    FASSERT(param);
    FSdio *const instance_p = (FSdio *const)param;
    uintptr base_addr = instance_p->config.base_addr;
    u32 raw_status = FSdioGetRawStatus(base_addr);
    u32 status = FSdioGetStatus(base_addr);
    u32 dmac_status = FSdioGetDMAStatus(base_addr);

    if ((0 == raw_status) && (0 == dmac_status))
    {
        return; /* none irq */
    }

    FSdioCheckRawInts(instance_p, raw_status);
    FSdioCheckStatus(instance_p, status);
    FSdioCheckDMAStatus(instance_p, dmac_status);

    return;
}

/**
 * @name: FSdioRegisterEvtHandler
 * @msg: Register event call-back function as handler for interrupt events
 * @return {NONE}
 * @param {FSdio} *instance_p, SDIO controller instance
 * @param {FSdioEvtType} evt, interrupt event
 * @param {FSdioEvtHandler} handler, event call-back function
 * @param {void} *handler_arg, argument of event call-back function
 */
void FSdioRegisterEvtHandler(FSdio *const instance_p, FSdioEvtType evt, FSdioEvtHandler handler, void *handler_arg)
{
    FASSERT(instance_p);

    instance_p->evt_handlers[evt] = handler;
    instance_p->evt_args[evt] = handler_arg;
}
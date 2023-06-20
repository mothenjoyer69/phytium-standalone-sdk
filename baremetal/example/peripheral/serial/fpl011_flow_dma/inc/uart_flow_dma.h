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
 * FilePath: uart_flow_dma.h
 * Date: 2022-09-13 14:34:47
 * LastEditTime: 2022-09-13 14:34:48
 * Description:  This file is for fpl011_flow_dma defintion
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0 liushengming 2022/09/13 init
 */
#ifndef UART_FLOW_DMA_H
#define UART_FLOW_DMA_H



/***************************** Include Files *********************************/
#include "ferror_code.h"
#include "fpl011.h"
#include "fddma.h"


#ifdef __cplusplus
extern "C"
{
#endif

/**************************** Type Definitions *******************************/
enum
{
    FDDMA_OPS_OK = 0,
    FDDMA_OPS_INVALID_STATE,
    FDDMA_OPS_INIT_UART_FAILED,
    FDDMA_OPS_INIT_DDMA_FAILED,
    FDDMA_OPS_ALLOCATE_CHAN_FAILED,
    FDDMA_OPS_START_CHAN_FAILED,
    FDDMA_OPS_START_DDMA_FAILED,
    FDDMA_OPS_DELLOCATE_CHAN_FAILED,
    FDDMA_OPS_STOP_DDMA_FAILED,
    FDDMA_OPS_STOP_CHAN_FAILED,
    FDDMA_OPS_UART_TRANS_FAILED,
    FDDMA_OPS_UART_TRANS_TIMEOUT,
    FDDMA_OPS_UART_TEST_FAILED,
};

typedef enum
{
    FPL011_FLOW_DMA_NONE = 0,
    FPL011_FLOW_MODE_ONLY,
    FPl011_DMA_MODE_ONLY,
    FPL011_FLOW_DMA_BOTH,

    FPL011_FLOW_DMA_MODE_NUM
} FPL011_FLOW_DMA_MODE;

typedef struct
{
    FPl011 *pl011;
    FDdma *ddma;
    FDdmaChan rx_chan;
    FDdmaChan tx_chan;
} FPl011DDMA;

FError FDdmaFlowUartTest(u32 uart_id, u32 mode, FDdmaChanIndex tx_chan_idx, FDdmaChanIndex rx_chan_idx, const u8 *ptxchar, u32 tx_bytes, u32 rx_bytes);
FError FDdmaUartDeinit(boolean mio_use);
FError FPl011DeInitialize(void);
void FUartHelloWorld(void);
FError FDdmaMioUartTest(u32 mio_id, FDdmaChanIndex tx_chan_idx, FDdmaChanIndex rx_chan_idx, const u8 *ptxchar, u32 tx_bytes, u32 rx_bytes);

#ifdef __cplusplus
}
#endif

#endif
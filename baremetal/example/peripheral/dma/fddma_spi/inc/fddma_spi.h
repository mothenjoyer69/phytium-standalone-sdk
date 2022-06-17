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
 * FilePath: fddma_spi.h
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 08:24:52
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#ifndef  EXAMPLE_FDDMA_SPIM_OPS_H
#define  EXAMPLE_FDDMA_SPIM_OPS_H

#ifdef __cplusplus
extern "C"
{
#endif
/***************************** Include Files *********************************/

#include "ft_types.h"
#include "fddma.h"

/************************** Constant Definitions *****************************/
enum
{
    FDDMA_OPS_OK = 0,
    FDDMA_OPS_INVALID_STATE,
    FDDMA_OPS_INIT_SPI_FAILED,
    FDDMA_OPS_INIT_DDMA_FAILED,
    FDDMA_OPS_ALLOCATE_CHAN_FAILED,
    FDDMA_OPS_START_CHAN_FAILED,
    FDDMA_OPS_START_DDMA_FAILED,
    FDDMA_OPS_DELLOCATE_CHAN_FAILED,
    FDDMA_OPS_STOP_DDMA_FAILED,
    FDDMA_OPS_STOP_CHAN_FAILED,
    FDDMA_OPS_SPI_TRANS_FAILED,
    FDDMA_OPS_SPI_TRANS_TIMEOUT,
    FDDMA_OPS_SPI_TEST_FAILED,
};

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/
int FDdmaSpimLoopback(FDdmaChanIndex tx_chan, FDdmaChanIndex rx_chan, u32 bytes, boolean poll);
int FDdmaSpimTxRxSeq(u32 trans_byte);

#ifdef __cplusplus
}
#endif

#endif
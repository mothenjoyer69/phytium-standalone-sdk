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
 * FilePath: fspim_ddma.h
 * Date: 2022-07-06 11:36:45
 * LastEditTime: 2022-07-06 11:36:45
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#ifndef  DRIVER_FDDMA_FSPIM_H
#define  DRIVER_FDDMA_FSPIM_H

#ifdef __cplusplus
extern "C"
{
#endif
/***************************** Include Files *********************************/

#include "ft_types.h"
#include "ft_error_code.h"

#include "fddma.h"
#include "fspim.h"

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/
typedef struct
{
    FSpim *spim;
    FDdma *ddma;
    FDdmaChan rx_chan;
    FDdmaChan tx_chan; 
} FSpimDDMA;

/************************** Variable Definitions *****************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/
FError FSpimSetupRxDMAChannel(FSpimDDMA *const instance, FDdmaChanIndex chan, void *mem_dst, uintptr trans_len);
FError FSpimSetupTxDMAChannel(FSpimDDMA *const instance, FDdmaChanIndex chan, void *mem_src, uintptr trans_len);
FError FSpimRevokeRxDMAChannel(FSpimDDMA *const instance);
FError FSpimRevokeTxDMAChannel(FSpimDDMA *const instance);
FError FSpimStartDMATransfer(FSpimDDMA *const instance, boolean tx, boolean rx);
FError FSpimStopDMATransfer(FSpimDDMA *const instance);

#ifdef __cplusplus
}
#endif

#endif
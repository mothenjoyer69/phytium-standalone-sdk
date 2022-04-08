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
 * FilePath: fsdio_idma.h
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 08:48:01
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhugengyu  2021/12/2    init
 */

#ifndef  DRIVERS_MMC_FSDIO_IDMA_H
#define  DRIVERS_MMC_FSDIO_IDMA_H

#ifdef __cplusplus
extern "C"
{
#endif

/***************************** Include Files *********************************/

#include "ft_types.h"
#include "ft_assert.h"

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/
FError FSdioInitIDmaTable(FSdio *instance_p, const FSdioIDmaChan *dma_chan);

FError FSdioResetIDmaTable(FSdio *instance_p, void *buf_p, u32 blk_sz, u32 blk_cnt);

FError FSdioStopIDma(FSdio *instance_p);

#ifdef __cplusplus
}
#endif


#endif

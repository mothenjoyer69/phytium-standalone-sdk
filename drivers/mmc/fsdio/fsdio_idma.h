/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-10-20 18:22:37
 * @LastEditTime: 2021-11-23 16:00:10
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 *  1.0   zhugengyu  2021/12/2    init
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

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
 * FilePath: fgdma_ops.h
 * Date: 2022-05-17 17:22:10
 * LastEditTime: 2022-05-17 17:22:10
 * Description:  This files is for gdma memcpy defintion
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   huanghe    2021/11/5    init commit
 * 1.1   zhugengyu  2022/5/16    modify according to tech manual.
 */

#ifndef  EXAMPLE_FGDMA_OPS_H
#define  EXAMPLE_FGDMA_OPS_H

#ifdef __cplusplus
extern "C"
{
#endif
/***************************** Include Files *********************************/

#include "ftypes.h"

/************************** Constant Definitions *****************************/
enum
{
    FGDMA_OPS_OK = 0,
    FGDMA_OPS_ALREADY_INITED,
    FGDMA_OPS_NOT_YET_INIT,
    FGDMA_OPS_IRQ_VERSION_ERROR, 
    FGDMA_OPS_INIT_FAILED,
    FGDMA_OPS_INVALID_PARAM,
    FGDMA_OPS_ALLOCATE_FAILED,
    FGDMA_OPS_CREATE_CHAN_FAILED,
    FGDMA_OPS_CHAN_TRANS_FAILED,
    FGDMA_OPS_MEMCPY_TEST_FAILED,
};

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/
int FGdmaOpsInit(u32 id, boolean intr_wait);
int FGdmaOpsDeInit(void);
int FGdmaOpsMemCopy(u32 chan_id, u8 *dst, const u8 *src, fsize_t bytes);
int FGdmaOpsMemCopyMulBuf(u32 chan, u8 *dst, const u8 *src, fsize_t bytes, fsize_t pre_buf_len);
int FGdmaOpsMemCopyMulChan(u32 start_chen, u32 chan_num, u8 *dst, const u8 *src, fsize_t bytes);
int FGdmaOpsAutoTest(u32 id, boolean intr_en, u8 *src_addr, u8 *dst_addr, uintptr buf_len);

#ifdef __cplusplus
}
#endif

#endif
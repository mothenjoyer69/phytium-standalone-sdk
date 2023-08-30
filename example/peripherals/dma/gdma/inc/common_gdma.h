/*
 * Copyright : (C) 2023 Phytium Information Technology, Inc.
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
 * FilePath: common_gdma.h
 * Date: 2023-03-27 14:54:41
 * LastEditTime: 2023-03-28 17:46:17
 * Description:  This file is for the gdma example function definition.
 *
 * Modify History:
 *  Ver      Who         Date         Changes
 * -----   ------      --------     --------------------------------------
 *  1.0  liqiaozhong   2023/3/28    first commit
 */
#ifndef  COMMON_GDMA_H
#define  COMMON_GDMA_H

/***************************** Include Files *********************************/
#include "fdebug.h"
#include "ftypes.h"
#include "fkernel.h"

#ifdef __cplusplus
extern "C"
{
#endif

/************************** Constant Definitions *****************************/
enum
{
    FGDMA_EXAMPLE_OK = 0,
    FGDMA_EXAMPLE_ALREADY_INITED,
    FGDMA_EXAMPLE_NOT_YET_INIT,
    FGDMA_EXAMPLE_IRQ_VERSION_ERROR, 
    FGDMA_EXAMPLE_INIT_FAILED,
    FGDMA_EXAMPLE_INVALID_PARAM,
    FGDMA_EXAMPLE_ALLOCATE_FAILED,
    FGDMA_EXAMPLE_CREATE_CHAN_FAILED,
    FGDMA_EXAMPLE_CHAN_TRANS_FAILED,
    FGDMA_EXAMPLE_MEMCPY_TEST_FAILED,
};

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/

/***************** Macros (Inline Functions) Definitions *********************/
#define FGDMA_DEBUG_TAG "GDMA-EXAMPLE"
#define FGDMA_ERROR(format, ...)   FT_DEBUG_PRINT_E(FGDMA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGDMA_WARN(format, ...)    FT_DEBUG_PRINT_W(FGDMA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGDMA_INFO(format, ...)    FT_DEBUG_PRINT_I(FGDMA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGDMA_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FGDMA_DEBUG_TAG, format, ##__VA_ARGS__)
/************************** Function Prototypes ******************************/

#ifdef __cplusplus
}
#endif

#endif
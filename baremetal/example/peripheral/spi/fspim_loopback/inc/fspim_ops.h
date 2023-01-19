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
 * FilePath: fspim_ops.h
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 08:24:52
 * Description:  This file is for providing spi lookback examlpe api and some global variables.
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0  zhugengyu   2022/4/15    first commit
 * 1.1  zhugengyu   2022/5/17    add spi lookback example
 */

#ifndef  FSPIM_OPS_H
#define  FSPIM_OPS_H

/***************************** Include Files *********************************/
#include "ftypes.h"
#include "fspim.h"

#ifdef __cplusplus
extern "C"
{
#endif

/************************** Constant Definitions *****************************/
enum
{
    FSPIM_OPS_OK = 0,
    FSPIM_OPS_ALREADY_INIT,
    FSPIM_OPS_NOT_YET_INIT,
    FSPIM_OPS_INVALID_PARA,
    FSPIM_OPS_NOT_SUPPORT,
    FSPIM_OPS_INIT_FAILED,
    FSPIM_OPS_TEST_ABORT,
    FSPIM_OPS_TEST_FAILED,
    FSPIM_OPS_TRANS_TIMEOUT,
    FSPIM_OPS_TRANS_FAILED,
};

typedef enum
{
    FSPIM_OPS_LOOPBACK_POLL_FIFO,
    FSPIM_OPS_LOOPBACK_INTERRUPT
} FSpimOpsLoopBackType;


#define FSPIM_CS_ON             TRUE
#define FSPIM_CS_OFF            FALSE
/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/
int FSpimOpsInit(u32 spi_id, boolean test_mode, boolean en_dma, boolean bit_16);
FSpim *FSpimOpsGetInstance(void);
int FSpimLoopBack(u32 bytes, FSpimOpsLoopBackType type);
int FSpimOpsDeInit(void);

#ifdef __cplusplus
}
#endif

#endif
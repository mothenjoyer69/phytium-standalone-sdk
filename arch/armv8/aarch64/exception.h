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
 * FilePath: exception.h
 * Date: 2022-02-10 14:53:41
 * LastEditTime: 2022-02-17 17:32:53
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#ifndef ARM_ARMV8_AARCH64_EXCEPTION_H
#define ARM_ARMV8_AARCH64_EXCEPTION_H

#ifdef __cplusplus
extern "C"
{
#endif

/***************************** Include Files *********************************/
#include "ft_types.h"
#include "ft_assert.h"

/************************** Constant Definitions *****************************/
#define FEXC_FRAME_SIZE         208U

/**************************** Type Definitions *******************************/
typedef struct
{
	u64 sp;
	u64 pstate;
	u64 cpacr;
	u64 pc;
	u64 x0;
	u64 x1;
	u64 x2;
	u64 x3;
	u64 x4;
	u64 x5;
	u64 x6;
	u64 x7;
	u64 x8;
	u64 x9;
	u64 x10;
	u64 x11;
	u64 x12;
	u64 x13;
	u64 x14;
	u64 x15;
	u64 x16;
	u64 x17;
	u64 x18;
	u64 x19;
	u64 x29;
	u64 x30;
} FExcFrame;

FASSERT_STATIC(sizeof(FExcFrame) == FEXC_FRAME_SIZE);

typedef void (*FExcInterruptEndHandler)(void);
/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/
void FExcRegisterSyncEndHandler(FExcInterruptEndHandler handler);
void FExcRegisterSerrEndHandler(FExcInterruptEndHandler handler);

/************************** Variable Definitions *****************************/
void FExceptionInterruptHandler(void *temp);
/*****************************************************************************/

#ifdef __cplusplus
}
#endif


#endif
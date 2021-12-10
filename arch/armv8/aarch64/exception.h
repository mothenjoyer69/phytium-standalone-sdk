/*
 * @: Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-11-29 09:13:14
 * @LastEditTime: 2021-11-29 16:02:14
 * @Description:  Description of file
 * @Modify History: 
 * * * Ver   Who        Date         Changes
 * * ----- ------     --------    --------------------------------------
 */

#ifndef ARM_ARMV8_AARCH64_EXCEPTION_H
#define ARM_ARMV8_AARCH64_EXCEPTION_H

#include "ft_types.h"

#define EXC_FRAME_SIZE (208) /* sizeof(struct _ExceptionFrame) */

typedef struct _ExceptionFrame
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
} ExceptionFrame;

void CommonTrapHandler(ExceptionFrame *_exc);

#endif /* ARM_ARMV8_AARCH64_EXCEPTION_H */

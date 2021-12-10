/*
 * Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-06-25 14:42:54
 * @LastEditTime: 2021-11-23 17:00:20
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#ifndef BSP_ARCH_ARMV8_AARCH32_EXCEPTION_H
#define BSP_ARCH_ARMV8_AARCH32_EXCEPTION_H
#include "ft_types.h"





typedef struct _ExceptionFrame
{
    u32 r0;
    u32 r1;
    u32 r2;
    u32 r3;
    u32 r4;
    u32 r5;
    u32 r6;
    u32 r7;
    u32 r8;
    u32 r9;
    u32 r10;
    u32 fp;
    u32 ip;
    u32 sp;
    u32 lr;
    u32 pc;
    u32 cpsr;
} ExceptionFrame;


#endif //!
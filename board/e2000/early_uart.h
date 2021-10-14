/*
 * Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-06-17 13:19:37
 * @LastEditTime: 2021-10-14 15:41:16
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#ifndef BSP_ARCH_ARMV8_AARCH64_PLATFORM_UART_H
#define BSP_ARCH_ARMV8_AARCH64_PLATFORM_UART_H

#ifdef __cplusplus
extern "C"
{
#endif

#include "ft_types.h"
#include "ft_io.h"

void OutByte(s8 byte);
char GetByte(void);

#define STDOUT_BASEADDRESS

#ifdef __cplusplus
}
#endif

#endif // !
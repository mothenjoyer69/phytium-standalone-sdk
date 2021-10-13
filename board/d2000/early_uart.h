/*
 * Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-08-06 08:07:52
 * @LastEditTime: 2021-10-12 21:54:30
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#ifndef BSP_BOARD_D2000_EARLY_UART_H
#define BSP_BOARD_D2000_EARLY_UART_H

#ifdef __cplusplus
extern "C"
{
#endif

#include "ft_types.h"

void OutByte(s8 byte);
char GetByte(void);

#define STDOUT_BASEADDRESS

#ifdef __cplusplus
}
#endif

#endif // !
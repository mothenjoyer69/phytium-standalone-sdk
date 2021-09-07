/*
 * @[H]:  Copyright (c) 2021 Phytium Information Technology, Inc. 
 * 
 *  SPDX-License-Identifier: Apache-2.0. 
 * 
 * @Date: 2021-07-16 15:24:56
 * @LastEditTime: 2021-09-03 23:43:21
 * @Description:  Description of file
 * @Modify History: 
 * * * Ver   Who        Date         Changes
 * * ----- ------     --------    --------------------------------------
 */

#ifndef BSP_BOARD_COMMON_SMP_H
#define BSP_BOARD_COMMON_SMP_H

#include "ft_types.h"

void SpinLockInit(unsigned long  global_addr);
void SpinLock(void);
void SpinUnlock(void);

#endif // DEBUG
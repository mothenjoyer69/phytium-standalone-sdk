/*
 * @[H]:  Copyright (c) 2021 Phytium Information Technology, Inc. 
 * 
 *  SPDX-License-Identifier: Apache-2.0. 
 * 
 * @Date: 2021-08-31 08:10:57
 * @LastEditTime: 2021-08-31 14:24:48
 * @Description:  Description of file
 * @Modify History: 
 * * * Ver   Who        Date         Changes
 * * ----- ------     --------    --------------------------------------
 */

#ifndef SYS_INIT_H
#define SYS_INIT_H

#include "ft_types.h"

extern struct metal_device *shm_dev ;

s32 SysInit() ;
void SysCleanup() ;

#endif // !

/*
 * @ : Copyright (c) 2020 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-05-28 08:48:40
 * @LastEditTime: 2021-08-03 17:10:02
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#ifndef _BSP_ARCH_ARMV8_FSLEEP_H
#define _BSP_ARCH_ARMV8_FSLEEP_H

#include "ft_types.h"

u32 fsleep_seconds(u32 seconds); /* 按秒延迟 */
u32 fsleep_millisec(u32 mseconds); /* 按毫秒延迟 */
u32 fsleep_microsec(u32 useconds); /* 按微秒延迟 */

#endif // !
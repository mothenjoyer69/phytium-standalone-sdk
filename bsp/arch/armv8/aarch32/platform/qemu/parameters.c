/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-06-29 10:06:01
 * @LastEditTime: 2021-06-30 18:32:05
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include "sdkconfig.h"
#include "parameters.h"
#ifdef CONFIG_USE_MMU
#include "mmu.h"
#endif

#ifdef CONFIG_USE_MMU
struct mem_desc platform_mem_desc[] = {
    {0x10000000, 0x50000000, 0x10000000, DEVICE_MEM},
    {0x60000000, 0xe0000000, 0x60000000, NORMAL_MEM}
};

const u32 platform_mem_desc_size = 
                 sizeof(platform_mem_desc)/sizeof(platform_mem_desc[0]);
#endif
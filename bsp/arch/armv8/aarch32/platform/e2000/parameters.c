/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-06-29 15:13:47
 * @LastEditTime: 2021-07-08 17:56:14
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include "parameters.h"
#include "mmu.h"

#define DDR_MEM (SHARED | AP_RW | DOMAIN0 | MEMWT | DESC_SEC)

struct mem_desc platform_mem_desc[] = {
    {0X00,
     0x40000000,
     0X00,
     DEVICE_MEM},
    {0x40000000,
     0x50000000,
     0x40000000,
     DEVICE_MEM},
    {0x50000000,
     0x80000000,
     0x50000000,
     DEVICE_MEM},
    {0x80000000,
     0xffffffff,
     0x80000000,
     DDR_MEM},
};

const u32 platform_mem_desc_size = sizeof(platform_mem_desc) / sizeof(platform_mem_desc[0]);
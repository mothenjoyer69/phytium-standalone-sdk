/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-06-29 15:13:47
 * @LastEditTime: 2021-07-13 16:16:30
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include "parameters.h"
#include "mmu.h"

#define DDR_MEM (SHARED | AP_RW | DOMAIN0 | MEMWBWA | DESC_SEC)

struct mem_desc platform_mem_desc[] = {
    {0X00U,
     0X00U + 0x40000000U,
     0X00U,
     DEVICE_MEM},
    {0x40000000U,
     0x40000000U + 0x10000000U,
     0x40000000U,
     DEVICE_MEM},
    {0x50000000U,
     0x50000000U + 0x30000000U,
     0x50000000U,
     DEVICE_MEM},
    {0x80000000U,
     0xffffffffU,
     0x80000000U,
     DDR_MEM},
};

const u32 platform_mem_desc_size = sizeof(platform_mem_desc) / sizeof(platform_mem_desc[0]);
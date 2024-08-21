/*
 * Copyright : (C) 2024 Phytium Information Technology, Inc.
 * All Rights Reserved.
 * 
 * This program is OPEN SOURCE software: you can redistribute it and/or modify it
 * under the terms of the Phytium Public License as published by the Phytium Technology Co.,Ltd,
 * either version 1.0 of the License, or (at your option) any later version.
 * 
 * This program is distributed in the hope that it will be useful,but WITHOUT ANY WARRANTY;
 * without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the Phytium Public License for more details.
 * 
 * 
 * FilePath: fmmu_code_table.c
 * Created Date: 2024-02-21 08:55:44
 * Last Modified: 2024-08-09 10:27:47
 * Description:  This file is for
 * 
 * Modify History:
 *  Ver      Who        Date               Changes
 * -----  ----------  --------  ---------------------------------
 */

#include "sdkconfig.h"
#include "fmmu.h"

extern char _image_ram_start[];
extern char _image_ram_end[];
extern char _image_ram_size[];

extern char __text_region_start[];
extern char __text_region_end[];
extern char __text_region_size[];


extern char __rodata_region_start[];
extern char __rodata_region_end[];
extern char __rodata_region_size[];



const struct ArmMmuRegion  code_mmu_regions[] =
{
    MMU_REGION_FLAT_ENTRY("CODE_TEXT",
                          (uintptr_t)__text_region_start, (uintptr_t)__text_region_size,
                            MT_NORMAL | MT_P_RX_U_NA | MT_NS),

    MMU_REGION_FLAT_ENTRY("CODE_RODE",
                          (uintptr_t)__rodata_region_start, (uintptr_t)__rodata_region_size,
                         MT_NORMAL | MT_P_RO_U_NA | MT_NS),


    MMU_REGION_FLAT_ENTRY("CODE_RAM",
                          (uintptr_t)_image_ram_start, (uintptr_t)_image_ram_size,
                          MT_NORMAL | MT_P_RW_U_NA | MT_NS),
    
};

const uint32_t code_mmu_regions_size = ARRAY_SIZE(code_mmu_regions);

const struct ArmMmuConfig code_mmu_config =
{
    .num_regions = code_mmu_regions_size,
    .mmu_regions = code_mmu_regions,
};
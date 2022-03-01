/*
 * Copyright : (C) 2022 Phytium Information Technology, Inc. 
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
 * FilePath: _cpu.h
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:58:08
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#ifndef BSP_ARCH_ARMV8_ARRCH64_PLATFORM_FT2004_CPU_H
#define BSP_ARCH_ARMV8_ARRCH64_PLATFORM_FT2004_CPU_H

#ifdef __cplusplus
extern "C"
{
#endif

#include "ft_types.h"
#include "ft_error_code.h"
    u32 GetAffinity(void);
    FError GetCpuId(u32 *cpu_id_p);
    FError GetCpuCluster(u32 cpu_id,u64 *get_value_p);
#ifdef __cplusplus
}
#endif

#endif // !
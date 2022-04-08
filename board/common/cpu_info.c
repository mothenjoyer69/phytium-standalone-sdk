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
 * FilePath: cpu_info.c
 * Date: 2022-03-08 19:37:19
 * LastEditTime: 2022-03-15 11:18:14
 * Description:  This file is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include "cpu_info.h"
#include "ft_error_code.h"
#include "parameters.h"

FError GetCpuId(u32 *cpu_id_p)
{
    u32 affinity = GetAffinity();
    FError ret = ERR_SUCCESS ;
    switch (affinity & 0xfff)
    {
#ifdef CORE0_AFF
    case CORE0_AFF:
        *cpu_id_p = 0 ;
        break;
#endif
#ifdef CORE1_AFF
    case CORE1_AFF:
        *cpu_id_p = 1 ;
        break;
#endif
#ifdef CORE2_AFF
    case CORE2_AFF:
        *cpu_id_p = 2;
        break;
#endif
#ifdef CORE3_AFF
    case CORE3_AFF:
        *cpu_id_p = 3 ;
        break;
#endif
#ifdef CORE4_AFF
    case CORE4_AFF:
        *cpu_id_p = 4 ;
        break;
#endif
#ifdef CORE5_AFF
    case CORE5_AFF:
        *cpu_id_p = 5 ;
        break;
#endif
#ifdef CORE6_AFF
    case CORE6_AFF:
        *cpu_id_p = 6 ;
        break;
#endif
#ifdef CORE7_AFF
    case CORE7_AFF:
        *cpu_id_p = 7 ;
        break;
#endif
    default:
        ret = ERR_GENERAL ;
        break;
    }
    return ret;
}


FError GetCpuCluster(u32 cpu_id,u64 *get_value_p)
{
    FError ret = ERR_SUCCESS ;
    switch (cpu_id)
    {
#ifdef CORE0_AFF
    case (1 << 0):
        *get_value_p =CORE0_AFF;
        break ;
#endif
#ifdef CORE1_AFF
    case (1 << 1):
        *get_value_p = CORE1_AFF;
        break ;
#endif
#ifdef CORE2_AFF
    case (1 << 2):
        *get_value_p = CORE2_AFF;
        break ;
#endif
#ifdef CORE3_AFF
    case (1 << 3):
        *get_value_p = CORE3_AFF;
        break ;
#endif
#ifdef CORE4_AFF
    case (1 << 4):
        *get_value_p = CORE4_AFF;
        break ;
#endif
#ifdef CORE5_AFF
    case (1 << 5):
        *get_value_p = CORE5_AFF;
        break ;
#endif
#ifdef CORE6_AFF
    case (1 << 6):
        *get_value_p = CORE6_AFF;
        break ;
#endif
#ifdef CORE7_AFF
    case (1 << 7):
        *get_value_p = CORE7_AFF;
        break ;
#endif
    default:
        ret = ERR_GENERAL;
        break;
    }
    return ret;
}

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
 * FilePath: ft_can_sinit.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 08:29:15
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */


#include "ft_can.h"
#include "parameters.h"

extern FCanConfig fcan_config[FT_CAN_NUM];

FCanConfig *FCanLookupConfig(u32 instanceid)
{
    FCanConfig *cfgptr = NULL;
    u32 index;

    for (index = 0; index < (u32)FT_CAN_NUM; index++)
    {
        if (fcan_config[index].instanceid == instanceid)
        {
            cfgptr = &fcan_config[index];
            break;
        }
    }
    return (FCanConfig *)cfgptr;
}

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
 * FilePath: fxmac_sinit.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 08:33:04
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */


#include "fxmac.h"
#include "parameters.h"

extern FXmacConfig FXMAC_CFG_TBL[FT_XMAC_NUM];


const FXmacConfig *FXmacLookupConfig(u32 instance_id)
{
    FXmacConfig *cfg_ptr = NULL;
    u32 index;

    for (index = 0; index < (u32)FT_XMAC_NUM; index++)
    {
        if (FXMAC_CFG_TBL[index].instance_id == instance_id)
        {
            cfg_ptr = &FXMAC_CFG_TBL[index];
            break;
        }
    }

    return (const FXmacConfig *)cfg_ptr;
}

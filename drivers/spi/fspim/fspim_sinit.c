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
 * FilePath: fspim_sinit.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 09:08:24
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

/* - This file contains the implementation of driver's static initialization functionality.
- 驱动静态初始化  */

/***************************** Include Files *********************************/

#include "ft_types.h"
#include "parameters.h"
#include "fspim.h"

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Variable Definitions *****************************/

extern const FSpimConfig FSPIM_CONFIG_TBL[FSPI_DEVICE_NUM];

/************************** Function Prototypes ******************************/
/**
 * @name: FSpimLookupConfig
 * @msg: Get the device instance default configure
 * @return {*}
 * @param {u32} instance_id
 */
const FSpimConfig *FSpimLookupConfig(u32 instance_id)
{
    const FSpimConfig *ptr = NULL;
    u32 index;

    for (index = 0; index < (u32)FSPI_DEVICE_NUM; index++)
    {
        if (FSPIM_CONFIG_TBL[index].instance_id == instance_id)
        {
            ptr = &FSPIM_CONFIG_TBL[index];
            break;
        }
    }

    return (const FSpimConfig *)ptr;
}
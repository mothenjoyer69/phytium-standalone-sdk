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
 * FilePath: fgpio_sinit.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 08:25:29
 * Description:  This files is for GPIO static variables
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhugengyu  2022-3-1     init commit
 */


/***************************** Include Files *********************************/
#include "parameters.h"

#include "fgpio_hw.h"
#include "fgpio.h"

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/************************** Variable Definitions *****************************/
extern const FGpioConfig FGPIO_CFG_TBL[F_GPIO_GROUP_NUM];

/*****************************************************************************/
/**
 * @name: FGpioLookupConfig
 * @msg: 获取GPIO控制器的默认配置
 * @return {const FGpioConfig *} GPIO控制器的默认配置
 * @param {u32} instance_id, GPIO控制器实例号
 */
const FGpioConfig *FGpioLookupConfig(u32 instance_id)
{
    const FGpioConfig *ptr = NULL;
    u32 index;

    for (index = 0; index < F_GPIO_GROUP_NUM; index++)
    {
        if (FGPIO_CFG_TBL[index].instance_id == instance_id)
        {
            ptr = &FGPIO_CFG_TBL[index];
            break;
        }
    }

    return ptr;    
}
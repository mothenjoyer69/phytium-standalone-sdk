/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-10-20 21:56:34
 * @LastEditTime: 2021-10-29 14:35:47
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */


/* - This file contains the implementation of driver's static initialization functionality.
- 驱动静态初始化  */

/***************************** Include Files *********************************/

#include "ft_types.h"
#include "parameters.h"
#include "fi2c.h"

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Variable Definitions *****************************/

extern const FI2cConfig FI2C_CONFIG_TBL[I2C_INSTANCE_NUM];

/************************** Function Prototypes ******************************/
/**
 * @name: FI2cLookupConfig
 * @msg: 获取I2C驱动的默认配置参数 
 * @return {const FI2cConfig*} 驱动默认参数
 * @param {u32} instance_id, 当前控制的I2C控制器实例号
 */
const FI2cConfig *FI2cLookupConfig(u32 instance_id)
{
    const FI2cConfig *ptr = NULL;
    u32 index;

    for (index = 0; index < (u32)I2C_INSTANCE_NUM; index++)
    {
        if (FI2C_CONFIG_TBL[index].instance_id == instance_id)
        {
            ptr = &FI2C_CONFIG_TBL[index];
            break;
        }
    }

    return (const FI2cConfig *)ptr;
}
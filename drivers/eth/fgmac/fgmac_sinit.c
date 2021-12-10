/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-10-20 21:56:34
 * @LastEditTime: 2021-11-15 10:17:24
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
#include "fgmac.h"

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Variable Definitions *****************************/

extern const FGmacConfig FGMAC_CONFIG_TBL[GMAC_INSTANCE_NUM];

/************************** Function Prototypes ******************************/
/**
 * @name: FGmacLookupConfig
 * @msg: 获取FGMAC驱动的默认配置参数
 * @return {const FGmacConfig *}, 驱动默认配置
 * @param {u32} instance_id, 驱动控制器号
 * @note 返回FGMAC的默认配置，复制后修改配置
 *       需要确认当前平台支持输入的instance_id
 */
const FGmacConfig *FGmacLookupConfig(u32 instance_id)
{
    const FGmacConfig *ptr = NULL;
    u32 index;

    for (index = 0; index < (u32)GMAC_INSTANCE_NUM; index++)
    {
        if (FGMAC_CONFIG_TBL[index].instance_id == instance_id)
        {
            ptr = &FGMAC_CONFIG_TBL[index];
            break;
        }
    }

    return (const FGmacConfig *)ptr;
}
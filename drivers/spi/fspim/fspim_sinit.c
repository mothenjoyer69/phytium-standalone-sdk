/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-10-20 21:56:34
 * @LastEditTime: 2021-11-03 08:40:20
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
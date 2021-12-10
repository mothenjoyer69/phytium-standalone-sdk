/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-10-20 21:56:34
 * @LastEditTime: 2021-11-23 08:55:34
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 *  1.0   zhugengyu  2021/12/2    init
 */


/* - This file contains the implementation of driver's static initialization functionality.
- 驱动静态初始化  */

/***************************** Include Files *********************************/

#include "ft_types.h"
#include "parameters.h"
#include "fsdio.h"

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Variable Definitions *****************************/

extern const FSdioConfig FSDIO_CONFIG_TBL[FSDIO_HOST_INSTANCE_NUM];

/************************** Function Prototypes ******************************/
/**
 * @name: FSdioLookupConfig
 * @msg: Get the device instance default configure
 * @return {const FSdioConfig *} default configure
 * @param {u32} instance_id
 */
const FSdioConfig *FSdioLookupConfig(u32 instance_id)
{
    const FSdioConfig *ptr = NULL;
    u32 index;

    for (index = 0; index < (u32)FSDIO_HOST_INSTANCE_NUM; index++)
    {
        if (FSDIO_CONFIG_TBL[index].instance_id == instance_id)
        {
            ptr = &FSDIO_CONFIG_TBL[index];
            break;
        }
    }

    return (const FSdioConfig *)ptr;
}
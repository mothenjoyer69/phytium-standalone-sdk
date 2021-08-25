/*
 * @[H]:  Copyright (c) 2021 Phytium Information Technology, Inc. 
 * 
 *  SPDX-License-Identifier: Apache-2.0. 
 * 
 * @Date: 2021-08-18 15:11:38
 * @LastEditTime: 2021-08-18 15:25:46
 * @Description:  Description of file
 * @Modify History: 
 * * * Ver   Who        Date         Changes
 * * ----- ------     --------    --------------------------------------
 */

#include "fgdma.h"
#include "parameters.h"

extern FGdmaConfig fgdma_configtable[FGDMA_NUM];

/**
 * @name: Ft_Uart_LookupConfig
 * @msg:  
 * @param {u32} instance_id 
 * @return {*}
 */
FGdmaConfig *FGdmaLookupConfig(u32 instance_id)
{
    FGdmaConfig *ptr = NULL;
    u32 index;

    for (index = 0; index < (u32)FGDMA_NUM; index++)
    {
        if (fgdma_configtable[index].instance_id == instance_id)
        {
            ptr = &fgdma_configtable[index];
            break;
        }
    }

    return (FGdmaConfig *)ptr;
}

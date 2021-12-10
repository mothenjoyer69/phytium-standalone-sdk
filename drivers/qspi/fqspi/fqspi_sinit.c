/*
 * Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-07-20 08:14:11
 * @LastEditTime: 2021-11-12 13:24:42
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.1    wangxiaodong  2021.11.12  re-construct
 */
#include "parameters.h"
#include "ft_assert.h"
#include "fqspi_norflash.h"

extern FQspiConfig FQspiConfigTbl[QSPI_NUM];

const FQspiConfig *FQspiLookupConfig(u32 instance_id)
{
    const FQspiConfig *pconfig = NULL;
    u32 index;

    for (index = 0; index < (u32)QSPI_NUM; index++)
    {
        if (FQspiConfigTbl[index].instance_id == instance_id)
        {
            pconfig = &FQspiConfigTbl[index];
            break;
        }
    }

    return (const FQspiConfig *)pconfig;    
}
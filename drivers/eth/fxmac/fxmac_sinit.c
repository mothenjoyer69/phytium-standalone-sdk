/*
 * @[H]:  Copyright (c) 2021 Phytium Information Technology, Inc. 
 * 
 *  SPDX-License-Identifier: Apache-2.0. 
 * 
 * @Date: 2021-07-22 17:48:18
 * @LastEditTime: 2021-10-19 13:23:36
 * @Description:  Description of file
 * @Modify History: 
 * * * Ver   Who        Date         Changes
 * * ----- ------     --------    --------------------------------------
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

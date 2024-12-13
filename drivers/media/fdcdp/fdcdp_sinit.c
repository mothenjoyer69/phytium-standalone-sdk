/*
 * Copyright : (C) 2024 Phytium Information Technology, Inc.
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
 * FilePath: fdc_stinit.c
 * Date: 2022-09-05 23:18:44
 * LastEditTime: 2022/12/20 13:10:44
 * Description:  This file is for geting the dc config
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------  -------- --------------------------------------
 *  1.0  Wangzq     2022/12/20  Modify the format and establish the version
 */
#include "fparameters.h"
#include "fdc.h"
#include "fdp.h"

extern const  FDpConfig fdp_config[FDCDP_INSTANCE_NUM];
extern const  FDcConfig fdc_config[FDCDP_INSTANCE_NUM];

const FDcConfig *FDcLookupConfig(u32 instance_id)
{
    const FDcConfig *cfg_ptr = NULL;
    u32 index;

    for (index = 0; index < (u32)FDCDP_INSTANCE_NUM; index++)
    {
        if (fdc_config[index].instance_id == instance_id)
        {
            cfg_ptr = &fdc_config[index];
            break;
        }
    }

    return (const FDcConfig *)cfg_ptr;
}

const FDpConfig *FDpLookupConfig(u32 instance_id)
{
    const FDpConfig *cfg_ptr = NULL;
    u32 index;
    for (index = 0; index < (u32)FDCDP_INSTANCE_NUM; index++)
    {
        if (fdp_config[index].instance_id == instance_id)
        {
            cfg_ptr = &fdp_config[index];
            break;
        }
    }

    return (const FDpConfig *)cfg_ptr;
}





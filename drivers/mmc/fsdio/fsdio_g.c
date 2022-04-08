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
 * FilePath: fsdio_g.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 08:37:44
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhugengyu  2021/12/2    init
 */

/*  - This file contains a configuration table that specifies the configuration
- 驱动全局变量定义，包括静态配置参数 */

/***************************** Include Files *********************************/

#include "ft_types.h"
#include "parameters.h"
#include "fsdio.h"
#include "fsdio_hw.h"

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/************************** Variable Definitions *****************************/

const FSdioConfig FSDIO_CONFIG_TBL[FSDIO_HOST_INSTANCE_NUM] =
{
    [FSDIO_HOST_INSTANCE_0] = 
    {
        .instance_id  = FSDIO_HOST_INSTANCE_0,
        .base_addr    = FSDIO_HOST_0_BASE_ADDR,
        .irq_num      = FSDIO_HOST_0_IRQ_NUM
    },

    [FSDIO_HOST_INSTANCE_1] = 
    {
        .instance_id = FSDIO_HOST_INSTANCE_1,
        .base_addr   = FSDIO_HOST_1_BASE_ADDR,
        .irq_num     = FSDIO_HOST_1_IRQ_NUM
    },    
};


/*****************************************************************************/

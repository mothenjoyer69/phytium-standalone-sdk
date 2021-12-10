/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-10-20 18:56:23
 * @LastEditTime: 2021-11-23 16:24:25
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 *  1.0   zhugengyu  2021/12/2    init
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

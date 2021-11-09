/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-10-20 18:56:23
 * @LastEditTime: 2021-11-04 18:22:49
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

/*  - This file contains a configuration table that specifies the configuration
- 驱动全局变量定义，包括静态配置参数 */

/***************************** Include Files *********************************/

#include "ft_types.h"
#include "parameters.h"
#include "fspim.h"
#include "fspim_hw.h"

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/************************** Variable Definitions *****************************/

const FSpimConfig FSPIM_CONFIG_TBL[FSPI_DEVICE_NUM] =
{
    {
        .instance_id  = 0, /* Id of device*/
        .base_addr = FSPI0_BASE,
        .irq_num = FSPI0_IRQ_NUM,
        .irq_prority = 0,        
        .slave_dev_id = FSPIM_SLAVE_DEV_0,
        .max_freq_hz  = 4000000,
        .n_bytes      = 1,
        .trans_mode   = FSPIM_TRANS_MODE_RX_TX,
        .tx_fifo_len  = 0
    },
    {
        .instance_id  = 1, /* Id of device*/
        .base_addr = FSPI1_BASE,
        .irq_num = FSPI1_IRQ_NUM,
        .irq_prority = 0,        
        .slave_dev_id = FSPIM_SLAVE_DEV_0,
        .max_freq_hz  = 4000000,
        .n_bytes      = 1,
        .trans_mode   = FSPIM_TRANS_MODE_RX_TX,
        .tx_fifo_len  = 0
    },
};


/*****************************************************************************/

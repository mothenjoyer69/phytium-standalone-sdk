/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-10-20 18:56:23
 * @LastEditTime: 2021-11-15 14:30:53
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

/*  - This file contains a configuration table that specifies the configuration
- 驱动全局变量定义，包括静态配置参数 */

/***************************** Include Files *********************************/

#include "parameters.h"
#include "fgmac.h"

/************************** Constant Definitions *****************************/

const FGmacConfig FGMAC_CONFIG_TBL[GMAC_INSTANCE_NUM] =
{
    [GMAC_INSTANCE_0] = 
    {
        .instance_id  = GMAC_INSTANCE_0,
        .base_addr = GMAC_INSTANCE_0_BASE_ADDR,
        .irq_num = GMAC_INSTANC_0_IRQ,
        .cheksum_mode = FGMAC_CHECKSUM_BY_SOFTWARE,
        .max_packet_size = GMAC_MAX_PACKET_SIZE
    },

    [GMAC_INSTANCE_1] = 
    {
        .instance_id  = GMAC_INSTANCE_1,
        .base_addr = GMAC_INSTANCE_1_BASE_ADDR,
        .irq_num = GMAC_INSTANC_1_IRQ,
        .cheksum_mode = FGMAC_CHECKSUM_BY_SOFTWARE,
        .max_packet_size = GMAC_MAX_PACKET_SIZE
    }
};

/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/************************** Variable Definitions *****************************/

/*****************************************************************************/

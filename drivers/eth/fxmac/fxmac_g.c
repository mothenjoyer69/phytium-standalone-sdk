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
 * FilePath: fxmac_g.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 08:32:38
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */


#include "fxmac.h"
#include "parameters.h"
#include "ft_types.h"
/************************** Constant Definitions *****************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/************************** Variable Prototypes ******************************/

/*
 * The configuration table for emacps device
 */

const FXmacConfig FXMAC_CFG_TBL[FT_XMAC_NUM] =
{
    [FT_XMAC0_ID] = 
    {
        .instance_id = (u32)FT_XMAC0_ID,              /* Device ID */
        .base_address = (uintptr)FT_XMAC0_BASEADDRESS, /* Device base address */
        .interface = FXMAC_PHY_INTERFACE_MODE_RGMII,
        .max_queue_num = 8,
        .tx_queue_id = 1,
        .rx_queue_id = 0,
        .hotplug_irq_num = FT_XMAC0_HOTPLUG_IRQ_NUM,
        .queue_irq_num = 
        {
            FT_XMAC0_QUEUE0_IRQ_NUM,
            FT_XMAC0_QUEUE1_IRQ_NUM,
            FT_XMAC0_QUEUE2_IRQ_NUM,
            FT_XMAC0_QUEUE3_IRQ_NUM,
            FT_XMAC0_QUEUE4_IRQ_NUM,
            FT_XMAC0_QUEUE5_IRQ_NUM,
            FT_XMAC0_QUEUE6_IRQ_NUM,
            FT_XMAC0_QUEUE7_IRQ_NUM
        }
    },
#ifdef FT_XMAC1_ID
    [FT_XMAC1_ID] = 
    {
        .instance_id = (u32)FT_XMAC1_ID,              /* Device ID */
        .base_address = (uintptr)FT_XMAC1_BASEADDRESS, /* Device base address */
        .interface = FXMAC_PHY_INTERFACE_MODE_RGMII,
        .max_queue_num = 4,
        .tx_queue_id = 1,
        .rx_queue_id = 0,
        .hotplug_irq_num = FT_XMAC1_HOTPLUG_IRQ_NUM,
        .queue_irq_num = 
        {
             FT_XMAC1_QUEUE0_IRQ_NUM,
             FT_XMAC1_QUEUE1_IRQ_NUM,
             FT_XMAC1_QUEUE2_IRQ_NUM,
             FT_XMAC1_QUEUE3_IRQ_NUM
        }
    },
#endif
#ifdef FT_XMAC2_ID
    [FT_XMAC2_ID] = 
    {
        .instance_id = (u32)FT_XMAC2_ID,              /* Device ID */
        .base_address = (uintptr)FT_XMAC2_BASEADDRESS, /* Device base address */
        .interface = FXMAC_PHY_INTERFACE_MODE_RGMII,
        .max_queue_num = 4,
        .tx_queue_id = 1,
        .rx_queue_id = 0,
        .hotplug_irq_num = FT_XMAC2_HOTPLUG_IRQ_NUM,
        .queue_irq_num = 
        {
             FT_XMAC2_QUEUE0_IRQ_NUM,
             FT_XMAC2_QUEUE1_IRQ_NUM,
             FT_XMAC2_QUEUE2_IRQ_NUM,
             FT_XMAC2_QUEUE3_IRQ_NUM
        }
    },
#endif
#ifdef FT_XMAC3_ID
    [FT_XMAC3_ID] = 
    {
        .instance_id = (u32)FT_XMAC3_ID,              /* Device ID */
        .base_address = (uintptr)FT_XMAC3_BASEADDRESS, /* Device base address */
        .interface = FXMAC_PHY_INTERFACE_MODE_RGMII,
        .max_queue_num = 4,
        .tx_queue_id = 1,
        .rx_queue_id = 0,
        .hotplug_irq_num = FT_XMAC3_HOTPLUG_IRQ_NUM,
        .queue_irq_num = 
        {
             FT_XMAC3_QUEUE0_IRQ_NUM,
             FT_XMAC3_QUEUE1_IRQ_NUM,
             FT_XMAC3_QUEUE2_IRQ_NUM,
             FT_XMAC3_QUEUE3_IRQ_NUM
        }
    }
#endif
};
/** @} */

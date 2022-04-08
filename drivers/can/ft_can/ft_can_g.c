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
 * FilePath: ft_can_g.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 08:28:45
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */


#include "ft_can.h"
#include "parameters.h"

FCanConfig fcan_config[FT_CAN_NUM] =
    {
        {
            .instanceid = FT_CAN0_INSTANCE_ID, /* Id of device */
            .base_address = FT_CAN0_BASEADDR,  /* Can base Address */
            .irq_num = FT_CAN0_IRQNUM,
            .baudrate = 250000,
            .txfifo_deepth = 16,
        },
#ifdef FT_CAN1_INSTANCE_ID
        {
            .instanceid = FT_CAN1_INSTANCE_ID, /* Id of device */
            .base_address = FT_CAN1_BASEADDR,  /* Can base Address */
            .irq_num = FT_CAN1_IRQNUM,
            .baudrate = 250000,
            .txfifo_deepth = 16,
        },
#endif // DEBUG
#ifdef FT_CAN2_INSTANCE_ID
        {
            .instanceid = 2,                  /* Id of device */
            .base_address = FT_CAN2_BASEADDR, /* Can base Address */
            .irq_num = FT_CAN2_IRQNUM,
            .baudrate = 250000,
            .txfifo_deepth = 16,
        }
#endif //
};

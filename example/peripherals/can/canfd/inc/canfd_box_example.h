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
 * FilePath: canfd_box_example.h
 * Date: 2023-12-05 14:53:41
 * LastEditTime: 2023-12-05 17:36:39
 * Description:  This file is a sample function definition for a can box test
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   huangjin   2023/12/05  first release
 */


#ifndef  CANFD_BOX_EXAMPLE_H
#define  CANFD_BOX_EXAMPLE_H

#include "ftypes.h"

#ifdef __cplusplus
extern "C"
{
#endif

u32 FCanfdBoxTestExample(u32 can_id, u32 arb_baud, u32 data_baud, boolean ide, u32 send_times, u32 recv_times);

#ifdef __cplusplus
}
#endif

#endif
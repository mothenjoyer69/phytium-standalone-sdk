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
 * FilePath: fusb_g.c
 * Date: 2022-02-11 13:33:11
 * LastEditTime: 2022-02-18 09:19:07
 * Description:  This files is for gloabl parameters
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   Zhugengyu  2022/2/7	init commit
 */

/***************************** Include Files *********************************/
#include "parameters.h"
#include "fusb_private.h"

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/************************** Variable Definitions *****************************/

const FUsbConfig FUSBHC_CONFIG_TBL[1] =
{
    [0] = 
    {
        .instance_id = 0,
        .base_addr = 0,
        .memp_beg = 0,
        .memp_end = 0,
        .pcie_mode = TRUE
    },
};


/*****************************************************************************/

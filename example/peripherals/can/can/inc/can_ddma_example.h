/*
 * Copyright : (C) 2023 Phytium Information Technology, Inc.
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
 * FilePath: can_ddma_example.h
 * Date: 2024-05-24 14:53:42
 * LastEditTime: 2024-05-24 17:57:24
 * Description:  This file is for can transfer under control of DDMA example function definition.
 *
 * Modify History:
 *  Ver     Who          Date             Changes
 * -----   ------      --------    --------------------------------------
 *  1.0    huangjin    2024/5/24     first release
 */

#ifndef  CAN_DDMA_EXAMPLE_H
#define  CAN_DDMA_EXAMPLE_H
/***************************** Include Files *********************************/
#include <stdio.h>
#include <string.h>

#include "ftypes.h"
#include "fdebug.h"
#include "fsleep.h"
#include "fcpu_info.h"
#include "finterrupt.h"
#include "fparameters.h"

#ifdef __cplusplus
extern "C" 
{
#endif
/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/

/************************** Function Prototypes ******************************/
/* entry function for can transfer under control of DDMA example */
#if defined(CONFIG_E2000D_DEMO_BOARD) || defined(CONFIG_E2000Q_DEMO_BOARD)
#include "fcan.h"
#include "fddma.h"
#include "fddma_hw.h"

int FCanDdmaExample(void);
#endif

#ifdef __cplusplus
}
#endif

#endif
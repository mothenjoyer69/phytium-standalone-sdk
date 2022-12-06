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
 * FilePath: fmodbus_example.h
 * Date: 2022-10-13 18:04:24
 * LastEditTime: 2022-10-13 18:04:24
 * Description:  This file is for example .h
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#ifndef EXAMPLE_MODBUS_H
#define EXAMPLE_MODBUS_H

#ifdef __cplusplus
extern "C"
{
#endif
/***************************** Include Files *********************************/
#include "ferror_code.h"
/**************************** Type Definitions *******************************/

void FModbusRun( u8 id ,u32 baudrate);

#ifdef __cplusplus
}
#endif

#endif
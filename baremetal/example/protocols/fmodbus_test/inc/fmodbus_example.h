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
 * Description:  This file is for modbus_example defintion
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0  liushengming 2022/10/13 init
 */
#ifndef FMODBUS_EXAMPLE_H
#define FMODBUS_EXAMPLE_H

#include "ferror_code.h"
#ifdef __cplusplus
extern "C"
{
#endif
/***************************** Include Files *********************************/

/**************************** Type Definitions *******************************/

void FModbusRun(u8 id, u32 baudrate);

#ifdef __cplusplus
}
#endif

#endif
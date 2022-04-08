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
 * FilePath: fi2c_slave_example.h
 * Date: 2022-02-10 14:53:41
 * LastEditTime: 2022-02-17 17:41:25
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#ifndef  EXAMPLE_I2C_SLAVE_H
#define  EXAMPLE_I2C_SLAVE_H

#ifdef __cplusplus
extern "C"
{
#endif

int FI2cSlaveInit(u32 instance_id);
int FI2cSlaveDump(void);
#if 0
int FI2cSlaveWrite(const u8 *buf_p, u32 buf_len);
int FI2cSlaveRead(u8 *buf_p, u32 buf_len);
#endif

#ifdef __cplusplus
}
#endif

#endif
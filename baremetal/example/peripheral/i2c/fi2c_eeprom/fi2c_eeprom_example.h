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
 * FilePath: fi2c_eeprom_example.h
 * Date: 2022-02-10 14:53:41
 * LastEditTime: 2022-02-17 17:40:54
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#ifndef EXAMPLE_I2C_EEPROM_H
#define EXAMPLE_I2C_EEPROM_H

#ifdef __cplusplus
extern "C"
{
#endif

#include "ft_types.h"
#include "fi2c.h"

#define AT24C02_ADDR 0x50     /* eeprom slave address */
#define AT24C02_CHIP_SEL 0x07 /* eeprom chip select */
/* 
    eeprom page size, 
    one cannot write more bytes to eeprom more than 
    this size 
*/
#define AT24C02_BLK_SIZE 8

    int FI2cEepromExample(u32 instance_id);
    int FI2cEepromInit(u32 instance_id, int speed_rate);
    int FI2cEepromDeinit(void);
    int FI2cEepromWrite(const u8 *buf_p, u32 buf_len, u8 inchip_offset);
    int FI2cEepromRead(u8 *buf_p, u32 buf_len, u8 inchip_offset);
    int FI2cEepromDriverInfo(void);

#ifdef __cplusplus
}
#endif

#endif
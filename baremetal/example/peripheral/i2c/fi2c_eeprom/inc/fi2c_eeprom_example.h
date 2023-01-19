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
 * Description:  This file is for i2c eeprom defintion
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0  liushengming 2022/02/17    first commit
 */

#ifndef EXAMPLE_I2C_EEPROM_H
#define EXAMPLE_I2C_EEPROM_H

#ifdef __cplusplus
extern "C"
{
#endif

#include "ftypes.h"
#include "fi2c.h"
#include "sdkconfig.h"

#define AT24CXX_MEM_BYTE_LEN 1 /*1->8bit ~ 4->32bit*/

#define AT24C02_ADDR 0x50     /* eeprom slave address */
#define AT24C02_CHIP_SEL 0x07 /* eeprom chip select */

#define AT24C04_ADDR 0x50     /* eeprom slave address */
#define AT24C04_BANK0_SEL 0x06 /* eeprom 0~255 select */
#define AT24C04_BANK1_SEL 0x07 /* eeprom 256~211 select */


/*
    eeprom page size,
    one cannot write more bytes to eeprom more than
    this size
*/
#ifdef CONFIG_EEPROM_AT24C02
#define EEPROM_MAX_SIZE 2048
#define EEPROM_MAX_LENGTH 256
#define EEPROM_PER_PAGE_SIZE 8
#define EEPROM_MAX_PAGE AT24C02_MAX_LENGTH/EEPROM_PER_PAGE_SIZE
#endif

#ifdef CONFIG_EEPROM_AT24C04
#define EEPROM_MAX_SIZE 4096
#define EEPROM_MAX_LENGTH 512
#define EEPROM_PER_PAGE_SIZE 16
#define EEPROM_MAX_PAGE AT24C04_MAX_LENGTH/EEPROM_PER_PAGE_SIZE
#endif

int FI2cEepromExample(u32 instance_id);
int FI2cEepromInit(u32 instance_id, int speed_rate);
int FI2cEepromDeinit(void);
int FI2cEepromWrite(u8 type, const u8 *buf_p, u32 buf_len, u32 inchip_offset);
int FI2cEepromRead(u8 type, u8 *buf_p, u32 buf_len, u32 inchip_offset);
int FI2cEepromDriverInfo(void);

#ifdef __cplusplus
}
#endif

#endif

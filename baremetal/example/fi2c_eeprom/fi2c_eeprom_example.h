/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-10-22 10:31:36
 * @LastEditTime: 2021-10-28 10:25:44
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#ifndef  EXAMPLE_I2C_EEPROM_H
#define  EXAMPLE_I2C_EEPROM_H

#ifdef __cplusplus
extern "C"
{
#endif

#define AT24C02_ADDR                 0x50 /* eeprom slave address */
#define AT24C02_CHIP_SEL             0x07 /* eeprom chip select */
/* 
    eeprom page size, 
    one cannot write more bytes to eeprom more than 
    this size 
*/
#define AT24C02_BLK_SIZE             8

int FI2cEepromExample(u32 instance_id);
int FI2cEepromInit(u32 instance_id);
int FI2cEepromWrite(const u8 *buf_p, u32 buf_len, u8 inchip_offset);
int FI2cEepromRead(u8 *buf_p, u32 buf_len, u8 inchip_offset);
int FI2cEepromDriverInfo();

#ifdef __cplusplus
}
#endif

#endif
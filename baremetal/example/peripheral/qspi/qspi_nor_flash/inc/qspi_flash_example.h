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
 * FilePath: qspi_flash_example.h
 * Date: 2022-03-18 15:41:55
 * LastEditTime: 2022-03-18 15:41:55
 * Description:  This file is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#ifndef  QSPI_FLASH_EXAMPLE_H
#define  QSPI_FLASH_EXAMPLE_H

#ifdef __cplusplus
extern "C"
{
#endif

    u32 FQspiInit(void);
    u32 NorFlashReadID(void);
    u32 NorFlashReadSfdp(u32 offset);
    u32 NorFlashWrite(u32 flash_addr, char *strs[]);
    u32 NorFlashRead(u8 cmd, u32 flash_addr);
    u32 NorFlashReadRegister(u32 offset);
    void FQspiCsNumSetTest(u8 channel);
    void FQspiCsFuncGet(u8 channel);
    u32 NorFlashPortRead(u32 offset, u8 len);
    u32 NorFlashPortWrite(u32 flash_addr, char *strs[]);

#ifdef __cplusplus
}
#endif

#endif
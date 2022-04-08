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
 * FilePath: fqspi_hw.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 09:00:41
 * Description:  
 * This file is for 
 * 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.1   wangxiaodong  2021.11.12  re-construct
 * 1.2   wangxiaodong  2022.3.27   re-construct
 */

#include "fqspi_hw.h"

void FQspiWriteReg(uintptr addr, u32 reg, u32 value)
{
    /*write to register */
    FQSPI_WRITE_REG32(addr, reg, value);
}

u32 FQspiReadReg(uintptr addr, u32 reg)
{
    u32 value = 0;
    /*read register */
    value = FQSPI_READ_REG32(addr, reg);
    return value;
}

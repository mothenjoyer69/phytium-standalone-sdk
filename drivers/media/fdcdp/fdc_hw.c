/*
 * Copyright : (C) 2024 Phytium Information Technology, Inc.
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
 * FilePath: fdc_hw.c
 * Date: 2024-09-17 22:53:24
 * LastEditTime: 2024/09/19  12:5:25
 * Description:  This file is for This file is for Handling the hardware register and
 *               providing some function interface
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 *  1.0  Wangzq     2024/09/19  Modify the format and establish the version
 */


/***************************** Include Files *********************************/

#include "ftypes.h"
#include "fdrivers_port.h"

#include "fdc_hw.h"
/***************************** Macro Definitions **********/

/***************************** Type Definitions **********/

/***************************** Function Prototypes **********/
/**
 * @name: FDcChannelRegRead
 * @msg:  read the data of dc channel register
 * @param {uintptr} addr is the address of the dc baseaddr
 * @param {uintptr} offset is the register address offset
 * @return data, is the data you want to read from the dc channel addr
 */
u32 FDcChannelRegRead(uintptr addr, uintptr offset)
{
    u32 data;
    data = FDC_READ_REG32(addr, offset);
    return data;
}

/**
 * @name: FDcChannelRegWrite
 * @msg:  write the data to the channel of DcDp
 * @param {uintptr} addr is the address of the dc baseaddr
 * @param {uintptr} offset is the register address offset
 * @param {u32} data is the The value that you want to write to the
 * register in a specified group
 * @return Null
 */
void FDcChannelRegWrite(uintptr addr, uintptr offset, u32 data)
{
    FDC_WRITE_REG32(addr  + offset, data);
    return;
}



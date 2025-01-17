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
 * FilePath: fdc_hw.h
 * Date: 2024-09-17 14:53:42
 * LastEditTime: 2024-09-19 08:29:10
 * Description:  This file is for providing some hardware register and function definition
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 *  1.0  Wangzq     2024/09/19   Modify the format and establish the version
 */

#ifndef FDC_HW_H
#define FDC_HW_H

/***************************** Include Files *********************************/

#include "ftypes.h"
#include "ferror_code.h"
#include "fdrivers_port.h"
#include "fio.h"

#ifdef __cplusplus
extern "C"
{
#endif
/************************** Constant Definitions *****************************/

#define FDC_READ_REG32(addr, reg_offset) FtIn32((addr) + (u32)(reg_offset))
#define FDC_WRITE_REG32(addr, reg_value) FtOut32(addr, (u32)(reg_value))
#define FDC_PHY_ALIGN(data, Offset) ((data + Offset - 1) & ~(Offset - 1))

/***************************** Macro Definitions **********/


/* write the data to the channel of DcDp */
void FDcChannelRegWrite(uintptr addr, uintptr offset, u32 data);

/* read the data from the channel of DcDp */
u32 FDcChannelRegRead(uintptr addr, uintptr offset);

#ifdef __cplusplus
}
#endif

#endif /* FDC_HW_H */
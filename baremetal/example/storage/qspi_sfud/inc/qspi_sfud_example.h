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
 * FilePath: qspi_sfud_example.h
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:46:03
 * Description:  This file is for the qspi sfud test example functions definition
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   wangxiaodong  2022/3/29    first release
 * 1.1   wangxiaodong  2022/9/9     improve functions
 */

#ifndef  QSPI_SFUD_EXAMPLE_H
#define  QSPI_SFUD_EXAMPLE_H

#include "ftypes.h"

#ifdef __cplusplus
extern "C"
{
#endif

int FQspiSfudInit(void);

int FQspiSfudRead(u32 addr, u8 *read_buf, fsize_t read_sz);

int FQspiSfudWrite(u32 addr, const u8 *write_buf, fsize_t write_sz);

int FQspiSfudErase(u32 addr, fsize_t erase_sz);

int FQspiSfudReadStatus(u8 *status_p);

int FQspiSfudWriteStatus(u8 status, boolean is_volatile);

int FQspiSfudBench(void);

int FQspiSfudAutoTest(void);

void FQspiSetupSystick(void);

u32 FQspiGetTick(void);

u32 FQspiTickCastSeconds(u32 tick);

u32 FQspiTickCastMilliSec(u32 tick);

#ifdef __cplusplus
}
#endif

#endif
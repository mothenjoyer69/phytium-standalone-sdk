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
 * FilePath: sfud_ops.h
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 08:24:52
 * Description:  This files is for the spi sfud ops functions definition
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhugengyu  2022/4/15    first release
 */

#ifndef  EXAMPLE_SFUD_OPS_H
#define  EXAMPLE_SFUD_OPS_H

#ifdef __cplusplus
extern "C"
{
#endif
/***************************** Include Files *********************************/

#include "ftypes.h"

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/
int FSpimSfudInit(void);
int FSpimSfudRead(u32 addr, u8 *read_buf, fsize_t read_sz);
int FSpimSfudWrite(u32 addr, const u8 *write_buf, fsize_t write_sz);
int FSpimSfudErase(u32 addr, fsize_t erase_sz);
int FSpimSfudReadStatus(u8 *status_p);
int FSpimSfudWriteStatus(u8 status, boolean is_volatile);
int FSpimSfudBench(void);

#ifdef __cplusplus
}
#endif

#endif
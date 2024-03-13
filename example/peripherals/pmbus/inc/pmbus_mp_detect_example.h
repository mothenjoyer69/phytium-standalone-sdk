/*
 * Copyright : (C) 2023 Phytium Information Technology, Inc.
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
 * FilePath: pmbus_mp_detect_example.h
 * Date: 2023-10-08 17:15:16
 * LastEditTime: 2023-10-08 17:15:16
 * Description:  This file is for pmbus mp chip detect example defintion.
 *
 * Modify History:
 *  Ver      Who         Date         Changes
 * -----   ------      --------    --------------------------------------
 *  1.0  liqiaozhong  2023/10/08   add mp detect and voltage examples
 */

#ifndef PMBUS_MP_DETECT_EXAMPLE_H
#define PMBUS_MP_DETECT_EXAMPLE_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* includes */
#include "ftypes.h"

/* global functions */
int FPmbusMpWriteExample(u8 reg_id, int size, u8* data);
int FPmbusMpReadExample(u8 reg_id, int size, u8* data);
int FPmbusMpDetectExample(void);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif  /* PMBUS_MP_DETECT_EXAMPLE_H */

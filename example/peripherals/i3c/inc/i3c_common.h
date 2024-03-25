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
 * FilePath: i3c_common.h
 * Date: 2022-02-25 14:53:42
 * LastEditTime: 2022-02-28 17:46:03
 * Description:  This file is for i3c common definition
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhangyan   2023/10/12   first release
 */
#ifndef  I3C_COMMON_H
#define  I3C_COMMON_H

#ifdef __cplusplus
extern "C"
{
#endif

#include "fdebug.h"

#define I3C_TEST_DEBUG_TAG "RTC_TEST"
#define I3C_TEST_DEBUG(format, ...) FT_DEBUG_PRINT_I(I3C_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define I3C_TEST_INFO(format, ...) FT_DEBUG_PRINT_W(I3C_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define I3C_TEST_ERROR(format, ...) FT_DEBUG_PRINT_E(I3C_TEST_DEBUG_TAG, format, ##__VA_ARGS__)

#ifdef __cplusplus
}
#endif

#endif
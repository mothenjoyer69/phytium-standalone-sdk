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
 * FilePath: media_test_example.h
 * Date: 2022-12-06 14:53:41
 * LastEditTime: 2022-12-06 17:36:39
 * Description:  This file is for defining the function
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 *  1.0  Wangzq     2022/12/20   Modify the format and establish the version
 */

#ifndef MEDIA_TEST_EXAMPLE_H
#define MEDIA_TEST_EXAMPLE_H

#include "ftypes.h"
#include "ferror_code.h"
#include "fdcdp_param.h"


FError FMediaDisplayTest(u32 channel_num, u32 mode_id);

#endif
/*
 * Copyright : (C) 2024 Phytium Information Technology, Inc.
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
 * FilePath: helper.h
 * Created Date: 2024-05-14 10:51:06
 * Last Modified: 2024-07-03 11:21:58
 * Description:  This file is for helper functions.
 * 
 * Modify History:
 *   Ver      Who        Date               Changes
 * -----  ----------  --------  ---------------------------------
 *  1.0    liusm    2024-05-14 10:51:06  First version.
 */

#ifndef HELPER_H_
#define HELPER_H_

#include "ftypes.h"

#if defined __cplusplus
extern "C" {
#endif

int init_system(void);
void cleanup_system(void);

#if defined __cplusplus
}
#endif

#endif /*  */

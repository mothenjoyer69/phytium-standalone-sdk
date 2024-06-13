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
 * FilePath: delay_test_example.h
 * Date: 2024-05-27 17:55:49
 * LastEditTime: 2024-05-28 13:36:11
 * Description:  This file is for delay test function definition.
 * Modify History:
 *  Ver      Who        Date         Changes
 * -----   -------    --------     --------------------------------------
 *  1.0    liyilun  2024/05/27  first commit
 */

#ifndef  DELAY_TEST_EXAMPLE_H
#define  DELAY_TEST_EXAMPLE_H

#ifdef __cplusplus
extern "C"
{
#endif
/***************************** Include Files *********************************/
#include "ftypes.h"
#include "fkernel.h"
/**************************** Type Definitions *******************************/

/************************** Function Prototypes ******************************/

typedef enum
{
    SECOND,
    MILLISEC,
    MICROSEC,
    GPIO_REVERSE
}TimeType;

typedef void (*TimeTestHandler)(u32,u32);

int FDelayTestExample(TimeType timeType);

#ifdef __cplusplus
}
#endif

#endif
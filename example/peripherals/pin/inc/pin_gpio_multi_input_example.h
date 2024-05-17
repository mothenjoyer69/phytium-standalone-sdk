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
 * FilePath: pin_gpio_multi_input_example.h
 * Date: 2022-03-01 16:58:44
 * LastEditTime: 2022-03-05 12:46:07
 * Description:  This file is for gpio interrupt tigger function definition.
 * Modify History:
 *  Ver      Who        Date         Changes
 * -----   -------    --------     --------------------------------------
 *  1.0  zhugengyu  2024/05/09   first commit
 */

#ifndef  PIN_GPIO_MULTI_INPUT_EXAMPLE_H
#define  PIN_GPIO_MULTI_INPUT_EXAMPLE_H

#ifdef __cplusplus
extern "C"
{
#endif
/***************************** Include Files *********************************/
#include "ftypes.h"
#include "fgpio.h"
#include "fkernel.h"
/**************************** Type Definitions *******************************/

/************************** Function Prototypes ******************************/
int FPinGpioMultiInputExample(void);

#ifdef __cplusplus
}
#endif

#endif
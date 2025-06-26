/*
 * Copyright (C) 2022, Phytium Technology Co., Ltd.   All Rights Reserved.
 *
 * Licensed under the BSD 3-Clause License (the "License"); you may not use
 * this file except in compliance with the License. You may obtain a copy of
 * the License at
 *
 *     https://opensource.org/licenses/BSD-3-Clause
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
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
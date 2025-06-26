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
 * FilePath: pin_gpio_pwm_example.h
 * Date: 2022-03-01 13:16:42
 * LastEditTime: 2022-03-05 14:28:08
 * Description:  This file is for gpio pwm output function definition.
 * Modify History:
 *  Ver      Who        Date         Changes
 * -----   -------    --------     --------------------------------------
 *  1.0  liqiaozhong  2023/03/05   first commit
 *  2.0  zhugengyu    2024/5/8     update interface to use gpio by pin
 */

#ifndef  PIN_GPIO_PWM_EXAMPLE_H
#define  PIN_GPIO_PWM_EXAMPLE_H

#ifdef __cplusplus
extern "C"
{
#endif
/***************************** Include Files *********************************/
#include "ftypes.h"
#include "fgpio.h"
#include "fkernel.h"
/**************************** Type Definitions *******************************/
typedef struct /* pwm instance */
{
    FGpio *pin_instance;
    u32 range;
    volatile boolean is_running;
    u32 duty;
    FGpioVal level;
    u32 count;
} FSoftPwm; 

enum
{
    FGPIO_SW_PWM_OK = 0,
    FGPIO_SW_PWM_INVALID_INPUT = 1,
    FGPIO_SW_PWM_INIT_FAILED = 2,
    FGPIO_SW_PWM_PIN_NOT_SUPPORT = 3,
    FGPIO_SW_PWM_NOT_INITED = 4,
    FGPIO_SW_PWM_IRQ_NOT_SETUP = 5,
    FGPIO_SW_PWM_TIMEOUT = 6,
    FGPIO_SW_PWM_INVALID_STATE = 102
};
/************************** Function Prototypes ******************************/
int FPinGpioPwmExample(void);

#ifdef __cplusplus
}
#endif

#endif
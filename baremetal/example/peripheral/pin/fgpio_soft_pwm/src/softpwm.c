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
 * FilePath: softpwm.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 08:25:29
 * Description:  This files is for software pwm implementation
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhugengyu  2022-3-3     init commit
 */


/***************************** Include Files *********************************/
#include "ft_assert.h"
#include "fsleep.h"

#include "softpwm.h"

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/************************** Variable Definitions *****************************/

/*****************************************************************************/
/**
 * @name: Start
 * @msg: 启动PWM输出
 * @return {*}
 * @param {FSoftPwm} *pwm
 */
static void Start(FSoftPwm *const pwm)
{
    FASSERT(pwm);
    FASSERT(FALSE == pwm->is_running);

    /* start with low level */
    pwm->level = FGPIO_PIN_LOW;
    FGpioOpsSetPinVal(pwm->gpio_pin, pwm->level);

    pwm->value = 0;
    pwm->cur_value = 0;
    pwm->count = 1;

    pwm->is_running = TRUE;

    return;
}

/**
 * @name: Stop
 * @msg: 停止PWM输出
 * @return {*}
 * @param {FSoftPwm} *pwm
 */
static void Stop(FSoftPwm *const pwm)
{
    FASSERT(pwm);
    FASSERT(TRUE == pwm->is_running);

    /* endup with low level */
    pwm->is_running = FALSE;
    FGpioOpsSetPinVal(pwm->gpio_pin, FGPIO_PIN_LOW);

    return;
}

/**
 * @name: Write
 * @msg: 更新PWM的值
 * @return {*}
 * @param {FSoftPwm} *pwm
 * @param {u32} value
 */
static void Write(FSoftPwm *const pwm, u32 value)
{
    FASSERT(pwm);
    FASSERT(value <= pwm->range);
    
    pwm->value = value;
    
    return;
}

/**
 * @name: ClockTick
 * @msg: Tick回调函数
 * @return {*}
 * @param {FSoftPwm} *pwm
 */
static void ClockTick(FSoftPwm *const pwm)
{
    FASSERT(pwm);
    if (pwm->is_running)
    {
        FGpioPinVal new_level = FGPIO_PIN_LOW;
        if (pwm->cur_value > 0)
        {
            if (pwm->cur_value < pwm->range)
            {
                /* toggle level if over-pass PWM range */
                new_level = (pwm->count <= pwm->cur_value) ? FGPIO_PIN_HIGH: FGPIO_PIN_LOW;
            }
            else
            {
                new_level = FGPIO_PIN_HIGH;
            }
        }

        if (pwm->level != new_level)
        {
            pwm->level = new_level;
            FGpioOpsSetPinVal(pwm->gpio_pin, new_level);
        }

        if (++pwm->count > pwm->range)
        {
            pwm->cur_value = pwm->value;
            pwm->count = 1;
        }
    }

    return;
}

/**
 * @name: FSoftPwmSetup
 * @msg: 初始化PWM实例
 * @return {int} 0 表示初始化成功
 * @param {FSoftPwm} *pwm
 * @param {FGpioOpsPin} pin
 * @param {u32} range
 */
int FSoftPwmSetup(FSoftPwm *const pwm, const FGpioOpsPin pin, u32 range)
{
    FASSERT(pwm);

    int ret = FGpioOpsSetupPin(pin, FALSE);
    if (FGPIO_OPS_OK != ret)
        return ret;

    if (range == 0)
        return FSOFTPWM_INVLIAD_INPUT;

    pwm->start = Start;
    pwm->stop = Stop;
    pwm->write = Write;
    pwm->clock_tick = ClockTick;

    pwm->gpio_pin = pin; /* pin to output PWM */
    pwm->range = range; /* ranage of PWM */
    pwm->is_running = FALSE;

    return ret;
}

/**
 * @name: FSoftPwmRevoke
 * @msg: 去初始化PWM实例
 * @return {*}
 * @param {FSoftPwm} *pwm
 */
void FSoftPwmRevoke(FSoftPwm *const pwm)
{
    FASSERT(pwm);
    FASSERT(FALSE == pwm->is_running);
}

void FSoftPwmTestDelay(FSoftPwm *const pwm, u32 us)
{
    FASSERT(pwm);
    FGpioOpsSetPinVal(pwm->gpio_pin, FGPIO_PIN_LOW);
    fsleep_millisec(10);
    FGpioOpsSetPinVal(pwm->gpio_pin, FGPIO_PIN_HIGH);
    FGpioOpsSetPinVal(pwm->gpio_pin, FGPIO_PIN_LOW);
    fsleep_microsec(us);
    FGpioOpsSetPinVal(pwm->gpio_pin, FGPIO_PIN_HIGH);
    fsleep_millisec(10);
    FGpioOpsSetPinVal(pwm->gpio_pin, FGPIO_PIN_LOW);
    return;
}
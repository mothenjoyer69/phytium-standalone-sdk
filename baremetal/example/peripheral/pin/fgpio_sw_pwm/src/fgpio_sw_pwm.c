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
 * FilePath: fgpio_ops_test.c
 * Date: 2022-08-17 15:18:27
 * LastEditTime: 2022-08-17 15:18:27
 * Description:  This files is for providing functions to file cmd_fgpio_sw_pwm.c
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0.0 liqiaozhong 2022.10.15 created this file and added new functions including pin initialization 
 *                              functions and pwm operation functions etc
 */
/***************************** Include Files *********************************/
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#include "finterrupt.h"
#include "fparameters.h"
#include "fdebug.h"
#include "fsleep.h"
#include "fcpu_info.h"

#include "fgpio.h"
#include "fgpio_sw_pwm.h"
#include "fpinctrl.h"
/************************** Constant Definitions *****************************/
/**************************** Type Definitions *******************************/
typedef struct
{
    FGpio ctrl;
    FGpioPin pins[FGPIO_PORT_NUM][FGPIO_PIN_NUM];
    boolean init_ok;
} FGpioOps;
/************************** Variable Definitions *****************************/
static FGpioOps gpio[FGPIO_NUM];
/***************** Macros (Inline Functions) Definitions *********************/
#define FGPIO_SW_PWM_DEBUG_TAG "FGPIO-SW-PWM"
#define FGPIO_SW_PWM_ERROR(format, ...) FT_DEBUG_PRINT_E(FGPIO_SW_PWM_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGPIO_SW_PWM_WARN(format, ...)  FT_DEBUG_PRINT_W(FGPIO_SW_PWM_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGPIO_SW_PWM_INFO(format, ...)  FT_DEBUG_PRINT_I(FGPIO_SW_PWM_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGPIO_SW_PWM_DEBUG(format, ...) FT_DEBUG_PRINT_D(FGPIO_SW_PWM_DEBUG_TAG, format, ##__VA_ARGS__)
/************************** Function Prototypes ******************************/
#if defined(CONFIG_TARGET_F2000_4) || defined(CONFIG_TARGET_D2000)
/**
 * @name: FGpioPwmSetPinMux
 * @msg: D2000设置引脚复用为GPIO
 * @return {int} FGPIO_SW_PWM_OK 表示操作成功
 * @param {FGpioOpsPin} pin GPIO 引脚
 * @param {boolean} enabled TRUE: 使能 GPIO 引脚, FALSE: 去使能 GPIO 引脚
 * @param {FPinPull} pull 引脚上下拉设置
 */
static int FGpioPwmSetPinMux(u32 pin_index, boolean enabled, FPinPull pull)
{
    int ret = FGPIO_SW_PWM_OK;
    u32 ctrl_id = FGPIO_OPS_PIN_CTRL_ID(pin_index);
    u32 port_id = FGPIO_OPS_PIN_PORT_ID(pin_index);
    u32 pin_id = FGPIO_OPS_PIN_ID(pin_index);

    /* unsupported pin will return*/
    if (FGPIO_ID_0 == ctrl_id)
    {
        if (FGPIO_PORT_A == port_id)
        {
            switch (pin_id)
            {
                case FGPIO_PIN_0:
                    FPinSetFunc(FIOCTRL_CRU_CLK_OBV_PAD, enabled ? FPIN_FUNC1 : FPIN_FUNC0); /* gpio0_porta_0 */
                    FPinSetPull(FIOCTRL_CRU_CLK_OBV_PAD, pull);
                    break;
                default:
                    ret = FGPIO_SW_PWM_PIN_NOT_SUPPORT;
                    break;
            }
        }
        else if (FGPIO_PORT_B == port_id)
        {
            ret = FGPIO_SW_PWM_PIN_NOT_SUPPORT;
        }
    }
    else if (FGPIO1_ID == ctrl_id)
    {
        if (FGPIO_PORT_A == port_id)
        {
            switch (pin_id)
            {
                case FGPIO_PIN_5:
                    FPinSetFunc(FIOCTRL_SPI0_CSN0_PAD, enabled ? FPIN_FUNC1 : FPIN_FUNC0); /* gpio1_porta_5 */
                    FPinSetPull(FIOCTRL_SPI0_CSN0_PAD, pull);
                    break;
                case FGPIO_PIN_6:
                    FPinSetFunc(FIOCTRL_SPI0_SCK_PAD, enabled ? FPIN_FUNC1 : FPIN_FUNC0);  /* gpio1_porta_6 */
                    FPinSetPull(FIOCTRL_SPI0_SCK_PAD, pull);
                    break;
                case FGPIO_PIN_7:
                    FPinSetFunc(FIOCTRL_SPI0_SO_PAD, enabled ? FPIN_FUNC1 : FPIN_FUNC0);  /* gpio1_porta_7 */
                    FPinSetPull(FIOCTRL_SPI0_SO_PAD, pull);
                    break;
                default:
                    ret = FGPIO_SW_PWM_PIN_NOT_SUPPORT;
                    break;
            }
        }
        else if (FGPIO_PORT_B == port_id)
        {
            ret = FGPIO_SW_PWM_PIN_NOT_SUPPORT;
        }
    }

    return ret;
}
#endif

/**
 * @name: FGpioOpsSetPin
 * @msg: GPIO控制器、引脚初始化与复用设置
 * @return {int} FGPIO_SW_PWM_OK 表示操作成功
 * @param {u32} pin_index GPIO引脚信息
 * @param {FGpioOpsPinConfig} GPIO设置要求
 */

int FGpioOpsSetupPin(u32 pin_index, FGpioOpsPinConfig *config)
{
    u32 ctrl_id = FGPIO_OPS_PIN_CTRL_ID(pin_index);
    u32 port_id = FGPIO_OPS_PIN_PORT_ID(pin_index);
    u32 pin_id = FGPIO_OPS_PIN_ID(pin_index);
    FGpioPinId gpio_pin_id;
    FError err = FGPIO_SUCCESS;
    FGpio *instance = &gpio[ctrl_id].ctrl;
    FGpioPin *pin_instance = &gpio[ctrl_id].pins[port_id][pin_id];

    if (ctrl_id >= FGPIO_NUM)
    {
        return FGPIO_SW_PWM_INVALID_INPUT;
    }
    if (FALSE == gpio[ctrl_id].init_ok) /* init ctrl if needed */
    {
        FGpioConfig input_cfg = *FGpioLookupConfig(ctrl_id);
        memset(instance, 0, sizeof(*instance));

        err = FGpioCfgInitialize(instance, &input_cfg);
        if (FGPIO_SUCCESS != err)
        {
            return FGPIO_SW_PWM_INIT_FAILED;
        }

        gpio[ctrl_id].init_ok = TRUE;
    }

    /* setup pin mux */
#if defined(CONFIG_TARGET_F2000_4) || defined(CONFIG_TARGET_D2000)
    FGpioPwmSetPinMux(pin_index, TRUE, FPIN_PULL_NONE);/* 用于FT2000/4和D2000平台的GPIO复用 */
#elif defined(CONFIG_TARGET_E2000)
    FIOPadSetGpioMux(ctrl_id, pin_id); /* 用于E2000平台的GPIO复用 */
#else
#error "Invalid target board !!!"
#endif

    if (FT_COMPONENT_IS_READY == pin_instance->is_ready)
    {
        FGpioPinDeInitialize(pin_instance);
    }

    gpio_pin_id.ctrl = ctrl_id;
    gpio_pin_id.port = port_id;
    gpio_pin_id.pin = pin_id;
    err = FGpioPinInitialize(instance, pin_instance, gpio_pin_id);
    if (FGPIO_SUCCESS != err)
    {
        FGPIO_SW_PWM_ERROR("init pin %d-%d failed, err: 0x%x",
                           port_id, pin_id,
                           err);
        return FGPIO_SW_PWM_INIT_FAILED;
    }

    FGpioSetDirection(pin_instance, config->direction);
    return FGPIO_SW_PWM_OK;
}

/**
 * @name: GpioOpsSetPinVal
 * @msg: 设置 GPIO 引脚输出值
 * @return {int} FGPIO_SW_PWM_OK 表示操作成功
 * @param {u32} pin_index GPIO 引脚
 * @param {u32} level 引脚输出电平，FGPIO_PIN_LOW: 低电平, FGPIO_PIN_HIGH: 高电平
 */
static int GpioOpsSetPinVal(u32 pin_index, u32 level)
{
    u32 ctrl_id = FGPIO_OPS_PIN_CTRL_ID(pin_index);
    u32 port_id = FGPIO_OPS_PIN_PORT_ID(pin_index);
    u32 pin_id = FGPIO_OPS_PIN_ID(pin_index);
    FGpio *instance = &gpio[ctrl_id].ctrl;
    FGpioPin *pin_instance = &gpio[ctrl_id].pins[port_id][pin_id];

    if (FGPIO_OPS_LEVEL_HIGH == level)
    {
        (void)FGpioSetOutputValue(pin_instance, FGPIO_PIN_HIGH);
    }
    else
    {
        (void)FGpioSetOutputValue(pin_instance, FGPIO_PIN_LOW);
    }

    return FGPIO_SW_PWM_OK;
}

/**
 * @name: FGpioOpsGetPinVal
 * @msg: 获取 GPIO 引脚输入值
 * @return {u32} level 引脚输出电平，FGPIO_PIN_LOW: 低电平, FGPIO_PIN_HIGH: 高电平
 * @param {u32} pin_index GPIO 引脚
 */
u32 FGpioOpsGetPinVal(u32 pin_index)
{
    u32 ctrl_id = FGPIO_OPS_PIN_CTRL_ID(pin_index);
    u32 port_id = FGPIO_OPS_PIN_PORT_ID(pin_index);
    u32 pin_id = FGPIO_OPS_PIN_ID(pin_index);
    FGpio *instance = &gpio[ctrl_id].ctrl;
    FGpioPin *pin_instance = &gpio[ctrl_id].pins[port_id][pin_id];

    return FGpioGetInputValue(pin_instance);
}

/**
 * @name: PwmStart
 * @msg: 启动PWM输出
 * @return {*}
 * @param {FSoftPwm} *pwm
 */
static void PwmStart(FSoftPwm *const pwm)
{
    FASSERT(pwm);
    FASSERT(FALSE == pwm->is_running);

    /* start with low level */
    pwm->level = FGPIO_PIN_LOW;
    GpioOpsSetPinVal(pwm->pin_index, pwm->level);

    pwm->duty = 0;
    pwm->count = 1;

    pwm->is_running = TRUE;
    FGPIO_SW_PWM_DEBUG("Start PWM with duty:%d count:%d!!!\r\n",
                       pwm->duty,
                       pwm->count);

}

/**
 * @name: FSoftPwmSetup
 * @msg: 初始化PWM
 * @return {int} 0 表示初始化成功
 * @param {FSoftPwm} *pwm
 * @param {FGpioOpsPin} pin
 * @param {u32} range
 */
int FSoftPwmSetup(FSoftPwm *const pwm, u32 pin_index, u32 range)
{
    FASSERT(pwm);

    if (range == 0)
    {
        return FGPIO_SW_PWM_INVALID_INPUT;
    }

    pwm->pin_index = pin_index; /* pin to output PWM */
    pwm->range = range; /* 表示每隔多少次系统tick，输出一个波形 */
    pwm->is_running = FALSE;

    PwmStart(pwm);/* 启动pwm输出，包含引脚设置 */

    return FGPIO_SW_PWM_OK;
}

/**
 * @name: FPwmStop
 * @msg: 停止PWM输出
 * @return {*}
 * @param {FSoftPwm} *pwm
 */
void FPwmStop(FSoftPwm *const pwm)
{
    FASSERT(pwm);
    FASSERT(TRUE == pwm->is_running);

    /* endup with low level */
    pwm->is_running = FALSE;
    GpioOpsSetPinVal(pwm->pin_index, FGPIO_PIN_LOW);
    FGPIO_SW_PWM_DEBUG("Stop PWM with level:%d!!!\r\n", FGPIO_PIN_LOW);
}

/**
 * @name: FPwmSetDuty
 * @msg: 设置占空比
 * @return {*}
 * @param {FSoftPwm} *pwm
 * @param {u32} duty
 */
void FPwmSetDuty(FSoftPwm *const pwm, u32 duty)
{
    FASSERT(pwm);
    FASSERT(duty <= pwm->range);

    pwm->duty = duty;
    FGPIO_SW_PWM_DEBUG("Set PWM duty as %f!!! \r\n", duty);
}

/**
 * @name:FPwmTickInterruptHandler
 * @msg: Tick回调函数，在软件层面实现输出目标波形逻辑
 * @return {*}
 * @param {FSoftPwm} *pwm
 */
void FPwmTickInterruptHandler(FSoftPwm *const pwm)
{
    FASSERT(pwm);
    if (pwm->is_running)
    {
        FGpioPinVal new_level = FGPIO_PIN_LOW;
        if (pwm->duty > 0)
        {
            if (pwm->duty < pwm->range)/*duty means PWM duty ratio*/
            {
                /* toggle level if over-pass PWM range */
                new_level = (pwm->count <= pwm->duty) ? FGPIO_PIN_HIGH : FGPIO_PIN_LOW;
            }
            else
            {
                new_level = FGPIO_PIN_HIGH;
            }
        }
        if (pwm->level != new_level)
        {
            pwm->level = new_level;
            GpioOpsSetPinVal(pwm->pin_index, new_level);
        }
        if (++pwm->count > pwm->range)/*update count if over-pass PWM range*/
        {
            pwm->count = 1;
        }
    }
}

/**
 * @name: FGpioPwmDeinit
 * @msg: 去初始化 GPIO 控制器
 * @return {*}
 * @param {u32} id GPIO 控制器 ID
 */
int FGpioPwmDeinit(u32 pin_index)
{
    u32 ctrl_id = FGPIO_OPS_PIN_CTRL_ID(pin_index);
    FGpio *instance = &gpio[ctrl_id].ctrl;
    if (ctrl_id >= FGPIO_NUM)
    {
        return FGPIO_SW_PWM_INVALID_INPUT;
    }

    FGpioDeInitialize(instance);
    gpio[ctrl_id].init_ok = FALSE;
    return FGPIO_SW_PWM_OK;
}

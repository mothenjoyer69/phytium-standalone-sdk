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
 * FilePath: fgpio.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 08:25:29
 * Description:  This files is for GPIO user API implmentation
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhugengyu  2022-3-1     init commit
 */


/***************************** Include Files *********************************/
#include "ft_debug.h"

#include "fgpio_hw.h"
#include "fgpio.h"

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/
#define FGPIO_DEBUG_TAG "FGPIO"
#define FGPIO_ERROR(format, ...) FT_DEBUG_PRINT_E(FGPIO_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGPIO_WARN(format, ...)  FT_DEBUG_PRINT_W(FGPIO_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGPIO_INFO(format, ...)  FT_DEBUG_PRINT_I(FGPIO_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGPIO_DEBUG(format, ...) FT_DEBUG_PRINT_D(FGPIO_DEBUG_TAG, format, ##__VA_ARGS__)

/************************** Function Prototypes ******************************/

/************************** Variable Definitions *****************************/

/*****************************************************************************/
/**
 * @name: FGpioCfgInitialize
 * @msg: 初始化GPIO控制器实例
 * @return {FError} FGPIO_SUCCESS 表示初始化成功
 * @param {FGpio} *instance, GPIO控制器实例
 * @param {FGpioConfig} *config, GPIO控制器配置
 */
FError FGpioCfgInitialize(FGpio *const instance, const FGpioConfig *const config)
{
    FASSERT(instance && config);

    if (0 == config->base_addr)
    {
        FGPIO_ERROR("invalid base address !!!");
        return FGPIO_ERR_INVALID_PARA;
    }

    if (config != &instance->config)
    {
        instance->config = *config;
    }

    instance->is_ready = FT_COMPONENT_IS_READY;
    return FGPIO_SUCCESS;
}

/**
 * @name: FGpioDeInitialize
 * @msg: 去初始化GPIO控制器实例
 * @return {*}
 * @param {FGpio} *instance, GPIO控制器实例
 */
void FGpioDeInitialize(FGpio *const instance)
{
    FASSERT(instance);
    instance->is_ready = 0;
    return;
}

/**
 * @name: FGpioReadRegDir
 * @msg: 从寄存器读取GPIO组的输入输出方向
 * @return {u32} GPIO组的输入输出方向, bit[8:0]有效
 * @param {FGpio} *instance, GPIO控制器实例
 * @param {FGpioPort} port, GPIO组, A/B
 */
static u32 FGpioReadRegDir(FGpio *const instance, const FGpioPort port)
{
    FASSERT(instance);
    u32 reg_val = 0;

    if (FGPIO_PORT_A == port)
    {
        reg_val = FGpioReadReg32(FGpioBase(instance), FGPIO_SWPORTA_DDR_OFFSET);
    }
    else if (FGPIO_PORT_B == port)
    {
        reg_val = FGpioReadReg32(FGpioBase(instance), FGPIO_SWPORTB_DDR_OFFSET);
    }
    else
    {
        FASSERT(0);
    }

    return reg_val;
}

/**
 * @name: FGpioWriteRegDir
 * @msg: 向寄存器写入GPIO组的输入输出方向
 * @return {*}
 * @param {FGpio} *instance, GPIO控制器实例
 * @param {FGpioPort} port, GPIO组, A/B
 * @param {u32} reg_val, GPIO组的输入输出方向, bit[8:0]有效
 */
static void FGpioWriteRegDir(FGpio *const instance, const FGpioPort port, const u32 reg_val)
{
    FASSERT(instance);

    if (FGPIO_PORT_A == port)
    {
        FGpioWriteReg32(FGpioBase(instance), FGPIO_SWPORTA_DDR_OFFSET, reg_val);
    }
    else if (FGPIO_PORT_B == port)
    {
        FGpioWriteReg32(FGpioBase(instance), FGPIO_SWPORTB_DDR_OFFSET, reg_val);
    }
    else
    {
        FASSERT(0);
    }

    return;
}

/**
 * @name: FGpioSetDirection
 * @msg: 设置GPIO引脚的输入输出方向
 * @return {*}
 * @param {FGpio} *instance, GPIO控制器实例
 * @param {FGpioPinIndex} index, GPIO引脚索引
 * @param {FGpioDirection} dir, 待设置的GPIO的方向
 * @note 初始化 GPIO 实例后使用此函数
 */
void FGpioSetDirection(FGpio *const instance, const FGpioPinIndex index, FGpioDirection dir)
{
    FASSERT(instance);
    FASSERT(instance->is_ready == FT_COMPONENT_IS_READY);
    u32 reg_val;

    reg_val = FGpioReadRegDir(instance, index.port);

    if (FGPIO_DIR_INPUT == dir)
    {
        reg_val &= ~BIT(index.pin); /* 0-Input */
    }
    else if (FGPIO_DIR_OUTPUT == dir)
    {
        reg_val |= BIT(index.pin); /* 1-Output */
    }
    else
    {
        FASSERT(0);
    }

    FGpioWriteRegDir(instance, index.port, reg_val);
    return;
}

/**
 * @name: FGpioGetDirection
 * @msg: 获取GPIO引脚的输入输出方向
 * @return {FGpioDirection} GPIO引脚方向
 * @param {FGpio} *instance, GPIO控制器实例
 * @param {FGpioPinIndex} index, GPIO引脚索引
 * @note 初始化 GPIO 实例后使用此函数
 */
FGpioDirection FGpioGetDirection(FGpio *const instance, const FGpioPinIndex index)
{
    FASSERT(instance);
    FASSERT(instance->is_ready == FT_COMPONENT_IS_READY);
    u32 reg_val = FGpioReadRegDir(instance, index.port);
    return (BIT(index.pin) & reg_val) ? FGPIO_DIR_OUTPUT : FGPIO_DIR_INPUT;
}

/**
 * @name: FGpioReadRegVal
 * @msg: 获取GPIO组的输出寄存器值
 * @return {u32} 输出寄存器值 bit[8:0]有效
 * @param {FGpio} *instance, GPIO控制器实例
 * @param {FGpioPort} port, GPIO组
 */
static u32 FGpioReadRegVal(FGpio *const instance, const FGpioPort port)
{
    FASSERT(instance);
    u32 reg_val = 0;

    if (FGPIO_PORT_A == port)
    {
        reg_val = FGpioReadReg32(FGpioBase(instance), FGPIO_SWPORTA_DR_OFFSET);
    }
    else if (FGPIO_PORT_B == port)
    {
        reg_val = FGpioReadReg32(FGpioBase(instance), FGPIO_SWPORTB_DR_OFFSET);
    }
    else
    {
        FASSERT(0);
    }

    return reg_val;
}

/**
 * @name: FGpioWriteRegVal
 * @msg: 设置GPIO组的输出寄存器值
 * @return {*}
 * @param {FGpio} *instance, GPIO控制器实例
 * @param {FGpioPort} port, GPIO组
 * @param {u32} reg_val, 输出寄存器值 bit[8:0]有效
 */
void FGpioWriteRegVal(FGpio *const instance, const FGpioPort port, const u32 reg_val)
{
    FASSERT(instance);

    if (FGPIO_PORT_A == port)
    {
        FGpioWriteReg32(FGpioBase(instance), FGPIO_SWPORTA_DR_OFFSET, reg_val);
    }
    else if (FGPIO_PORT_B == port)
    {
        FGpioWriteReg32(FGpioBase(instance), FGPIO_SWPORTB_DR_OFFSET, reg_val);
    }
    else
    {
        FASSERT(0);
    }

    return;
}

/**
 * @name: FGpioSetOutputValue
 * @msg: 设置GPIO引脚的输出值
 * @return {FError} FGPIO_SUCCESS 表示设置成功
 * @param {FGpio} *instance, GPIO控制器实例
 * @param {FGpioPinIndex} index, GPIO引脚索引
 * @param {FGpioPinVal} output, GPIO引脚的输出值
 * @note 初始化 GPIO 实例后使用此函数，先设置 GPIO 引脚为输出后调用此函数
 */
FError FGpioSetOutputValue(FGpio *const instance, const FGpioPinIndex index, const FGpioPinVal output)
{
    FASSERT(instance);
    FASSERT(instance->is_ready == FT_COMPONENT_IS_READY);
    u32 reg_val;
    if (FGPIO_DIR_OUTPUT != FGpioGetDirection(instance, index))
    {
        FGPIO_ERROR("need to set GPIO direction as OUTPUT first !!!");
        return FGPIO_ERR_INVALID_STATE;
    }

    reg_val = FGpioReadRegVal(instance, index.port);
    if (FGPIO_PIN_LOW == output)
    {
        reg_val &= ~BIT(index.pin);
    }
    else if (FGPIO_PIN_HIGH == output)
    {
        reg_val |= BIT(index.pin);
    }
    else
    {
        FASSERT(0);
    }

    FGpioWriteRegVal(instance, index.port, reg_val);
    return FGPIO_SUCCESS;
}

/**
 * @name: FGpioGetInputValue
 * @msg: 获取GPIO引脚的输入值
 * @return {FGpioPinVal} 获取的输入值，高电平/低电平
 * @param {FGpio} *instance, GPIO控制器实例
 * @param {FGpioPinIndex} index, GPIO引脚索引
 * @note 初始化 GPIO 实例后使用此函数，先设置 GPIO 引脚为输入后调用此函数
 */
FGpioPinVal FGpioGetInputValue(FGpio *const instance, const FGpioPinIndex index)
{
    FASSERT(instance);
    FASSERT(instance->is_ready == FT_COMPONENT_IS_READY);
    u32 reg_val;

    if (FGPIO_DIR_INPUT != FGpioGetDirection(instance, index))
    {
        FGPIO_ERROR("need to set GPIO direction as INPUT first !!!");
        return FGPIO_PIN_LOW;
    }

    if (FGPIO_PORT_A == index.port)
    {
        reg_val = FGpioReadReg32(FGpioBase(instance), FGPIO_EXT_PORTA_OFFSET);
    }
    else if (FGPIO_PORT_B == index.port)
    {
        reg_val = FGpioReadReg32(FGpioBase(instance), FGPIO_EXT_PORTB_OFFSET);
    }
    else
    {
        FASSERT(0);
    }

    FGPIO_INFO("input val: 0x%x", reg_val);
    return (BIT(index.pin) & reg_val) ? FGPIO_PIN_HIGH : FGPIO_PIN_LOW;
}
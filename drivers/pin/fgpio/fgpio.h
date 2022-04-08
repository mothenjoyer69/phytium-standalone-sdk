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
 * FilePath: fgpio.h
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 08:25:35
 * Description:  This files is for GPIO user API definition
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhugengyu  2022-3-1     init commit
 */


#ifndef  DRIVERS_FGPIO_H
#define  DRIVERS_FGPIO_H

#ifdef __cplusplus
extern "C"
{
#endif

/***************************** Include Files *********************************/
#include "ft_types.h"
#include "ft_assert.h"
#include "ft_error_code.h"

/************************** Constant Definitions *****************************/
#define FGPIO_SUCCESS            FT_SUCCESS  
#define FGPIO_ERR_INVALID_PARA   FT_MAKE_ERRCODE(ErrModBsp, ErrBspGpio, 0x0)
#define FGPIO_ERR_INVALID_STATE  FT_MAKE_ERRCODE(ErrModBsp, ErrBspGpio, 0x1)

typedef enum
{
    FGPIO_PORT_A = 0,
    FGPIO_PORT_B
} FGpioPort; /* GPIO引脚所在的组 */

typedef enum
{
    FGPIO_PIN_0 = 0,
    FGPIO_PIN_1,
    FGPIO_PIN_2,
    FGPIO_PIN_3,
    FGPIO_PIN_4,
    FGPIO_PIN_5,
    FGPIO_PIN_6,
    FGPIO_PIN_7,

    FGPIO_PIN_NUM
} FGpioPin; /* GPIO引脚号 */

typedef enum
{
    FGPIO_DIR_INPUT = 0, /* 输入 */
    FGPIO_DIR_OUTPUT /* 输出 */
} FGpioDirection; /* GPIO引脚的输入输出方向 */

typedef enum
{
    FGPIO_IRQ_TYPE_EDGE_FALLING = 0, /* 上升沿中断，引脚检测到电平从低变高时触发 */
    FGPIO_IRQ_TYPE_EDGE_RISING, /* 下降沿中断，引脚检测到电平从高变低时触发 */
    FGPIO_IRQ_TYPE_LEVEL_LOW, /* 低电平中断，引脚电平为低时触发 */
    FGPIO_IRQ_TYPE_LEVEL_HIGH /* 高电平中断，引脚电平为高时触发 */
} FGpioIrqType; /* GPIO引脚中断类型 */

typedef enum
{
    FGPIO_PIN_LOW = 0, /* 低电平 */
    FGPIO_PIN_HIGH /* 高电平 */
} FGpioPinVal; /* GPIO引脚电平类型 */

/**************************** Type Definitions *******************************/
typedef struct
{
    u32 instance_id; /* GPIO实例ID */
    uintptr base_addr; /* GPIO控制器基地址 */
    u32 irq_num; /* GPIO控制器中断号 */
} FGpioConfig; /* GPIO控制器配置 */

typedef struct
{
    FGpioPort port; /* GPIO引脚所在的组 */
    FGpioPin  pin; /* GPIO引脚号 */
} FGpioPinIndex; /* GPIO引脚索引 */

typedef void (*FGpioInterruptCallback)(void *param); /* GPIO引脚中断回调函数类型 */

typedef struct
{
    FGpioPin index; /* 索引 */
    FGpioInterruptCallback irq_cb; /* 中断回调函数 */
    void *irq_cb_params; /* 中断回调函数的入参 */
    boolean irq_one_time; /* TRUE: 进入中断后关闭该引脚的中断，用于电平敏感中断，防止一直进入中断 */
} FGpioIrqHandler; /* GPIO引脚中断 */

typedef struct
{
    FGpioConfig config;
    u32 is_ready;
    FGpioIrqHandler irq_handler[FGPIO_PIN_NUM]; /* port-A */
} FGpio; /* GPIO控制器实例 */

/************************** Variable Definitions *****************************/

/***************** Macros (Inline Functions) Definitions *********************/
static inline uintptr FGpioBase(const FGpio *const instance) /* 获取GPIO控制器基地址 */
{
    FASSERT(instance);
    return instance->config.base_addr;
}

/* 生成GPIO引脚索引 */
#define FGPIO_PIN(port, pin)   \
    (FGpioPinIndex) { \
        (port), (pin) \
    }

/************************** Function Prototypes ******************************/
/* 获取GPIO控制器的默认配置 */
const FGpioConfig *FGpioLookupConfig(u32 instance_id);

/* 初始化GPIO控制器实例 */
FError FGpioCfgInitialize(FGpio *const instance, const FGpioConfig *const config);

/* 去初始化GPIO控制器实例 */
void FGpioDeInitialize(FGpio *const instance);

/* 设置GPIO引脚的输入输出方向 */
void FGpioSetDirection(FGpio *const instance, const FGpioPinIndex index, FGpioDirection dir);

/* 获取GPIO引脚的输入输出方向 */
FGpioDirection FGpioGetDirection(FGpio *const instance, const FGpioPinIndex index);

/* 设置GPIO引脚的输出值 */
FError FGpioSetOutputValue(FGpio *const instance, const FGpioPinIndex index, const FGpioPinVal output);

/* 获取GPIO引脚的输入值 */
FGpioPinVal FGpioGetInputValue(FGpio *const instance, const FGpioPinIndex index);

/* 获取GPIO A组引脚的中断屏蔽位 */
void FGpioGetInterruptMask(FGpio *const instance, u32 *mask, u32 *enabled);

/* 设置GPIO A组引脚的中断屏蔽位 */
void FGpioSetInterruptMask(FGpio *const instance, const FGpioPinIndex index, boolean enable);

/* 获取GPIO A组引脚的中断类型和中断极性 */
void FGpioGetInterruptType(FGpio *const instance, u32 *levels, u32 *polarity);

/* 设置GPIO引脚的中断类型 */
void FGpioSetInterruptType(FGpio *const instance, const FGpioPinIndex index, const FGpioIrqType type);

/* GPIO中断处理函数 */
void FGpioInterruptHandler(s32 vector, void *param);

/* 注册GPIO引脚中断回调函数 */
void FGpioRegisterInterruptCB(FGpio *const instance, const FGpioPin index, FGpioInterruptCallback cb, 
                              void *cb_param, boolean irq_one_time);

#ifdef __cplusplus
}
#endif

#endif

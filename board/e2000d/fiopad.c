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
 * FilePath: fiopad.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 08:25:29
 * Description:  This files is for io-pad function definition
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   huanghe    2021/11/5    init commit
 * 1.1   zhugengyu  2022/3/21    adopt to lastest tech spec.
 */


/***************************** Include Files *********************************/
#include "parameters.h"
#include "ft_io.h"
#include "kernel.h"
#include "ft_assert.h"
#include "ft_debug.h"

#include "fpinctrl.h"

/************************** Constant Definitions *****************************/
/** @name IO PAD Control Register
 */
#define FIOPAD_X_REG0_BEG_OFFSET            0x0    /* 上下拉/驱动能力/复用功能配置 */
#define FIOPAD_X_REG0_END_OFFSET            0x24c

#define FIOPAD_X_REG1_BEG_OFFSET            0x1024 /* 输入/输出延时配置 */
#define FIOPAD_X_REG1_END_OFFSET            0x124c

/** @name X_reg0 Register
 */
#define FIOPAD_X_REG0_PULL_MASK        GENMASK(9, 8)    /* 上下拉配置 */
#define FIOPAD_X_REG0_PULL_GET(x)      GET_REG32_BITS((x), 9, 8)
#define FIOPAD_X_REG0_PULL_SET(x)      SET_REG32_BITS((x), 9, 8)

#define FIOPAD_X_REG0_DRIVE_MASK       GENMASK(7, 4)    /* 驱动能力配置 */
#define FIOPAD_X_REG0_DRIVE_GET(x)     GET_REG32_BITS((x), 7, 4)  
#define FIOPAD_X_REG0_DRIVE_SET(x)     SET_REG32_BITS((x), 7, 4)  

#define FIOPAD_X_REG0_FUNC_MASK        GENMASK(2, 0)   /* 引脚复用配置 */
#define FIOPAD_X_REG0_FUNC_GET(x)      GET_REG32_BITS((x), 2, 0)  
#define FIOPAD_X_REG0_FUNC_SET(x)      SET_REG32_BITS((x), 2, 0)  

/** @name X_reg1 Register
 */
#define FIOPAD_X_REG1_OUT_DELAY_EN              BIT(8)
#define FIOPAD_X_REG1_OUT_DELAY_ROARSE_MASK     GENMASK(11, 9)
#define FIOPAD_X_REG1_OUT_DELAY_ROARSE_GET(x)   GET_REG32_BITS((x), 11, 9) /* 延时精调 */
#define FIOPAD_X_REG1_OUT_DELAY_ROARSE_SET(x)   SET_REG32_BITS((x), 11, 9)
#define FIOPAD_X_REG1_OUT_DELAY_FRAC_MASK       GENMASK(14, 12)
#define FIOPAD_X_REG1_OUT_DELAY_FRAC_GET(x)     GET_REG32_BITS((x), 14, 12) /* 延时粗调 */
#define FIOPAD_X_REG1_OUT_DELAY_FRAC_SET(x)     SET_REG32_BITS((x), 14, 12)

#define FIOPAD_X_REG1_IN_DELAY_EN              BIT(0)
#define FIOPAD_X_REG1_IN_DELAY_ROARSE_MASK     GENMASK(3, 1)
#define FIOPAD_X_REG1_IN_DELAY_ROARSE_GET(x)   GET_REG32_BITS((x), 3, 1) /* 延时精调 */
#define FIOPAD_X_REG1_IN_DELAY_ROARSE_SET(x)   SET_REG32_BITS((x), 3, 1)
#define FIOPAD_X_REG1_IN_DELAY_FRAC_MASK       GENMASK(6, 4)
#define FIOPAD_X_REG1_IN_DELAY_FRAC_GET(x)     GET_REG32_BITS((x), 6, 4) /* 延时粗调 */
#define FIOPAD_X_REG1_IN_DELAY_FRAC_SET(x)     SET_REG32_BITS((x), 6, 4)

#define FIOPAD_DELAY_MAX                       15

/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/
static inline u32 FIOPadRead(FPinIndex pin)
{
    return FtIn32(FIOPAD_BASE_ADDR + pin.reg_off);
}

static inline void FIOPadWrite(FPinIndex pin, u32 reg_val)
{
    FtOut32(FIOPAD_BASE_ADDR + pin.reg_off, reg_val);
    return;
}

#define FIOPAD_ASSERT_REG0_OFF(pin)      FASSERT_MSG((FIOPAD_X_REG0_END_OFFSET >= pin.reg_off), "invalid reg0 offset @0x%x\r\n", (pin.reg_off))
#define FIOPAD_ASSERT_FUNC(func)         FASSERT_MSG((func < FPIN_NUM_OF_FUNC), "invalid func as %d\r\n", (func))
#define FIOPAD_ASSERT_PULL(pull)         FASSERT_MSG((pull < FPIN_NUM_OF_PULL), "invalid pull as %d\r\n", (pull))
#define FIOPAD_ASSERT_DRIVE(drive)       FASSERT_MSG((drive < FPIN_NUM_OF_DRIVE), "invalid pull as %d\r\n", (drive))

#define FIOPAD_ASSERT_REG1_OFF(pin)      FASSERT_MSG(((FIOPAD_X_REG1_BEG_OFFSET <= pin.reg_off) && (FIOPAD_X_REG1_END_OFFSET >= pin.reg_off)), "invalid reg1 offset @0x%x\r\n", (pin.reg_off))
#define FIOPAD_ASSERT_DELAY(delay)       FASSERT_MSG((delay < FPIN_NUM_OF_DELAY), "invalid delay as %d\r\n", (delay))
/************************** Function Prototypes ******************************/
/**
 * @name: FPinGetFunc
 * @msg: 获取IO引脚当前的复用功能
 * @return {FPinFunc} 当前的复用功能
 * @param {FPinIndex} pin IO引脚索引
 * @note 参考编程手册，使用 FIOPAD_INDEX 宏定义index的值
 */
FPinFunc FPinGetFunc(const FPinIndex pin)
{
    FIOPAD_ASSERT_REG0_OFF(pin);
    u32 func = FIOPAD_X_REG0_FUNC_GET(FIOPadRead(pin));
    FIOPAD_ASSERT_FUNC(func);
    return (FPinFunc)func;
}

/**
 * @name: FPinSetFunc
 * @msg: 设置IO引脚复用功能
 * @return {*}
 * @param {FPinIndex} pin IO引脚索引
 * @param {FPinFunc} func IO复用功能
 * @note 参考编程手册，使用 FIOPAD_INDEX 宏定义index的值
 */
void FPinSetFunc(const FPinIndex pin, FPinFunc func)
{
    FIOPAD_ASSERT_REG0_OFF(pin);
    FIOPAD_ASSERT_FUNC(func);
    u32 reg_val = FIOPadRead(pin);

    reg_val &= ~FIOPAD_X_REG0_FUNC_MASK;
    reg_val |= FIOPAD_X_REG0_FUNC_SET(func);

    FIOPadWrite(pin, reg_val);
    return;
}

/**
 * @name: FPinGetDrive
 * @msg: 获取IO引脚的驱动能力
 * @return {FPinDrive} 引脚的当前的驱动能力
 * @param {FPinIndex} pin IO引脚索引
 */
FPinDrive FPinGetDrive(const FPinIndex pin)
{
    FIOPAD_ASSERT_REG0_OFF(pin);
    u32 drive = FIOPAD_X_REG0_DRIVE_GET(FIOPadRead(pin));
    FIOPAD_ASSERT_DRIVE(drive);
    return (FPinDrive)drive;
}

/**
 * @name: FPinSetDrive
 * @msg: 设置IO引脚的驱动能力
 * @return {*}
 * @param {FPinIndex} pin, IO引脚索引
 * @param {FPinDrive} drive, 引脚驱动能力设置
 */
void FPinSetDrive(const FPinIndex pin, FPinDrive drive)
{
    FIOPAD_ASSERT_REG0_OFF(pin);
    FIOPAD_ASSERT_DRIVE(drive);

    u32 reg_val = FIOPadRead(pin);

    reg_val &= ~FIOPAD_X_REG0_DRIVE_MASK;
    reg_val |= FIOPAD_X_REG0_DRIVE_SET(drive);

    FIOPadWrite(pin, reg_val);
    return;
}

/**
 * @name: FPinGetPull
 * @msg: 获取IO引脚当前的上下拉设置
 * @return {*}
 * @param {FPinIndex} pin IO引脚索引
 * @note 参考编程手册，使用 FIOPAD_INDEX 宏定义index的值
 */
FPinPull FPinGetPull(const FPinIndex pin)
{
    FIOPAD_ASSERT_REG0_OFF(pin);
    u32 pull = FIOPAD_X_REG0_PULL_GET(FIOPadRead(pin));
    FIOPAD_ASSERT_PULL(pull);
    return (FPinPull)pull;
}

/**
 * @name: FPinSetPull
 * @msg: 设置IO引脚当前的上下拉
 * @return {*}
 * @param {FPinIndex} pin IO引脚索引
 * @param {FPinPull} pull 上下拉设置
 */
void FPinSetPull(const FPinIndex pin, FPinPull pull)
{
    FIOPAD_ASSERT_REG0_OFF(pin);
    FIOPAD_ASSERT_PULL(pull);

    u32 reg_val = FIOPadRead(pin);   

    reg_val &= ~FIOPAD_X_REG0_PULL_MASK;
    reg_val |= FIOPAD_X_REG0_PULL_SET(pull); 

    FIOPadWrite(pin, reg_val);
    return;
}

/**
 * @name: FPinGetDelay
 * @msg: 获取IO引脚当前的延时设置
 * @return {FPinDelay} 当前的延时设置
 * @param {FPinIndex} pin IO引脚延时设置索引
 * @param {FPinDelayDir} dir 输入/输出延时
 * @param {FPinDelayType} type 精调/粗调延时
 */
FPinDelay FPinGetDelay(const FPinIndex pin, FPinDelayDir dir, FPinDelayType type)
{
    FIOPAD_ASSERT_REG1_OFF(pin);
    const u32 reg_val = FIOPadRead(pin);
    u8 delay = 0;

    if (FPIN_OUTPUT_DELAY == dir)
    {
        if (FPIN_ROARSE_DELAY == type)
        {
            delay = FIOPAD_X_REG1_OUT_DELAY_ROARSE_GET(reg_val);
        }
        else if (FPIN_FRAC_DELAY == type)
        {
            delay = FIOPAD_X_REG1_OUT_DELAY_FRAC_GET(reg_val);
        }
        else
        {
            FASSERT(0);            
        }
    }
    else if (FPIN_INPUT_DELAY == dir)
    {
        if (FPIN_ROARSE_DELAY == type)
        {
            delay = FIOPAD_X_REG1_IN_DELAY_ROARSE_GET(reg_val);
        }
        else if (FPIN_FRAC_DELAY == type)
        {
            delay = FIOPAD_X_REG1_IN_DELAY_FRAC_GET(reg_val);
        }
        else
        {
            FASSERT(0);            
        }
    }
    else
    {
        FASSERT(0);
    }

    FIOPAD_ASSERT_DELAY(delay);
    return (FPinDelay)delay;
}

/**
 * @name: FPinGetDelayEn
 * @msg: 获取IO引脚当前的延时使能标志位
 * @return {*}
 * @param {FPinIndex} pin IO引脚延时设置索引
 * @param {FPinDelayDir} dir 输入/输出延时
 */
boolean FPinGetDelayEn(const FPinIndex pin, FPinDelayDir dir)
{
    FIOPAD_ASSERT_REG1_OFF(pin);
    const u32 reg_val = FIOPadRead(pin);
    boolean enabled = FALSE;

    if (FPIN_OUTPUT_DELAY == dir)
    {
        if (FIOPAD_X_REG1_OUT_DELAY_EN & reg_val)
            enabled = TRUE;
        else
            enabled = FALSE;
    }
    else if (FPIN_INPUT_DELAY == dir)
    {
        if (FIOPAD_X_REG1_IN_DELAY_EN & reg_val)
            enabled = TRUE;
        else
            enabled = FALSE;
    }
    else
    {
        FASSERT(0);
    }

    return enabled;
}

/**
 * @name: FPinSetDelay
 * @msg: 设置IO引脚延时
 * @return {*}
 * @param {FPinIndex} pin IO引脚延时设置索引
 * @param {FPinDelayDir} dir 输入/输出延时
 * @param {FPinDelayType} type 精调/粗调延时
 * @param {FPinDelay} delay 延时设置
 */
void FPinSetDelay(const FPinIndex pin, FPinDelayDir dir, FPinDelayType type, FPinDelay delay)
{
    FIOPAD_ASSERT_REG1_OFF(pin);
    FIOPAD_ASSERT_DELAY(delay);
    u32 reg_val = FIOPadRead(pin);

    if (FPIN_OUTPUT_DELAY == dir)
    {
        if (FPIN_ROARSE_DELAY == type)
        {
            reg_val &= ~FIOPAD_X_REG1_OUT_DELAY_ROARSE_MASK;
            reg_val |= FIOPAD_X_REG1_OUT_DELAY_ROARSE_SET(delay);
        }
        else if (FPIN_FRAC_DELAY == type)
        {
            reg_val &= ~FIOPAD_X_REG1_OUT_DELAY_FRAC_MASK;
            reg_val |= FIOPAD_X_REG1_OUT_DELAY_FRAC_SET(delay);
        }
        else
        {
            FASSERT(0);            
        }
    }
    else if (FPIN_INPUT_DELAY == dir)
    {
        if (FPIN_ROARSE_DELAY == type)
        {
            reg_val &= ~FIOPAD_X_REG1_IN_DELAY_ROARSE_MASK;
            reg_val |= FIOPAD_X_REG1_IN_DELAY_ROARSE_SET(delay);
        }
        else if (FPIN_FRAC_DELAY == type)
        {
            reg_val &= ~FIOPAD_X_REG1_IN_DELAY_FRAC_MASK;
            reg_val |= FIOPAD_X_REG1_IN_DELAY_FRAC_SET(delay);
        }
        else
        {
            FASSERT(0);            
        }
    }
    else
    {
        FASSERT(0);
    }

    return;
}

/**
 * @name: FPinSetDelayEn
 * @msg: 使能/去使能IO引脚延时
 * @return {*}
 * @param {FPinIndex} pin IO引脚延时设置索引
 * @param {FPinDelayDir} dir 输入/输出延时
 * @param {boolean} enable TRUE: 使能, FALSE: 去使能
 */
void FPinSetDelayEn(const FPinIndex pin, FPinDelayDir dir, boolean enable)
{
    FIOPAD_ASSERT_REG1_OFF(pin);
    u32 reg_val = FIOPadRead(pin);

    if (FPIN_OUTPUT_DELAY == dir)
    {
        if (enable)
            reg_val |= FIOPAD_X_REG1_OUT_DELAY_EN;
        else
            reg_val &= ~FIOPAD_X_REG1_OUT_DELAY_EN;
    }
    else if (FPIN_INPUT_DELAY == dir)
    {
        if (enable)
            reg_val |= FIOPAD_X_REG1_IN_DELAY_EN;
        else
            reg_val &= ~FIOPAD_X_REG1_IN_DELAY_EN;
    }
    else
    {
        FASSERT(0);
    }

    FIOPadWrite(pin, reg_val);
    return;    
}
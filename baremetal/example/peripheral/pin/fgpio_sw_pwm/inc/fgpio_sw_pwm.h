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
 * FilePath: fgpio_ops.h
 * Date: 2022-08-17 15:18:21
 * LastEditTime: 2022-08-17 15:18:21
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#ifndef  EXAMPLE_FGPIO_SW_PWM_H
#define  EXAMPLE_FGPIO_SW_PWM_H

#ifdef __cplusplus
extern "C"
{
#endif

/***************************** Include Files *********************************/

#include "ft_types.h"
#include "fgpio.h"
#include "kernel.h"

/************************** Constant Definitions *****************************/
#define FGPIO_OPS_LEVEL_LOW            0U
#define FGPIO_OPS_LEVEL_HIGH           1U

#define FGPIO_OPS_INPUT                0U
#define FGPIO_OPS_OUTPUT               1U
/**************************** Type Definitions *******************************/
typedef void (*FGpioOpsIrqHandler)(s32 vector, void *param);

typedef struct
{
    FGpioDirection direction;
    boolean en_irq;
    FGpioIrqType irq_type;
    FGpioOpsIrqHandler irq_handler;
    void *irq_args;
} FGpioOpsPinConfig;

typedef struct
{
    u32 pin_index;
    u32 range;
    volatile boolean is_running;
    u32 duty;
    FGpioPinVal level;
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


/************************** Variable Definitions *****************************/

/***************** Macros (Inline Functions) Definitions *********************/
/* format gpio pin index */
#define FGPIO_OPS_PIN_INDEX(ctrl, port, pin)      SET_REG32_BITS(ctrl, 31, 16) | \
                                                  SET_REG32_BITS(port, 15, 12) | \
                                                  SET_REG32_BITS(pin, 11, 0)
#define FGPIO_OPS_PIN_CTRL_ID(pin_idx)            GET_REG32_BITS(pin_idx, 31, 16)
#define FGPIO_OPS_PIN_PORT_ID(pin_idx)            GET_REG32_BITS(pin_idx, 15, 12)
#define FGPIO_OPS_PIN_ID(pin_idx)                 GET_REG32_BITS(pin_idx, 11, 0)

/************************** Function Prototypes ******************************/
int FSoftPwmSetup(FSoftPwm *const pwm, u32 pin_index, u32 range);
void FPwmStart(FSoftPwm *const pwm);
void FPwmStop(FSoftPwm *const pwm);
void FPwmSetDuty(FSoftPwm *const pwm, u32 duty);
void FPwmTickInterruptHandler(FSoftPwm *const pwm);
int FGpioOpsSetupPin(u32 pin_index, FGpioOpsPinConfig *config);
int FGpioPwmDeinit(u32 pin_index);

#ifdef __cplusplus
}
#endif


#endif
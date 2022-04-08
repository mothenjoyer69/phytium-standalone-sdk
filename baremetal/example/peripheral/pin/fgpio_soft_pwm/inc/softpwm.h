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
 * FilePath: softpwm.h
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 08:25:35
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */


#ifndef  EXAMPLE_SOFTWARE_PWM_H
#define  EXAMPLE_SOFTWARE_PWM_H

#ifdef __cplusplus
extern "C"
{
#endif

/***************************** Include Files *********************************/

#include "ft_types.h"
#include "fgpio_ops.h"

/************************** Constant Definitions *****************************/
#define FSOFTPWM_OK                 0
#define FSOFTPWM_INVLIAD_INPUT      -1

enum
{
    FSOFT_PWM_SUCCESS = 0,
    FSOFT_PWM_INVALID_STATE = 102,
    FSOFT_PWM_INPUT_ARG_NO_ENOUGH = 103,
    FSOFT_PWM_INVAILD_INPUTS = 104
};

/**************************** Type Definitions *******************************/
typedef struct _FSoftPwm FSoftPwm;

typedef struct _FSoftPwm
{
    /* method */
    void (*start)(FSoftPwm *const pwm);
    void (*stop)(FSoftPwm *const pwm);
    void (*write)(FSoftPwm *const pwm, u32 value);
    void (*clock_tick)(FSoftPwm *const pwm);

    /* variables */
    FGpioOpsPin gpio_pin;
    u32 range;
    volatile boolean is_running;
    u32 value;

    u32 cur_value;
    FGpioPinVal level;
    u32 count;
}
FSoftPwm;

/************************** Variable Definitions *****************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/
int FSoftPwmSetup(FSoftPwm *const pwm, const FGpioOpsPin pin, u32 range);
void FSoftPwmRevoke(FSoftPwm *const pwm);
void FSoftPwmTestDelay(FSoftPwm *const pwm, u32 us);

#ifdef __cplusplus
}
#endif


#endif

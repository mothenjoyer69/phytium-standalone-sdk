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
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 08:25:35
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */


#ifndef  EXAMPLE_GPIO_OPS_H
#define  EXAMPLE_GPIO_OPS_H

#ifdef __cplusplus
extern "C"
{
#endif

/***************************** Include Files *********************************/

#include "ft_types.h"
#include "fgpio.h"
#include "interrupt.h"

/************************** Constant Definitions *****************************/
enum
{
    FGPIO_OPS_OK = 0,
    FGPIO_OPS_INVALID_INPUT = 1,
    FGPIO_OPS_INIT_FAILED = 2,
    FGPIO_OPS_PIN_NOT_SUPPORT = 3,
    FGPIO_OPS_NOT_INITED = 4,
    FGPIO_OPS_IRQ_NOT_SETUP = 5,
    FGPIO_OPS_TIMEOUT = 6
};

/**************************** Type Definitions *******************************/
typedef struct
{
    u32 id;
    FGpioPinIndex index;
} FGpioOpsPin;

/************************** Variable Definitions *****************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/
int FGpioOpsInit(const u32 id);
int FGpioOpsDeinit(const u32 id);
int FGpioOpsGetPinIndex(const char *str, FGpioOpsPin *const pin);
int FGpioOpsSetupPin(const FGpioOpsPin pin, boolean is_input);
int FGpioOpsSetPinVal(const FGpioOpsPin pin, u8 level);
int FGpioOpsGetPinVal(const FGpioOpsPin pin, u8 *level);
int FGpioOpsConnectIrq(const FGpioOpsPin pin, IrqHandler handler, void *handler_param);
int FGpioOpsSetupIrq(const FGpioOpsPin out_pin, const FGpioOpsPin in_pin);
int FGpioOpsEnableIrq(const FGpioOpsPin pin, boolean enable);
int FGpioOpsSetIrqType(const FGpioOpsPin pin, FGpioIrqType type);
int FGpioOpsTriggerIrq(const FGpioOpsPin out_pin, const FGpioOpsPin in_pin, FGpioIrqType type);
int FGpioOpsErrorCode(void);

#ifdef __cplusplus
}
#endif


#endif

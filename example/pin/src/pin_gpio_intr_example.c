/*
 * Copyright : (C) 2023 Phytium Information Technology, Inc.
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
 * FilePath: pin_gpio_intr_example.c
 * Date: 2022-03-01 12:54:42
 * LastEditTime: 2022-03-05 17:28:07
 * Description:  This file is for pin gpio interrupt tigger example function implmentation.
 *
 * Modify History:
 *  Ver      Who        Date         Changes
 * -----   -------    --------     --------------------------------------
 *  1.0  liqiaozhong  2023/03/05   first commit
 */


/***************************** Include Files *********************************/
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#ifndef CONFIG_TARGET_E2000
    #error "This example support only E2000 D/Q/S !!!"
#endif

#include <string.h>
#include <stdio.h>
#include "strto.h"

#include "ftypes.h"
#include "fdebug.h"
#include "fassert.h"
#include "fsleep.h"
#include "finterrupt.h"
#include "fcpu_info.h"
#include "fpinctrl.h"

#include "fgpio.h"

#include "pin_common.h"
#include "pin_gpio_intr_example.h"
/************************** Constant Definitions *****************************/
static const u32 ctrl_id = 4;
static const FGpioPinId input_pin_index = {4, 0, 11};
static const FGpioPinId output_pin_index = {4, 0, 12};
static const FGpioIrqType irq_type = FGPIO_IRQ_TYPE_EDGE_RISING;
/**************************** Type Definitions *******************************/
static int intr_flag = 0;
/************************** Variable Definitions *****************************/
static FGpio ctrl_instance; 
static FGpioPin input_pin_instance;
static FGpioPin output_pin_instance;
/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/************************** Function *****************************************/
static void GpioAckPinIrq(s32 vector, void *param)
{
    printf("Intr response sccuess!\n");
    intr_flag = 1;
}

/* function of gpio interrupt trigger example */
int FPinGpioIntrExample(void)
{
    int ret = 0;
    input_pin_instance.index = input_pin_index;
    output_pin_instance.index = output_pin_index;

    /* init ctrl */
    FGpioConfig input_cfg = *FGpioLookupConfig(ctrl_id);
    ret = FGpioCfgInitialize(&ctrl_instance, &input_cfg);

    /* init pins */
    FIOPadSetGpioMux(ctrl_id, input_pin_index.pin);
    FIOPadSetGpioMux(ctrl_id, output_pin_index.pin);
    ret = FGpioPinInitialize(&ctrl_instance, &input_pin_instance, input_pin_index);
    ret = FGpioPinInitialize(&ctrl_instance, &output_pin_instance, output_pin_index);

    if (ret != 0)
    {
        printf("Fail to init ctrl or pins.");
        return FGPIO_ERR_NOT_INIT;
    }

    FGpioSetDirection(&input_pin_instance, FGPIO_DIR_INPUT);
    FGpioSetDirection(&output_pin_instance, FGPIO_DIR_OUTPUT);

    /* input pin irq set */
    FGpioSetInterruptMask(&input_pin_instance, FALSE); /* disable pin irq */
    FASSERT_MSG((FGPIO_IRQ_BY_CONTROLLER == FGpioGetPinIrqSourceType(input_pin_instance.index)), 
                 "Irq is not reported by controller.");
    u32 cpu_id;
    u32 irq_num = ctrl_instance.config.irq_num[0];
    GetCpuId(&cpu_id);
    FPIN_TEST_INFO("cpu_id is cpu_id %d, irq_num %d", cpu_id, irq_num);
    InterruptSetTargetCpus(irq_num, cpu_id);
    InterruptSetPriority(irq_num, ctrl_instance.config.irq_priority); /* setup interrupt */
    InterruptInstall(irq_num,
                     FGpioInterruptHandler,
                     &ctrl_instance,
                     NULL); /* register intr handler */
    InterruptUmask(irq_num);

    FGpioSetInterruptType(&input_pin_instance, irq_type);
    FGpioRegisterInterruptCB(&input_pin_instance, 
                             GpioAckPinIrq, 
                             NULL, 
                             TRUE); /* register intr callback */
 
    FGpioSetOutputValue(&output_pin_instance, FGPIO_PIN_LOW); /* init output pin with low level*/

    /* operations to trigger intr */
    FGpioSetInterruptMask(&input_pin_instance, TRUE);
    FGpioSetOutputValue(&output_pin_instance, FGPIO_PIN_HIGH);
    fsleep_millisec(100);
    FGpioSetOutputValue(&output_pin_instance, FGPIO_PIN_LOW);

    fsleep_millisec(1000);

    FGpioSetInterruptMask(&input_pin_instance, TRUE);
    FGpioSetOutputValue(&output_pin_instance, FGPIO_PIN_HIGH);
    fsleep_millisec(100);
    FGpioSetOutputValue(&output_pin_instance, FGPIO_PIN_LOW);

    /* deinit ctrl and pin instance */  
    FGpioDeInitialize(&ctrl_instance);

    /* print message on example run result */
    if (1 == intr_flag)
    {
        printf("%s@%d: example success !!! \r\n", __func__, __LINE__);
    }
    else
    {
        printf("%s@%d: example failed !!!, ret = %d \r\n", __func__, __LINE__, ret);
    }

    return 0;
}

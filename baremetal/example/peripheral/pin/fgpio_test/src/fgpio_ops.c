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
 * FilePath: fgpio_ops.c
 * Date: 2022-08-17 15:18:27
 * LastEditTime: 2022-08-17 15:18:27
 * Description:  This files is for gpio operations implmentation
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhugengyu  2022/6/10   init commit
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
#include "fgpio_ops.h"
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
#define FGPIO_DEBUG_TAG "FGPIO-OPS"
#define FGPIO_ERROR(format, ...) FT_DEBUG_PRINT_E(FGPIO_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGPIO_WARN(format, ...)  FT_DEBUG_PRINT_W(FGPIO_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGPIO_INFO(format, ...)  FT_DEBUG_PRINT_I(FGPIO_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGPIO_DEBUG(format, ...) FT_DEBUG_PRINT_D(FGPIO_DEBUG_TAG, format, ##__VA_ARGS__)

/************************** Function Prototypes ******************************/

static void FGpioOpsSetupCtrlIRQ(FGpio *ctrl)
{
    u32 cpu_id;
#if defined(FGPIO_VERSION_2) /* E2000 GPIO 0 ~ 5 */
    u32 irq_num = ctrl->config.irq_num[0];
#elif defined(FT_TR21) /*  */
    u32 irq_num = ctrl->config.irq_num;
#endif

    GetCpuId(&cpu_id);
    FGPIO_INFO("cpu_id is cpu_id %d, irq_num %d", cpu_id, irq_num);
    InterruptSetTargetCpus(irq_num, cpu_id);

    /* setup interrupt */
    InterruptSetPriority(irq_num, ctrl->config.irq_priority);

    /* register intr handler */
    InterruptInstall(irq_num,
                     FGpioInterruptHandler,
                     ctrl,
                     NULL);

    InterruptUmask(irq_num);

    return;
}

#if defined(FGPIO_VERSION_2) /* E2000 GPIO 0 ~ 5 */
/* setup gpio pin interrupt */
static void FGpioOpsSetupPinIRQ(FGpio *ctrl, FGpioPin *const pin, FGpioOpsPinConfig *config)
{
    u32 cpu_id;
    u32 irq_num = ctrl->config.irq_num[pin->index.pin];

    GetCpuId(&cpu_id);
    FGPIO_INFO("cpu_id is cpu_id %d, irq_num %d", cpu_id, irq_num);
    InterruptSetTargetCpus(irq_num, cpu_id);

    /* setup interrupt */
    InterruptSetPriority(irq_num, ctrl->config.irq_priority);

    /* register intr handler */
    InterruptInstall(irq_num, config->irq_handler, config->irq_args, NULL);

    InterruptUmask(irq_num);

    return;
}
#endif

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
        return FGPIO_OPS_INVALID_INPUT;
    }

    if (FALSE == gpio[ctrl_id].init_ok) /* init ctrl if needed */
    {
        FGpioConfig input_cfg = *FGpioLookupConfig(ctrl_id);
        memset(instance, 0, sizeof(*instance));

        err = FGpioCfgInitialize(instance, &input_cfg);
        if (FGPIO_SUCCESS != err)
        {
            return FGPIO_OPS_INIT_FAILED;
        }

        gpio[ctrl_id].init_ok = TRUE;
    }

    FIOPadSetGpioMux(ctrl_id, pin_id); /* Demo board have not set mux for GPIO */

    /* setup pin */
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
        FGPIO_ERROR("init pin %d-%d failed, err: 0x%x",
                    port_id, pin_id,
                    err);
        return FGPIO_OPS_INIT_FAILED;
    }

    FGpioSetDirection(pin_instance, config->direction);

    if (config->en_irq) /* setup interrupt if nedded */
    {
        FGpioPinId pin_of_ctrl =
        {
            .ctrl = ctrl_id,
            .port = FGPIO_PORT_A,
            .pin = FGPIO_PIN_0
        };

        FGpioSetInterruptMask(pin_instance, FALSE); /* disable pin irq */

        if (FGPIO_IRQ_BY_CONTROLLER == FGpioGetPinIrqSourceType(pin_of_ctrl)) /* setup for ctrl report interrupt */
        {
            FGpioOpsSetupCtrlIRQ(instance);
            FGPIO_DEBUG("GPIO-%d report irq by controller", ctrl_id);
        }
#if defined(FGPIO_VERSION_2)
        else if (FGPIO_IRQ_BY_PIN == FGpioGetPinIrqSourceType(pin_of_ctrl))
        {
            FGpioOpsSetupPinIRQ(instance, pin_instance, config);
            FGPIO_DEBUG("GPIO-%d report irq by pin", ctrl_id);
        }
#endif
        FGpioSetInterruptType(pin_instance, config->irq_type);

        FGpioRegisterInterruptCB(pin_instance, config->irq_handler,
                                 config->irq_args, TRUE); /* register intr callback */
    }

    return FGPIO_OPS_OK;
}

int FGpioOpsSetPinVal(u32 pin_index, u32 level)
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

    return FGPIO_OPS_OK;
}

u32 FGpioOpsGetPinVal(u32 pin_index)
{
    u32 ctrl_id = FGPIO_OPS_PIN_CTRL_ID(pin_index);
    u32 port_id = FGPIO_OPS_PIN_PORT_ID(pin_index);
    u32 pin_id = FGPIO_OPS_PIN_ID(pin_index);
    FGpio *instance = &gpio[ctrl_id].ctrl;
    FGpioPin *pin_instance = &gpio[ctrl_id].pins[port_id][pin_id];

    return FGpioGetInputValue(pin_instance);
}

void FGpioOpsSetIRQ(u32 pin_index, boolean enable)
{
    u32 ctrl_id = FGPIO_OPS_PIN_CTRL_ID(pin_index);
    u32 port_id = FGPIO_OPS_PIN_PORT_ID(pin_index);
    u32 pin_id = FGPIO_OPS_PIN_ID(pin_index);
    FGpio *instance = &gpio[ctrl_id].ctrl;
    FGpioPin *pin_instance = &gpio[ctrl_id].pins[port_id][pin_id];

    FGpioSetInterruptMask(pin_instance, enable);
}

void FGpioOpsDump(u32 pin_index)
{
    u32 ctrl_id = FGPIO_OPS_PIN_CTRL_ID(pin_index);
    u32 port_id = FGPIO_OPS_PIN_PORT_ID(pin_index);
    u32 pin_id = FGPIO_OPS_PIN_ID(pin_index);
    FGpio *instance = &gpio[ctrl_id].ctrl;
    FGpioPin *pin_instance = &gpio[ctrl_id].pins[port_id][pin_id];

    FGpioDumpRegisters(instance->config.base_addr);
    FGPIO_DEBUG(" irq handler = %p", pin_instance->irq_cb);
}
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
 * FilePath: cmd_gpio.c
 * Date: 2022-08-17 15:15:33
 * LastEditTime: 2022-08-17 15:15:34
 * Description:  This files is for gpio command implmentation
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhugengyu  2022/6/10   init commit
 */
/***************************** Include Files *********************************/
#include <string.h>
#include <stdio.h>
#include "strto.h"
#include "ftypes.h"
#include "fdebug.h"
#include "fassert.h"
#include "fsleep.h"
#include "finterrupt.h"
#include "fgeneric_timer.h"

#include "../src/shell.h"
#include "fgpio_ops.h"
/************************** Constant Definitions *****************************/
#define SYS_TICKINTR_PRIORITY  IRQ_PRIORITY_VALUE_11
#define SYS_TICK_DELAY   10000U
/**************************** Type Definitions *******************************/

static void GpioAckPinIrq(s32 vector, void *param);
/************************** Variable Definitions *****************************/
static FGpioOpsPinConfig input_pin =
{
    .direction = FGPIO_DIR_INPUT,
    .en_irq = TRUE,
    .irq_type = FGPIO_IRQ_TYPE_EDGE_RISING,
    .irq_handler = GpioAckPinIrq,
    .irq_args = NULL
};
static u32 input_pin_index = 0U;
static FGpioOpsPinConfig output_pin =
{
    .direction = FGPIO_DIR_OUTPUT,
    .en_irq = FALSE
};
static u32 output_pin_index = 0U;
static u32 tick_delay = SYS_TICK_DELAY;
static u32 tick_level = 0;
static u32 tick_rate = 0;
/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/*****************************************************************************/
static int GpioCmdUsage()
{
    printf("usage:\r\n");
    printf(" pin-name: [gpio-id]-[gpio-port]-[gpio-pin], e.g. 0-0-1, CTRL 0, PORT A, PIN 1\r\n");
    printf("    gpio in-pin [gpio-id] [gpio-port] [gpio-pin]\r\n");
    printf("        -- setup gpio input pin\r\n");
    printf("    gpio out-pin [gpio-id] [gpio-port] [gpio-pin]\r\n");
    printf("        -- setup gpio output pin\r\n");
    printf("    gpio toggle\r\n");
    printf("        -- toggle out-pin level and trigger in-pin interrupt \r\n");
    printf("    gpio tick [gpio-id] [gpio-port] [gpio-pin] [tick-rate]\r\n");
    printf("        -- toggle out-pin level in generic timer tick \r\n");

    return -1;
}

static void GpioAckPinIrq(s32 vector, void *param)
{
    printf("GPIO-%d-%c-%d, Interrupt Asserted !!! \r\n",
           FGPIO_OPS_PIN_CTRL_ID(input_pin_index),
           (FGPIO_OPS_PIN_PORT_A == FGPIO_OPS_PIN_PORT_ID(input_pin_index)) ? 'a' : 'b',
           FGPIO_OPS_PIN_ID(input_pin_index));
}

static void GpioTickIntrHandler(s32 vector, void *param)
{
    tick_level = (tick_level == 0) ? 1 : 0;
    FGpioOpsSetPinVal(output_pin_index, tick_level);

    if (tick_delay == 0U) /* stop timer after a while */
    {
        GenericTimerStop(GENERIC_TIMER_ID0);
    }

    GenericTimerSetTimerValue(GENERIC_TIMER_ID0, GenericTimerFrequecy() / tick_rate);

    tick_delay--;
}

static int GpioStartTick(u32 tick_rate)
{
    tick_delay = SYS_TICK_DELAY;
    tick_level = 0;

    FGpioOpsSetupPin(output_pin_index, &output_pin);

    /* stop timer */
    GenericTimerStop(GENERIC_TIMER_ID0);
    
    /* setup and enable intrrupt */
    InterruptSetPriority(GENERIC_TIMER_NS_IRQ_NUM, SYS_TICKINTR_PRIORITY);
    InterruptInstall(GENERIC_TIMER_NS_IRQ_NUM, GpioTickIntrHandler, NULL, NULL);
    InterruptUmask(GENERIC_TIMER_NS_IRQ_NUM);

	GenericTimerSetTimerValue(GENERIC_TIMER_ID0, GenericTimerFrequecy() / tick_rate);

	GenericTimerStart(GENERIC_TIMER_ID0);


    printf("start up, tick rate: %u, generic timer freq: %lu....\r\n",
           tick_rate,
           GenericTimerFrequecy());

    return 0;
}

static int GpioCmdEntry(int argc, char *argv[])
{
    int ret = 0;
    u32 ctrl_id = 0U;
    u32 port_id = 0U;
    u32 pin_id = 0U;
    static u32 set_level = FGPIO_OPS_LEVEL_LOW;
    u32 get_level;

    if (argc < 2)
    {
        GpioCmdUsage();
        return -1;
    }

    if (!strcmp(argv[1], "in-pin"))
    {
        if (argc < 5)
        {
            GpioCmdUsage();
            return -1;
        }

        ctrl_id = simple_strtoul(argv[2], NULL, 10);
        port_id = simple_strtoul(argv[3], NULL, 10);
        pin_id = simple_strtoul(argv[4], NULL, 10);
        input_pin_index = FGPIO_OPS_PIN_INDEX(ctrl_id, port_id, pin_id);

        FGpioOpsSetupPin(input_pin_index, &input_pin);
    }
    else if (!strcmp(argv[1], "out-pin"))
    {
        if (argc < 5)
        {
            GpioCmdUsage();
            return -1;
        }

        ctrl_id = simple_strtoul(argv[2], NULL, 10);
        port_id = simple_strtoul(argv[3], NULL, 10);
        pin_id = simple_strtoul(argv[4], NULL, 10);
        output_pin_index = FGPIO_OPS_PIN_INDEX(ctrl_id, port_id, pin_id);

        FGpioOpsSetupPin(output_pin_index, &output_pin);
    }
    else if (!strcmp(argv[1], "toggle"))
    {
        set_level = (FGPIO_OPS_LEVEL_LOW == set_level) ? FGPIO_OPS_LEVEL_HIGH : FGPIO_OPS_LEVEL_LOW;

        FGpioOpsSetIRQ(input_pin_index, TRUE);
        FGpioOpsSetPinVal(output_pin_index, set_level);
        FGpioOpsDump(input_pin_index);
        get_level = FGpioOpsGetPinVal(input_pin_index);

        if (set_level != get_level)
        {
            printf(" Failed to get input \r\n");
            return -1;
        }
        else
        {
            printf(" ==> Set GPIO-%d-%c-%d to %s\r\n",
                   FGPIO_OPS_PIN_CTRL_ID(output_pin_index),
                   (FGPIO_OPS_PIN_PORT_A == FGPIO_OPS_PIN_PORT_ID(output_pin_index)) ? 'a' : 'b',
                   FGPIO_OPS_PIN_ID(output_pin_index),
                   (set_level == FGPIO_PIN_LOW) ? "low" : "high");
            printf(" <== Get GPIO-%d-%c-%d as %s\r\n",
                   FGPIO_OPS_PIN_CTRL_ID(input_pin_index),
                   (FGPIO_OPS_PIN_PORT_A == FGPIO_OPS_PIN_PORT_ID(input_pin_index)) ? 'a' : 'b',
                   FGPIO_OPS_PIN_ID(input_pin_index),
                   (get_level == FGPIO_PIN_LOW) ? "low" : "high");
        }
    }
    else if (!strcmp(argv[1], "tick"))
    {
        if (argc < 6)
        {
            GpioCmdUsage();
            return -1;
        }

        ctrl_id = simple_strtoul(argv[2], NULL, 10);
        port_id = simple_strtoul(argv[3], NULL, 10);
        pin_id = simple_strtoul(argv[4], NULL, 10);
        output_pin_index = FGPIO_OPS_PIN_INDEX(ctrl_id, port_id, pin_id);

        tick_rate = simple_strtoul(argv[5], NULL, 10);

        ret = GpioStartTick(tick_rate);
    }

    return ret;
}

SHELL_EXPORT_EXIT_MSG(gpio) =
{
    {-2, "cmd input arg invalid"},
    {-1, "cmd input args not enough"},
    {FGPIO_OPS_OK, "success"},
    {FGPIO_OPS_INVALID_INPUT, "invalid input"},
    {FGPIO_OPS_INIT_FAILED, "gpio init failed"},
    {FGPIO_OPS_PIN_NOT_SUPPORT, "operation not supported in selected gpio pin"},
    {FGPIO_OPS_NOT_INITED, "gpio not yet init"},
    {FGPIO_OPS_IRQ_NOT_SETUP, "gpio interrupt not yet setup"},
    {FGPIO_OPS_TIMEOUT, "gpio operations wait timeout"}
};

SHELL_EXPORT_CMD_MSG(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), gpio, GpioCmdEntry, test gpio);
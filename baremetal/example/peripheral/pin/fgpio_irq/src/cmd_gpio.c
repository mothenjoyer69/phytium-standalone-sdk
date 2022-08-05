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
 * Date: 2022-03-01 11:16:31
 * LastEditTime: 2022-03-01 11:16:31
 * Description:  This files is for gpio cmd implementation
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0  zhugengyu   2022-3-3     init commit
 */
#include <string.h>
#include <stdio.h>
#include "strto.h"
#include "ft_types.h"
#include "ft_debug.h"
#include "ft_assert.h"
#include "fsleep.h"
#include "interrupt.h"

#include "../src/shell.h"
#include "fgpio_ops.h"

static int GpioCmdUsage()
{
	printf("usage:\r\n");
    printf(" pin-name: [gpio-id]-[gpio-port]-[gpio-pin], e.g. 0-a-1, CTRL 0, PORT A, PIN 1\r\n");
    printf("    gpio init [id]\r\n");
    printf("        -- setup gpio 'id' ctrl and pin mux\r\n");
    printf("    gpio pin-init [pin] [direction]\r\n");
    printf("        -- setup gpio pin 'pin-name' with 'direction' in/out\r\n");
    printf("    gpio pin-set [pin] [level]\r\n");
    printf("        -- set gpio pin 'pin-name' level 1/0\r\n");
    printf("    gpio pin-get [pin]\r\n");
    printf("        -- get gpio pin 'pin-name' level 1/0\r\n");
    printf("    gpio irq-trigger [output pin] [input pin] [irq type]\r\n");
    printf("        -- trigger gpio irq after setup done, use 'output pin' to generate pluse, 'input pin' to generate interrupt\r\n");
    printf("        -- irq type: 0: falling-edge, 1: rising-edge, 2: low-level, 3: high-level\r\n");   
    
    return -1;
}

static int GpioCmdEntry(int argc, char *argv[])
{
    int ret = 0;
    u32 id = 0;
    const char *pin_index = NULL;
    boolean is_input;
    FGpioOpsIndex pin = {0};
    u8 level = 0;
    int loop;
    static FGpioOpsIndex input_pin = {0};
    static FGpioOpsIndex output_pin = {0};
    static const char *irq_type_str[] = {"falling-edge", "rising-edge", "low-level", "high-level"};

    if (argc < 2)
    {
        GpioCmdUsage();
        return -1;
    }

    if (!strcmp(argv[1], "init"))
    {
        if (argc < 3)
        {
            GpioCmdUsage();
            return -1;            
        }

        id = simple_strtoul(argv[2], NULL, 16);
        ret = FGpioOpsInit(id);
    
        if (FGPIO_OPS_OK == ret)
            printf("Init GPIO-%d Success\r\n", id);
        else
            printf("Init GPIO-%d Failed, ret: %d\r\n", id, ret);
    }
    else if (!strcmp(argv[1], "pin-init"))
    {
        if (argc < 4)
        {
            GpioCmdUsage();
            return -1;            
        }

        pin_index = argv[2];
        ret = FGpioOpsGetPinIndex(pin_index, &pin);
        if (0 != ret)
            return ret;
            
        if ((!strcmp(argv[3], "in")) || (!strcmp(argv[3], "input")))
            is_input = TRUE;
        else if ((!strcmp(argv[3], "out")) || (!strcmp(argv[3], "output")))
            is_input = FALSE;

        ret = FGpioOpsSetupPin(pin, is_input);
        if (FGPIO_OPS_OK == ret)
        {
            printf("Setup GPIO-%d-%c-%d as %s Success\r\n", 
                    pin.ctrl_id, 
                    (FGPIO_PORT_A == pin.pin_id.port) ? 'a' : 'b', 
                    pin.pin_id.pin,
                    (is_input) ? "input" : "output");
        }
        else
        {
            printf("Setup GPIO-%d-%c-%d Failed, ret: %d\r\n", 
                    pin.ctrl_id, 
                    (FGPIO_PORT_A == pin.pin_id.port) ? 'a' : 'b', 
                    pin.pin_id.pin, ret);
        }
    }
    else if (!strcmp(argv[1], "pin-set"))
    {
        if (argc < 4)
        {
            GpioCmdUsage();
            return -1;            
        }

        pin_index = argv[2];
        ret = FGpioOpsGetPinIndex(pin_index, &pin);
        if (0 != ret)
            return ret;

        if ((!strcmp(argv[3], "hi")) || (!strcmp(argv[3], "high")))
            level = 1;
        else if ((!strcmp(argv[3], "lo")) || (!strcmp(argv[3], "low")))
            level = 0;

        ret = FGpioOpsSetPinVal(pin, level);
        if (FGPIO_OPS_OK == ret)
        {
            printf("==> Set GPIO-%d-%c-%d as %s Success\r\n", 
                    pin.ctrl_id, 
                    (FGPIO_PORT_A == pin.pin_id.port) ? 'a' : 'b', 
                    pin.pin_id.pin, 
                    (level == 0) ? "low" : "high");            
        }
        else
        {
            printf("==> Set GPIO-%d-%c-%d Failed, ret: %d\r\n", 
                    pin.ctrl_id, 
                    (FGPIO_PORT_A == pin.pin_id.port) ? 'a' : 'b', 
                    pin.pin_id.pin, 
                    ret);              
        }

    }
    else if (!strcmp(argv[1], "pin-get"))
    {
        if (argc < 3)
        {
            GpioCmdUsage();
            return -1;            
        }

        pin_index = argv[2];
        ret = FGpioOpsGetPinIndex(pin_index, &pin);
        if (0 != ret)
            return ret;

        level = 0;
        FGpioOpsGetPinVal(pin, &level);
        if (FGPIO_OPS_OK == ret)
        {
            printf("<== Get GPIO-%d-%c-%d in %s Success\r\n", 
                    pin.ctrl_id, 
                    (FGPIO_PORT_A == pin.pin_id.port) ? 'a' : 'b', 
                    pin.pin_id.pin, 
                    (level == 0) ? "low" : "high");
        }
        else
        {
            printf("<== Get GPIO-%d-%c-%d Failed, ret: %d\r\n", 
                    pin.ctrl_id, 
                    (FGPIO_PORT_A == pin.pin_id.port) ? 'a' : 'b', 
                    pin.pin_id.pin, 
                    ret);            
        }

    }
    else if (!strcmp(argv[1], "irq-trigger"))
    {
        if (argc < 5)
        {
            GpioCmdUsage();
            return -1;            
        }

        /* output pin */
        ret = FGpioOpsGetPinIndex(argv[2], &output_pin);
        if (0 != ret)
            return ret;

        /* input pin */
        ret = FGpioOpsGetPinIndex(argv[3], &input_pin);
        if (0 != ret)
            return ret;

        int irq_type = simple_strtoul(argv[4], NULL, 16);
        if (irq_type >= 4)
            return -2;

        printf("Trigger %s interrupt \r\n", irq_type_str[irq_type]);

        ret = FGpioOpsSetupIrq(output_pin, input_pin, irq_type);
        if (FGPIO_OPS_OK == ret)
        {
            printf("Setup Interrupt GPIO-%d-%c-%d ==> GPIO-%d-%c-%d Success \r\n", 
                    output_pin.ctrl_id, 
                    (FGPIO_PORT_A == output_pin.pin_id.port) ? 'a' : 'b', 
                    output_pin.pin_id.pin, 
                    input_pin.ctrl_id, 
                    (FGPIO_PORT_A == input_pin.pin_id.port) ? 'a' : 'b', 
                    input_pin.pin_id.pin);
        }
        else
        {
            printf("Setup Interrupt GPIO-%d-%c-%d ==> GPIO-%d-%c-%d Failed, ret: %d \r\n", 
                    output_pin.ctrl_id, 
                    (FGPIO_PORT_A == output_pin.pin_id.port) ? 'a' : 'b', 
                    output_pin.pin_id.pin, 
                    input_pin.ctrl_id, 
                    (FGPIO_PORT_A == input_pin.pin_id.port) ? 'a' : 'b', 
                    input_pin.pin_id.pin,
                    ret);            
        }

        ret = FGpioOpsTriggerIrq(output_pin, input_pin, irq_type);
        if (FGPIO_OPS_OK == ret)
        {
            printf("GPIO-%d-%c-%d ==> GPIO-%d-%c-%d, Interrrupt Asserted !!! \r\n", 
                    output_pin.ctrl_id, 
                    (FGPIO_PORT_A == output_pin.pin_id.port) ? 'a' : 'b', 
                    output_pin.pin_id.pin, 
                    input_pin.ctrl_id, 
                    (FGPIO_PORT_A == input_pin.pin_id.port) ? 'a' : 'b', 
                    input_pin.pin_id.pin);
        }
        else
        {
            printf("None Interrupt Assert, ret: %d\r\n", ret);
        }
    }
    else if (!strcmp(argv[1], "debug"))
    {
        if (argc < 3)
        {
            GpioCmdUsage();
            return -1;            
        }

        int id = simple_strtoul(argv[2], NULL, 10);
        printf("lookup GPIO-%d\r\n", id);
        ret = FGpioOpsDebug(id);
    }
    else if (!strcmp(argv[1], "error-code"))
    {
        ret = FGpioOpsErrorCode();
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
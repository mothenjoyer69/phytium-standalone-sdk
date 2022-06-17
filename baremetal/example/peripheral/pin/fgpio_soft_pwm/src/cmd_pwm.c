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
 * FilePath: cmd_pwm.c
 * Date: 2022-03-07 16:16:42
 * LastEditTime: 2022-03-07 16:16:42
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include <string.h>
#include <stdio.h>
#include "strto.h"
#include "ft_types.h"
#include "ft_debug.h"
#include "ft_assert.h"
#include "fsleep.h"
#include "interrupt.h"
#include "parameters.h"
#include "generic_timer.h"

#include "../src/shell.h"
#include "softpwm.h"

static FGpioOpsPin pwm_pin1;
static FGpioOpsPin pwm_pin2;
static FSoftPwm pwm_output_1;
static FSoftPwm pwm_output_2;
static boolean gpio_init = FALSE;
static u32 pwm_clk_hz = 10 * 1000; /* 10kHz */
static u32 pwm_range = 200;
static double pwm_duty = 0.6;
static u32 pwm_delay_ms = 2;

#define SYS_TICKINTR_PRIORITY  IRQ_PRIORITY_VALUE_11
static inline void SetupSysTick(GenericTimerTickHandler tick_cb)
{
    /* init system tick */
    GenericTimerSetupSystick(pwm_clk_hz, tick_cb, SYS_TICKINTR_PRIORITY);    
}

static inline void RevokeSysTick()
{
	GenericTimerInterruptDisable();
}

static void SWPwmCmdUsage()
{
	printf("usage:\r\n");
    printf(" pin-name: [gpio-id]-[gpio-port]-[gpio-pin], e.g. 0-a-1, CTRL 0, PORT A, PIN 1\r\n");
    printf("    sw_pwm init [pin1] [pin2]\r\n");
    printf("        -- init software pwm with 'pin1' and 'pin2' as output\r\n"); 
    printf("    sw_pwm make [duty 0 ~ 100] [freq_hz] [count]\r\n");
    printf("        -- generate 'count' num of pluse in 'freq_hz', 'pin1' with 'duty'/100, 'pin2' with duty (100 - 'duty')/100\r\n"); 
    printf("    sw_pwm deinit\r\n");
    printf("        -- deinit software pwm \r\n");
}

static int GpioInit(void)
{
    if (TRUE == gpio_init)
        return FSOFT_PWM_INVALID_STATE;

    int ret = FGpioOpsInit(FGPIO_ID_0);
    if (FSOFT_PWM_SUCCESS != ret)
        return ret;

    ret = FGpioOpsInit(FGPIO_ID_1);
    if (FSOFT_PWM_SUCCESS != ret)
        return ret;

    gpio_init = TRUE;
    return ret;
}

static int GpioDeinit(void)
{
    if (FALSE == gpio_init)
        return FSOFT_PWM_INVALID_STATE;

    int ret = FGpioOpsDeinit(FGPIO_ID_0);
    if (FSOFT_PWM_SUCCESS != ret)
        return ret;

    ret = FGpioOpsDeinit(FGPIO_ID_1);
    if (FSOFT_PWM_SUCCESS != ret)
        return ret;

    gpio_init = FALSE;
    return ret;    
}

static void SwPwmClkHandler()
{
    GenericTimerInterruptDisable();
    GenericTimerCompare(GenericTimerFrequecy() / pwm_clk_hz);
    GenericTimerInterruptEnable();

    pwm_output_1.clock_tick(&pwm_output_1);
    pwm_output_2.clock_tick(&pwm_output_2);
}

static int SWPwmMake(double duty, u32 freq_hz, u32 count)
{
    if (FALSE == gpio_init)
        return FSOFT_PWM_INVALID_STATE;

    if (freq_hz > pwm_clk_hz / 2)
        return FSOFT_PWM_INVAILD_INPUTS;

    if (duty > 0.98)
        return FSOFT_PWM_INVAILD_INPUTS;

    /* freq_hz = pwm_clk_hz / pwm_range ==> pwm_range = pwm_clk_hz / freq_hz */
    pwm_range = pwm_clk_hz / freq_hz;

    /* duty = high_level_rang / pwm_range ==> high_level_range = duty * pwm_range */
    pwm_duty = duty;

    /* count = pwm_delay_ms * freq_hz ==> pwm_delay_ms = 1000 * (count / freq_hz) */
    pwm_delay_ms = (u32)(((double)(count + 1) / (double)freq_hz) * 1000);

    printf("PWM  output start... \r\n");
    if (pwm_clk_hz >= 1000000)
    {
        printf("    clk freq: %d MHz\r\n", pwm_clk_hz / 1000000);
    }
    else if (pwm_clk_hz > 1000)
    {
        printf("    clk freq: %d KHz\r\n", pwm_clk_hz / 1000);
    }
    else
    {
        printf("    clk freq: %d Hz\r\n", pwm_clk_hz);
    }
    printf("    pwm freq: %d Hz\r\n", freq_hz);
    printf("    pwm range: 0 ~ %d\r\n", pwm_range);
    printf("    pwm duty: %f%%\r\n", pwm_duty * 100);
    printf("    total time: %d ms\r\n", pwm_delay_ms);

    int ret = FSoftPwmSetup(&pwm_output_1, pwm_pin1, pwm_range);
    if (FSOFT_PWM_SUCCESS != ret)
        return ret;

    ret = FSoftPwmSetup(&pwm_output_2, pwm_pin2, pwm_range);
    if (FSOFT_PWM_SUCCESS != ret)
        return ret;

    printf("Software PWM setup done !!! \r\n");

    pwm_output_1.start(&pwm_output_1);
    pwm_output_2.start(&pwm_output_2);
    SetupSysTick(SwPwmClkHandler); 

    /* start generate PWM, continues pwm_delay_ms */
    pwm_output_1.write(&pwm_output_1, (u32)(pwm_range * (1 - pwm_duty)));
    pwm_output_2.write(&pwm_output_2, (u32)(pwm_range * pwm_duty));

    fsleep_millisec(pwm_delay_ms);
    
    printf("PWM output done \r\n");
    RevokeSysTick();
    pwm_output_1.stop(&pwm_output_1);
    pwm_output_2.stop(&pwm_output_2);

    FSoftPwmRevoke(&pwm_output_1);
    FSoftPwmRevoke(&pwm_output_2);

    return FSOFT_PWM_SUCCESS;
}

static int SWPwmCmdEntry(int argc, char *argv[])
{
    int ret = FSOFT_PWM_SUCCESS;
    int times = 0;
    int range = 0;
    u32 freq_khz = 10;
    const char *pin1_s = NULL;
    const char *pin2_s = NULL;

    if (argc < 2)
    {
        SWPwmCmdUsage();
        return FSOFT_PWM_INPUT_ARG_NO_ENOUGH;
    }

    if (!strcmp(argv[1], "init"))
    {
        if (argc < 3)
        {
            SWPwmCmdUsage();
            return FSOFT_PWM_INPUT_ARG_NO_ENOUGH;            
        }

        pin1_s = argv[2];
        pin2_s = argv[3];

        if ((FGPIO_OPS_OK != FGpioOpsGetPinIndex(pin1_s, &pwm_pin1)) || 
            (FGPIO_OPS_OK != FGpioOpsGetPinIndex(pin2_s, &pwm_pin2)) )
            return FSOFT_PWM_INVAILD_INPUTS;

        printf("Output1: GPIO-%d-%c-%d \r\n",  
                pwm_pin1.id, 
                (FGPIO_PORT_A == pwm_pin1.index.port) ? 'a' : 'b', 
                pwm_pin1.index.pin);
        printf("Output2: GPIO-%d-%c-%d \r\n",  
                pwm_pin2.id, 
                (FGPIO_PORT_A == pwm_pin2.index.port) ? 'a' : 'b', 
                pwm_pin2.index.pin);
        ret = GpioInit();                
    }
    else if (!strcmp(argv[1], "make"))
    {
        if (argc < 5)
        {
            SWPwmCmdUsage();
            return FSOFT_PWM_INPUT_ARG_NO_ENOUGH;            
        }

        u32 duty;
        u32 freq_hz;
        u32 count;

        duty = (u32)simple_strtoul(argv[2], NULL, 10);
        freq_hz = (u32)simple_strtoul(argv[3], NULL, 10);
        count = (u32)simple_strtoul(argv[4], NULL, 10);

        ret = SWPwmMake((double)duty / 100, freq_hz, count);
    }
    else if (!strcmp(argv[1], "deinit"))
    {
        ret = GpioDeinit();
    }

    return ret;
}

SHELL_EXPORT_EXIT_MSG(sw_pwm) = {
    {FSOFT_PWM_SUCCESS, "success"},
    {FSOFT_PWM_INVALID_STATE, "invalid state"},
    {FSOFT_PWM_INPUT_ARG_NO_ENOUGH, "input arg not enough"},
    {FSOFT_PWM_INVAILD_INPUTS, "input arg is in wrong format"}
};

SHELL_EXPORT_CMD_MSG(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), sw_pwm, SWPwmCmdEntry, test software pwm);
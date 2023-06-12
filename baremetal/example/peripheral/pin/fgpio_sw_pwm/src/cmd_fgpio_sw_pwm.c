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
 * FilePath: cmd_fgpio_test.c
 * Date: 2022-08-17 15:15:33
 * LastEditTime: 2022-08-17 15:15:34
 * Description:  This file is for exposing some fgio_sw_pwm commands to users
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0.0 liqiaozhong 2022.10.15  add fgio_sw_pwm commands firstly and adapt it to e2000 board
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
#include "fgpio_sw_pwm.h"


/************************** Constant Definitions *****************************/
#define SYS_TICKINTR_PRIORITY  IRQ_PRIORITY_VALUE_11
#define SYS_TICK_DELAY   10000U
/**************************** Type Definitions *******************************/

static void GpioAckPinIrq(s32 vector, void *param); /*中断声明*/
/************************** Variable Definitions *****************************/
static FGpioOpsPinConfig output_pin =
{
    .direction = FGPIO_DIR_OUTPUT,
    .en_irq = FALSE
};
/*初始化输入输出引脚结构体*/
static u32 output_pin_index_1 = 0U;
static u32 output_pin_index_2 = 0U;
/*定义GPIO控制器结构（输出）*/
static u32 tick_delay = SYS_TICK_DELAY;
static u32 tick_level = 0;
/*make函数数据初始化*/
static FSoftPwm pwm_output_1;
static FSoftPwm pwm_output_2;
static boolean gpio_init = FALSE;
static u32 pwm_clk_hz = 10000; /* 10kHz */
static u32 pwm_range = 200;
static double pwm_duty = 0.6;
static u32 pwm_total_ms = 2;

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/*****************************************************************************/

static u64 ticks_per_beat;
static volatile u64 expected_ticks;

static inline void SetupSysTick(IrqHandler tick_cb)
{
    /* stop timer */
    GenericTimerStop(GENERIC_TIMER_ID0);
    
    /* setup and enable intrrupt */
    InterruptSetPriority(GENERIC_TIMER_NS_IRQ_NUM, SYS_TICKINTR_PRIORITY);
    InterruptInstall(GENERIC_TIMER_NS_IRQ_NUM, tick_cb, NULL, NULL);
    InterruptUmask(GENERIC_TIMER_NS_IRQ_NUM);

	GenericTimerSetTimerValue(GENERIC_TIMER_ID0, GenericTimerFrequecy() / pwm_clk_hz);
    GenericTimerInterruptDisable(GENERIC_TIMER_NS_IRQ_NUM);
	GenericTimerStart(GENERIC_TIMER_ID0);

}

static inline void RevokeSysTick()
{
    GenericTimerInterruptDisable(GENERIC_TIMER_NS_IRQ_NUM);
    printf("Tick is revoked !!! \r\n");
}

static void GpioCmdUsage()
{
    printf("usage:\r\n");
    printf(" pin-name: [gpio-id] [gpio-port] [gpio-pin], e.g. 0 a 1, CTRL 0, PORT A, PIN 1\r\n");
    printf("    sw_pwm output_init [gpio-id1] [gpio-port1] [gpio-pin1] [gpio-id2] [gpio-port2] [gpio-pin2]\r\n");
    printf("        -- init software pwm with two 'pins' as output\r\n");
    printf("    sw_pwm make [duty 0 ~ 100] [freq_hz] [pluse_num]\r\n");
    printf("        -- generate 'pluse_num' num of pluse in 'freq_hz', 'pin1' with 'duty'/100, 'pin2' with duty (100 - 'duty')/100\r\n");
    printf("    sw_pwm deinit\r\n");
    printf("        -- deinit software pwm \r\n");
}

static int GpioDeinit(void)
{
    if (FALSE == gpio_init)
    {
        return FGPIO_SW_PWM_INVALID_STATE;
    }

    int ret = FGpioPwmDeinit(output_pin_index_1);
    if (FGPIO_SW_PWM_OK != ret)
    {
        return ret;
    }

    ret = FGpioPwmDeinit(output_pin_index_2);
    if (FGPIO_SW_PWM_OK != ret)
    {
        return ret;
    }

    gpio_init = FALSE;
    return ret;
}

static void PwmClkHandler()
{
    GenericTimerInterruptDisable(GENERIC_TIMER_NS_IRQ_NUM);
    GenericTimerSetTimerValue(GENERIC_TIMER_ID0, GenericTimerFrequecy() / pwm_clk_hz);
    GenericTimerInterruptEnable(GENERIC_TIMER_ID0);
    FPwmTickInterruptHandler(&pwm_output_1);
    FPwmTickInterruptHandler(&pwm_output_2);
}

static int GpioPwmMake(double duty, u32 freq_hz, u32 pluse_num)
{
    if (FALSE == gpio_init)
    {
        return FGPIO_SW_PWM_NOT_INITED;
    }

    if (freq_hz > pwm_clk_hz / 2)
    {
        return FGPIO_SW_PWM_INVALID_INPUT;
    }

    if (duty > 0.98)
    {
        return FGPIO_SW_PWM_INVALID_INPUT;
    }

    /* freq_hz = pwm_clk_hz / pwm_range ==> pwm_range = pwm_clk_hz / freq_hz */
    pwm_range = pwm_clk_hz / freq_hz;/*用来降低到指定频率，数值表示每隔多少次系统tick，输出一个波形*/
    /* duty = high_level_rang / pwm_rane ==> high_level_range = duty * pwm_range */
    pwm_duty = duty;/*表示波形占空比*/
    /* pluse_num = pwm_total_ms * freq_hz ==> pwm_total_ms = 1000 * (pluse_num / freq_hz) */
    pwm_total_ms = (u32)(((double)(pluse_num) / (double)freq_hz) * 1000);/*表示从开始输出波形到结束所有波形的输出所需时间*/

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
    printf("    total time: %d ms\r\n", pwm_total_ms);

    int ret = FSoftPwmSetup(&pwm_output_1, output_pin_index_1, pwm_range);
    if (FGPIO_SW_PWM_OK != ret)
    {
        return ret;
    }

    ret = FSoftPwmSetup(&pwm_output_2, output_pin_index_2, pwm_range);
    if (FGPIO_SW_PWM_OK != ret)
    {
        return ret;
    }

    printf("Software PWM setup done !!! \r\n");

    printf("pwm1:");
    FPwmSetDuty(&pwm_output_1, (u32)(pwm_range * (1 - pwm_duty)));
    printf("pwm2:");
    FPwmSetDuty(&pwm_output_2, (u32)(pwm_range * pwm_duty));

    SetupSysTick(PwmClkHandler); /* start generate PWM, continues pwm_total_ms */
    fsleep_millisec(pwm_total_ms);
    printf("PWM output done !!!\r\n");
    RevokeSysTick();

    FPwmStop(&pwm_output_1);
    FPwmStop(&pwm_output_2);

    return FGPIO_SW_PWM_OK;
}

static int GpioCmdEntry(int argc, char *argv[])
{
    int ret = 0;
    u32 ctrl_id = 0U;
    u32 port_id = 0U;
    u32 pin_id = 0U;

    if (argc < 2)
    {
        GpioCmdUsage();
        return -1;
    }
    else if (!strcmp(argv[1], "output_init"))
    {
        if (argc < 7)
        {
            GpioCmdUsage();
            return -1;
        }
        ctrl_id = simple_strtoul(argv[2], NULL, 10);/* turn the input into decimal number*/
        port_id = simple_strtoul(argv[3], NULL, 10);
        pin_id = simple_strtoul(argv[4], NULL, 10);
        output_pin_index_1 = FGPIO_OPS_PIN_INDEX(ctrl_id, port_id, pin_id);

        printf("init_pin_index=0x%x\n", output_pin_index_1);
        FGpioOpsSetupPin(output_pin_index_1, &output_pin);
        printf("Init GPIO-%d-%c-%d as an output pin1\r\n",
               FGPIO_OPS_PIN_CTRL_ID(output_pin_index_1),
               FGPIO_OPS_PIN_PORT_ID(output_pin_index_1) == 0 ? 'a' : 'b',
               FGPIO_OPS_PIN_ID(output_pin_index_1));

        ctrl_id = simple_strtoul(argv[5], NULL, 10);
        port_id = simple_strtoul(argv[6], NULL, 10);
        pin_id = simple_strtoul(argv[7], NULL, 10);
        output_pin_index_2 = FGPIO_OPS_PIN_INDEX(ctrl_id, port_id, pin_id);

        printf("init_pin_index=0x%x\n", output_pin_index_2);
        FGpioOpsSetupPin(output_pin_index_2, &output_pin);
        printf("Init GPIO-%d-%c-%d as an output pin2\r\n",
               FGPIO_OPS_PIN_CTRL_ID(output_pin_index_2),
               FGPIO_OPS_PIN_PORT_ID(output_pin_index_2) == 0 ? 'a' : 'b',
               FGPIO_OPS_PIN_ID(output_pin_index_2));
        gpio_init = TRUE;
    }

    else if (!strcmp(argv[1], "make"))
    {
        if (argc < 5)
        {
            GpioCmdUsage();
            return -1;
        }

        u32 duty;
        u32 freq_hz;
        u32 pluse_num;

        duty = (u32)simple_strtoul(argv[2], NULL, 10);
        freq_hz = (u32)simple_strtoul(argv[3], NULL, 10);
        pluse_num = (u32)simple_strtoul(argv[4], NULL, 10);

        ret = GpioPwmMake((double)duty / 100, freq_hz, pluse_num);
    }
    else if (!strcmp(argv[1], "deinit"))
    {
        ret = GpioDeinit();
    }
    else
    {
        printf("no effective command !!!\r\n");
    }
    return ret;
}

SHELL_EXPORT_EXIT_MSG(sw_pwm) =
{
    {-3, "input level is unequal to output level"},
    {-2, "cmd input arg invalid"},
    {-1, "cmd input args not enough"},
    {FGPIO_SW_PWM_OK, "success"},
    {FGPIO_SW_PWM_INVALID_STATE, "invalid state"},
    {FGPIO_SW_PWM_INVALID_INPUT, "invalid input"},
    {FGPIO_SW_PWM_INIT_FAILED, "gpio init failed"},
    {FGPIO_SW_PWM_PIN_NOT_SUPPORT, "operation not supported in selected gpio pin"},
    {FGPIO_SW_PWM_NOT_INITED, "gpio not yet init"},
    {FGPIO_SW_PWM_IRQ_NOT_SETUP, "gpio interrupt not yet setup"},
    {FGPIO_SW_PWM_TIMEOUT, "gpio operations wait timeout"}
};

SHELL_EXPORT_CMD_MSG(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), sw_pwm, GpioCmdEntry, test sw_pwm);
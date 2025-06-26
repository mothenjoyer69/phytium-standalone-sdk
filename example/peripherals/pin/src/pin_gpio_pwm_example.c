/*
 * Copyright (C) 2022, Phytium Technology Co., Ltd.   All Rights Reserved.
 *
 * Licensed under the BSD 3-Clause License (the "License"); you may not use
 * this file except in compliance with the License. You may obtain a copy of
 * the License at
 *
 *     https://opensource.org/licenses/BSD-3-Clause
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 *
 * FilePath: pin_gpio_pwm_example.c
 * Date: 2022-03-01 15:36:33
 * LastEditTime: 2022-03-05 12:29:08
 * Description:  This file is for pin gpio pwm output example function implmentation.
 *
 * Modify History:
 *  Ver      Who        Date         Changes
 * -----   -------    --------     --------------------------------------
 *  1.0  liqiaozhong  2023/03/05   first commit
 *  1.1  liqiaozhong  2023/8/11    adapt to new iomux
 *  2.0  zhugengyu    2024/5/8     update interface to use gpio by pin
 */


/***************************** Include Files *********************************/
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#include <string.h>
#include <stdio.h>
#include "strto.h"

#include "ftypes.h"
#include "fdebug.h"
#include "fassert.h"
#include "fsleep.h"
#include "finterrupt.h"
#include "fgeneric_timer.h"
#include "fio_mux.h"

#include "fparameters.h"

#include "fgpio.h"

#include "pin_common.h"
#include "pin_gpio_pwm_example.h"
/************************** Constant Definitions *****************************/
#define SYS_TICK_DELAY   10000U
#define SYS_TICKINTR_PRIORITY  IRQ_PRIORITY_VALUE_11

#if defined(CONFIG_PHYTIUMPI_FIREFLY_BOARD)
static const u32 output_pin_index_1 = FGPIO_ID(FGPIO_CTRL_0, FGPIO_PIN_0);
static const u32 output_pin_index_2 = FGPIO_ID(FGPIO_CTRL_4, FGPIO_PIN_13);
#elif defined(CONFIG_E2000Q_DEMO_BOARD) || defined(CONFIG_E2000D_DEMO_BOARD)
static const u32 output_pin_index_1 = FGPIO_ID(FGPIO_CTRL_4, FGPIO_PIN_11);
static const u32 output_pin_index_2 = FGPIO_ID(FGPIO_CTRL_4, FGPIO_PIN_12);
#elif defined(CONFIG_PD2308_DEMO_BOARD)
static const u32 output_pin_index_1 = FGPIO_ID(FGPIO_CTRL_0, FGPIO_PIN_8);
static const u32 output_pin_index_2 = FGPIO_ID(FGPIO_CTRL_0, FGPIO_PIN_9);
#elif defined(CONFIG_D2000_TEST_BOARD)
static const u32 output_pin_index_1 = FGPIO_ID(FGPIO_CTRL_1, FGPIO_PORT_A, FGPIO_PIN_6);
static const u32 output_pin_index_2 = FGPIO_ID(FGPIO_CTRL_1, FGPIO_PORT_A, FGPIO_PIN_7);
#elif defined(CONFIG_PD2408_TEST_B_BOARD)
static const u32 output_pin_index_1 = FGPIO_ID(FGPIO_CTRL_1, FGPIO_PIN_7);
static const u32 output_pin_index_2 = FGPIO_ID(FGPIO_CTRL_1, FGPIO_PIN_8);
#endif

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/
static FGpio output_pin_instance_1;
static FGpio output_pin_instance_2;
static FSoftPwm pwm_output_1;
static FSoftPwm pwm_output_2;
/* pwm related parameters */
static u32 pwm_clk_hz = 10000; /* pwm system tick rate */
static u32 pwm_total_ms; /* represents the time pwm will lasting */
static u32 pwm_range; /* freq_hz = pwm_clk_hz / pwm_range ==> pwm_range = pwm_clk_hz / freq_hz */ 
               /* pwm_range indicates how many system ticks each time a waveform is output  */
static double pwm_duty = 0.8; /* duty cycle of pwm */
static u32 freq_hz = 400; /* waveform output rate */
static u32 pluse_num = 10; /* waveform number to output */
/***************** Macros (Inline Functions) Definitions *********************/
static inline void SetupSysTick(IrqHandler tick_cb)
{
    /* stop timer */
    GenericTimerStop(GENERIC_TIMER_ID0);
    
    /* setup and enable interrupt */
    InterruptSetPriority(GENERIC_TIMER_NS_IRQ_NUM, SYS_TICKINTR_PRIORITY);
    InterruptInstall(GENERIC_TIMER_NS_IRQ_NUM, tick_cb, NULL, NULL);
    InterruptUmask(GENERIC_TIMER_NS_IRQ_NUM);

	GenericTimerSetTimerValue(GENERIC_TIMER_ID0, GenericTimerFrequecy() / pwm_clk_hz);
    GenericTimerInterruptEnable(GENERIC_TIMER_ID0);
	GenericTimerStart(GENERIC_TIMER_ID0);

}

static inline void RevokeSysTick()
{
    GenericTimerInterruptDisable(GENERIC_TIMER_ID0);
    FPIN_TEST_DEBUG("Tick is revoked !!! \r\n");
}
/************************** Function Prototypes ******************************/

/************************** Function *****************************************/
static void PwmStart(FSoftPwm *const pwm)
{
    FASSERT(pwm);
    FASSERT(FALSE == pwm->is_running);

    pwm->level = FGPIO_PIN_LOW; /* start with low level */
    FGpioSetOutputValue(pwm->pin_instance, pwm->level);

    pwm->duty = 0;
    pwm->count = 1;

    pwm->is_running = TRUE;
    FPIN_TEST_DEBUG("Start PWM with duty:%d count:%d!!!\r\n",
                       pwm->duty,
                       pwm->count);

}

static int FSoftPwmSetup(FSoftPwm *const pwm, FGpio *pin_instance, u32 range)
{
    FASSERT(pwm);

    if (range == 0)
    {
        return FGPIO_SW_PWM_INVALID_INPUT;
    }

    pwm->pin_instance = pin_instance;
    pwm->range = range;
    pwm->is_running = FALSE;

    PwmStart(pwm);/* start pwm output, include pin set */

    return FGPIO_SW_PWM_OK;
}

static void FPwmStop(FSoftPwm *const pwm)
{
    FASSERT(pwm);
    FASSERT(TRUE == pwm->is_running);

    pwm->is_running = FALSE; /* endup with low level */
    FGpioSetOutputValue(pwm->pin_instance, FGPIO_PIN_LOW);
    FPIN_TEST_DEBUG("Stop pwm with level:%d!!!\r\n", FGPIO_PIN_LOW);
}

static void FPwmSetDuty(FSoftPwm *const pwm, u32 duty)
{
    FASSERT(pwm);
    FASSERT(duty <= pwm->range);

    pwm->duty = duty;
    FPIN_TEST_DEBUG("Set PWM duty as %f!!! \r\n", duty);
}

/* tick callback function, at the software level to achieve the output target waveform logic */
static void FPwmTickInterruptHandler(FSoftPwm *const pwm)
{
    FASSERT(pwm);
    if (pwm->is_running)
    {
        FGpioVal new_level = FGPIO_PIN_LOW;
        if (pwm->duty > 0)
        {
            if (pwm->duty < pwm->range) /*duty means PWM duty ratio*/
            {
                new_level = (pwm->count <= pwm->duty) ? FGPIO_PIN_HIGH : FGPIO_PIN_LOW; /* toggle level if over-pass PWM range */
            }
            else
            {
                new_level = FGPIO_PIN_HIGH;
            }
        }
        if (pwm->level != new_level)
        {
            pwm->level = new_level;
            FGpioSetOutputValue(pwm->pin_instance, pwm->level);
        }
        if (++pwm->count > pwm->range) /*update count if over-pass PWM range*/
        {
            pwm->count = 1;
        }
    }
}

static void PwmClkHandler()
{
    GenericTimerInterruptDisable(GENERIC_TIMER_ID0);
    GenericTimerSetTimerValue(GENERIC_TIMER_ID0, GenericTimerFrequecy() / pwm_clk_hz);
    GenericTimerInterruptEnable(GENERIC_TIMER_ID0);
    FPwmTickInterruptHandler(&pwm_output_1);
    FPwmTickInterruptHandler(&pwm_output_2);
    FPwmTickInterruptHandler(&pwm_output_1);
    FPwmTickInterruptHandler(&pwm_output_2);
}


/* function of gpio pwm example */
int FPinGpioPwmExample(void)
{
    int ret = 0;

    memset(&output_pin_instance_1, 0, sizeof(output_pin_instance_1));
    memset(&output_pin_instance_2, 0, sizeof(output_pin_instance_2));

    printf("pin1: %d pin2: %d \r\n", output_pin_index_1, output_pin_index_2);

    /* init ctrl */
    FGpioConfig output_pin_1_cfg = *FGpioLookupConfig(output_pin_index_1);
    FGpioConfig output_pin_2_cfg = *FGpioLookupConfig(output_pin_index_2);

    ret = FGpioCfgInitialize(&output_pin_instance_1, &output_pin_1_cfg);
    FASSERT(ret == FT_SUCCESS);
    
    ret = FGpioCfgInitialize(&output_pin_instance_2, &output_pin_2_cfg);
    FASSERT(ret == FT_SUCCESS);    

    /* init pins */
    FIOMuxInit();
#if defined(CONFIG_D2000_TEST_BOARD)
    FIOPadSetGpioMux(output_pin_1_cfg.ctrl, output_pin_1_cfg.port, (u32)output_pin_1_cfg.pin);
    FIOPadSetGpioMux(output_pin_2_cfg.ctrl, output_pin_1_cfg.port, (u32)output_pin_2_cfg.pin);
#else
    FIOPadSetGpioMux(output_pin_1_cfg.ctrl, (u32)output_pin_1_cfg.pin);
    FIOPadSetGpioMux(output_pin_2_cfg.ctrl, (u32)output_pin_2_cfg.pin);
#endif

    FGpioSetDirection(&output_pin_instance_1, FGPIO_DIR_OUTPUT);
    FGpioSetDirection(&output_pin_instance_2, FGPIO_DIR_OUTPUT);

    /* pwm instance init */
    pwm_range = pwm_clk_hz / freq_hz;
    pwm_total_ms = (u32)(((double)(pluse_num) / (double)freq_hz) * 1000);
    
    printf("Pwm task start.\r\n");

    ret = FSoftPwmSetup(&pwm_output_1, &output_pin_instance_1, pwm_range);
    ret = FSoftPwmSetup(&pwm_output_2, &output_pin_instance_2, pwm_range);
    if (FGPIO_SW_PWM_OK != ret)
    {
        printf("Pwm instance init failed.\r\n");
        goto exit;
    }

    FPwmSetDuty(&pwm_output_1, (u32)(pwm_range * (1 - pwm_duty)));
    FPwmSetDuty(&pwm_output_2, (u32)(pwm_range * pwm_duty));

    /* operations */
    fsleep_millisec(1000);

    SetupSysTick(PwmClkHandler); /* start generate pwm, continues pwm_total_ms */
    fsleep_millisec(pwm_total_ms);
    printf("Pwm output done.\r\n");

exit:
    FIOMuxDeInit();
    /* tick revoke and deinit */
    RevokeSysTick();
    FPwmStop(&pwm_output_1);
    FPwmStop(&pwm_output_2);
    FGpioDeInitialize(&output_pin_instance_1);
    FGpioDeInitialize(&output_pin_instance_2);

    /* print message on example run result */
    if (0 == ret)
    {
        printf("%s@%d: pin GPIO pwm signal send [success].\r\n", __func__, __LINE__);
    }
    else
    {
        printf("%s@%d: pin GPIO pwm signal send [failure].\r\n", __func__, __LINE__);
    }
    printf("Console part finish, you should check the actual pwm wave on oscilloscope.\r\n");

    return ret;
}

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
 * FilePath: pin_gpio_intr_example.c
 * Date: 2022-03-01 12:54:42
 * LastEditTime: 2022-03-05 17:28:07
 * Description:  This file is for pin gpio interrupt tigger example function implmentation.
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
#include "fcpu_info.h"
#include "fio_mux.h"

#include "fparameters.h"

#include "fgpio.h"

#include "pin_common.h"
#include "pin_gpio_intr_example.h"
/************************** Constant Definitions *****************************/
#if defined(CONFIG_PHYTIUMPI_FIREFLY_BOARD)
static const u32 input_pin_index = FGPIO_ID(FGPIO_CTRL_0, FGPIO_PIN_0);
static const u32 output_pin_index = FGPIO_ID(FGPIO_CTRL_4, FGPIO_PIN_13);
#elif defined(CONFIG_E2000Q_DEMO_BOARD) || defined(CONFIG_E2000D_DEMO_BOARD)
static const u32 input_pin_index = FGPIO_ID(FGPIO_CTRL_4, FGPIO_PIN_11);
static const u32 output_pin_index = FGPIO_ID(FGPIO_CTRL_4, FGPIO_PIN_12);
#elif defined(CONFIG_PD2308_DEMO_BOARD)
static const u32 input_pin_index = FGPIO_ID(FGPIO_CTRL_0, FGPIO_PIN_8);
static const u32 output_pin_index = FGPIO_ID(FGPIO_CTRL_0, FGPIO_PIN_10);
#elif defined(CONFIG_D2000_TEST_BOARD)
static const u32 input_pin_index = FGPIO_ID(FGPIO_CTRL_1, FGPIO_PORT_A, FGPIO_PIN_6);
static const u32 output_pin_index = FGPIO_ID(FGPIO_CTRL_1, FGPIO_PORT_A, FGPIO_PIN_7);
#elif defined(CONFIG_PD2408_TEST_B_BOARD)
static const u32 input_pin_index = FGPIO_ID(FGPIO_CTRL_1, FGPIO_PIN_7);
static const u32 output_pin_index = FGPIO_ID(FGPIO_CTRL_1, FGPIO_PIN_8);
#endif

static FGpioIrqType irq_type = FGPIO_IRQ_TYPE_EDGE_RISING;
static const char *irq_type_names[] = 
{
    [FGPIO_IRQ_TYPE_EDGE_FALLING] = "falling edge",
    [FGPIO_IRQ_TYPE_EDGE_RISING] = "rising edge",
    [FGPIO_IRQ_TYPE_LEVEL_LOW] = "level low",
    [FGPIO_IRQ_TYPE_LEVEL_HIGH] = "level high"
};
/**************************** Type Definitions *******************************/
static int intr_flag = 0;
/************************** Variable Definitions *****************************/
static FGpio input_pin_instance;
static FGpio output_pin_instance;
/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/************************** Function *****************************************/
static void FPinAckIrq(s32 vector, void *param)
{
    printf("Assert %s for gpio %d-%c-%d !!!\n", 
          irq_type_names[irq_type], 
          input_pin_instance.config.ctrl,
          (input_pin_instance.config.port == FGPIO_PORT_A)?'a':'b',
          input_pin_instance.config.pin);

    intr_flag = 1;

    /* for level-triggered interrupt, reset out-pin level so that interrupt 
       occurr once only */
    if ((FGPIO_IRQ_TYPE_EDGE_FALLING == irq_type) || (FGPIO_IRQ_TYPE_LEVEL_LOW == irq_type))
    {
        FGpioSetOutputValue(&output_pin_instance, FGPIO_PIN_HIGH);
    }
    else if ((FGPIO_IRQ_TYPE_EDGE_RISING == irq_type) || (FGPIO_IRQ_TYPE_LEVEL_HIGH == irq_type))
    {
        FGpioSetOutputValue(&output_pin_instance, FGPIO_PIN_LOW);
    }

    if ((FGPIO_IRQ_TYPE_LEVEL_LOW == irq_type) || (FGPIO_IRQ_TYPE_LEVEL_HIGH == irq_type))
    {
        FGpioSetInterruptMask(&input_pin_instance, FALSE); /* disable pin irq */
    }
}

static void FPinTriggerFallingEdgeIrq(void)
{
    intr_flag = 0;
    FGpioSetInterruptType(&input_pin_instance, FGPIO_IRQ_TYPE_EDGE_FALLING);
    FGpioSetInterruptMask(&input_pin_instance, TRUE);

    FGpioSetOutputValue(&output_pin_instance, FGPIO_PIN_LOW); /* init output pin with low level*/
    fsleep_millisec(100);

    /* falling edge */
    FGpioSetOutputValue(&output_pin_instance, FGPIO_PIN_HIGH);
    fsleep_millisec(100);
    FGpioSetOutputValue(&output_pin_instance, FGPIO_PIN_LOW);
}

static void FPinTriggerRisingEdgeIrq(void)
{
    intr_flag = 0;
    FGpioSetInterruptType(&input_pin_instance, FGPIO_IRQ_TYPE_EDGE_RISING);
    FGpioSetInterruptMask(&input_pin_instance, TRUE);

    FGpioSetOutputValue(&output_pin_instance, FGPIO_PIN_LOW); /* init output pin with low level*/
    fsleep_millisec(100);

    /* rising edge */
    FGpioSetOutputValue(&output_pin_instance, FGPIO_PIN_LOW);
    fsleep_millisec(100);
    FGpioSetOutputValue(&output_pin_instance, FGPIO_PIN_HIGH);
}

static void FPinTriggerLevelLowIrq(void)
{
    intr_flag = 0;
    FGpioSetInterruptType(&input_pin_instance, FGPIO_IRQ_TYPE_LEVEL_LOW);
    FGpioSetInterruptMask(&input_pin_instance, TRUE);

    FGpioSetOutputValue(&output_pin_instance, FGPIO_PIN_HIGH);
    fsleep_millisec(100);

    /* level low */
    FGpioSetOutputValue(&output_pin_instance, FGPIO_PIN_LOW);
}

static void FPinTriggerLevelHighIrq(void)
{
    intr_flag = 0;
    FGpioSetInterruptType(&input_pin_instance, FGPIO_IRQ_TYPE_LEVEL_HIGH);
    FGpioSetInterruptMask(&input_pin_instance, TRUE);

    FGpioSetOutputValue(&output_pin_instance, FGPIO_PIN_LOW);
    fsleep_millisec(100);

    /* level high */
    FGpioSetOutputValue(&output_pin_instance, FGPIO_PIN_HIGH);
}

/* function of gpio interrupt trigger example */
int FPinGpioIntrExample(void)
{
    int ret = 0;
    u32 cpu_id;
    u32 irq_num;
    u32 irq_priority = 0U;

    memset(&input_pin_instance, 0, sizeof(input_pin_instance));
    memset(&output_pin_instance, 0, sizeof(output_pin_instance));

    /* init ctrl */
    FGpioConfig input_cfg = *FGpioLookupConfig(input_pin_index);
    FGpioConfig output_cfg = *FGpioLookupConfig(output_pin_index);

    FIOMuxInit();

    ret = FGpioCfgInitialize(&input_pin_instance, &input_cfg);
    FASSERT(ret == FT_SUCCESS);

    irq_num = input_pin_instance.config.irq_num;
    
    ret = FGpioCfgInitialize(&output_pin_instance, &output_cfg);
    FASSERT(ret == FT_SUCCESS);    

#if defined(CONFIG_D2000_TEST_BOARD)
    FIOPadSetGpioMux(input_pin_instance.config.ctrl, input_pin_instance.config.port, (u32)input_pin_instance.config.pin);
    FIOPadSetGpioMux(output_pin_instance.config.ctrl, output_pin_instance.config.port, (u32)output_pin_instance.config.pin);   
#else
    FIOPadSetGpioMux(input_pin_instance.config.ctrl, (u32)input_pin_instance.config.pin);
    FIOPadSetGpioMux(output_pin_instance.config.ctrl, (u32)output_pin_instance.config.pin);
#endif

    FGpioSetDirection(&input_pin_instance, FGPIO_DIR_INPUT);
    FGpioSetDirection(&output_pin_instance, FGPIO_DIR_OUTPUT);

    /* input pin irq set */
    if (input_pin_instance.config.cap & FGPIO_CAP_IRQ_NONE)
    {
        printf("input gpio %u-%u-%u do not support interrupt\r\n", 
                                input_pin_instance.config.ctrl,
                                input_pin_instance.config.port,
                                input_pin_instance.config.pin);
        intr_flag = 0;
        goto exit;
    }

    GetCpuId(&cpu_id);

    FPIN_TEST_INFO("cpu_id is cpu_id %d, irq_num %d", cpu_id, irq_num);
    InterruptSetTargetCpus(irq_num, cpu_id);
    InterruptSetPriority(irq_num, irq_priority); /* setup interrupt */
    
    FGpioRegisterInterruptCB(&input_pin_instance, 
                             FPinAckIrq, 
                             NULL); /* register intr callback to intr map */

    InterruptInstall(irq_num,
                    FGpioInterruptHandler,
                    NULL,
                    NULL); /* register intr handler */

    InterruptUmask(irq_num);

    /* trigger irq as one of four types */
    switch (irq_type)
    {
        case FGPIO_IRQ_TYPE_EDGE_FALLING:
            FPinTriggerFallingEdgeIrq();
            break;
        case FGPIO_IRQ_TYPE_EDGE_RISING:
            FPinTriggerRisingEdgeIrq();
            break;
        case FGPIO_IRQ_TYPE_LEVEL_LOW:
            FPinTriggerLevelLowIrq();
            break;
        case FGPIO_IRQ_TYPE_LEVEL_HIGH:    
            FPinTriggerLevelHighIrq();
            break;
    }

    /* wait interrupt handle done */
    fsleep_millisec(10);

exit:
    FIOMuxDeInit();
    FGpioSetInterruptMask(&input_pin_instance, FALSE);

    /* deinit ctrl and pin instance */  
    FGpioDeInitialize(&input_pin_instance);
    FGpioDeInitialize(&output_pin_instance);

    InterruptMask(irq_num);
    /* print message on example run result */
    if (1 == intr_flag)
    {
        printf("%s@%d: pin GPIO intr example [success].\r\n", __func__, __LINE__);
        return 0;
    }
    else
    {
        printf("%s@%d: pin GPIO intr example [failure].\r\n", __func__, __LINE__);
        return 1;
    } 
}

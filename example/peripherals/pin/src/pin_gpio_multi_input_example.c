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
#define GPIO_INPUT_PIN_NUM          3U

static const u32 pin_index_array[GPIO_INPUT_PIN_NUM] = 
{
    FGPIO_ID(FGPIO_CTRL_4, FGPIO_PIN_13), /* IRQ 189 */
    FGPIO_ID(FGPIO_CTRL_0, FGPIO_PIN_0),  /* IRQ 140 */
    FGPIO_ID(FGPIO_CTRL_4, FGPIO_PIN_12)  /* IRQ 189 */
};
#elif defined(CONFIG_E2000Q_DEMO_BOARD) || defined(CONFIG_E2000D_DEMO_BOARD)
#define GPIO_INPUT_PIN_NUM          2U

static const u32 pin_index_array[GPIO_INPUT_PIN_NUM] = 
{
    FGPIO_ID(FGPIO_CTRL_4, FGPIO_PIN_11),
    FGPIO_ID(FGPIO_CTRL_4, FGPIO_PIN_12)
};
#elif defined(CONFIG_PD2308_DEMO_BOARD)
#define GPIO_INPUT_PIN_NUM          2U

static const u32 pin_index_array[GPIO_INPUT_PIN_NUM] = 
{
    FGPIO_ID(FGPIO_CTRL_0, FGPIO_PIN_8),
    FGPIO_ID(FGPIO_CTRL_0, FGPIO_PIN_10)
};
#elif defined(CONFIG_D2000_TEST_BOARD)
#define GPIO_INPUT_PIN_NUM          2U

static const u32 pin_index_array[GPIO_INPUT_PIN_NUM] = 
{
    FGPIO_ID(FGPIO_CTRL_1, FGPIO_PORT_A, FGPIO_PIN_6),
    FGPIO_ID(FGPIO_CTRL_1, FGPIO_PORT_A, FGPIO_PIN_7)
};
#elif defined(CONFIG_PD2408_TEST_B_BOARD)
#define GPIO_INPUT_PIN_NUM          2U

static const u32 pin_index_array[GPIO_INPUT_PIN_NUM] = 
{
    FGPIO_ID(FGPIO_CTRL_1, FGPIO_PIN_0),
    FGPIO_ID(FGPIO_CTRL_1, FGPIO_PIN_1)
};
#endif

static FGpioIrqType irq_type = FGPIO_IRQ_TYPE_LEVEL_LOW;
static const char *irq_type_names[] = 
{
    [FGPIO_IRQ_TYPE_EDGE_FALLING] = "falling edge",
    [FGPIO_IRQ_TYPE_EDGE_RISING] = "rising edge",
    [FGPIO_IRQ_TYPE_LEVEL_LOW] = "level low",
    [FGPIO_IRQ_TYPE_LEVEL_HIGH] = "level high"
};
/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/
static int intr_count = 0;
static FGpio pin_array[GPIO_INPUT_PIN_NUM];
static FGpioConfig pin_config_array[GPIO_INPUT_PIN_NUM];
/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/************************** Function *****************************************/
static void FPinAckPinIrq(s32 vector, void *param)
{
    FGpio *pin = (FGpio *)param;
    printf("Assert %s for gpio %d-%c-%d !!!\n", 
          irq_type_names[irq_type], 
          pin->config.ctrl,
          (pin->config.port == FGPIO_PORT_A)?'a':'b',
          pin->config.pin);

    intr_count++;

    /* level-sensitive interrupts keeps comming if not disabled */
    if ((FGPIO_IRQ_TYPE_LEVEL_LOW == irq_type) || (FGPIO_IRQ_TYPE_LEVEL_HIGH == irq_type))
    {
        FGpioSetInterruptMask(pin, FALSE); /* disable pin irq */
    }
}

int FPinGpioMultiInputExample(void)
{
    int ret = 0;
    u32 cpu_id;
    u32 irq_priority = 0;

    intr_count = 0;
    memset(&pin_array, 0, sizeof(pin_array));

    GetCpuId(&cpu_id);
    FPIN_TEST_INFO("cpu_id is cpu_id %d", cpu_id);

    FIOMuxInit();

    for (int i = 0; i < GPIO_INPUT_PIN_NUM; i++)
    {
        pin_config_array[i] = *FGpioLookupConfig(pin_index_array[i]);

        /* init input pins */
        ret = FGpioCfgInitialize(&pin_array[i], &pin_config_array[i]);
        FASSERT(ret == FT_SUCCESS);

        /* set iomux for input inputs */
#if defined(CONFIG_D2000_TEST_BOARD)
        FIOPadSetGpioMux(pin_array[i].config.ctrl, pin_array[i].config.port, pin_array[i].config.pin);
#else
        FIOPadSetGpioMux(pin_array[i].config.ctrl, pin_array[i].config.pin);
#endif

        /* set pin direction as input */
        FGpioSetDirection(&pin_array[i], FGPIO_DIR_INPUT);

        /* check if input pin support interrupt */
        if (pin_array[i].config.cap & FGPIO_CAP_IRQ_NONE)
        {
            printf("interrupt not supported !!!");
            goto exit;            
        }

        /* register pin intr callback */
        FGpioRegisterInterruptCB(&pin_array[i], 
                                FPinAckPinIrq, 
                                &pin_array[i]);        

        /* setup interrupt for input pin, if multi pin shared the same interrupt id, interrupt callback
          will be handle by interrupt map internally */
        InterruptInstall(pin_array[i].config.irq_num,
                        FGpioInterruptHandler,
                        NULL,
                        NULL); /* register intr handler */

        FPIN_TEST_INFO("pin %d-%d irq = %d", 
                        pin_array[i].config.ctrl,
                        pin_array[i].config.pin,
                        pin_array[i].config.irq_num);

        InterruptSetTargetCpus(pin_array[i].config.irq_num, cpu_id);
        InterruptSetPriority(pin_array[i].config.irq_num, irq_priority);
        InterruptUmask(pin_array[i].config.irq_num);

        FGpioSetInterruptMask(&pin_array[i], TRUE);
    }

    /* wait interrupt handle done */
    fsleep_millisec(10);

exit:
    for (int i = 0; i < GPIO_INPUT_PIN_NUM; i++)
    {
        FGpioSetInterruptMask(&pin_array[i], FALSE);

        InterruptUmask(pin_array[i].config.irq_num);

        FGpioDeInitialize(&pin_array[i]);
    }

    FIOMuxDeInit();
    /* print message on example run result */
    if (intr_count == GPIO_INPUT_PIN_NUM)
    {
        printf("%s@%d: pin GPIO multi input example [success].\r\n", __func__, __LINE__);
        return 0;
    }
    else
    {
        printf("%s@%d: pin GPIO multi input example [failure].\r\n", __func__, __LINE__);
        return 1;
    }
}
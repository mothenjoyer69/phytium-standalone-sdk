/*
 * Copyright (C) 2024, Phytium Technology Co., Ltd.   All Rights Reserved.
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
 * FilePath: gic_mbis_example.c
 * Date: 2024-12-18 17:59:59
 * LastEditTime: 2024-12-18 17:59:59
 * Description:  This file is for GIC MBIS feature test example function implmentation.
 *
 * Modify History:
 *  Ver      Who         Date         Changes
 * -----   ------      --------     --------------------------------------
 *  1.0  liqiaozhong   2024/12/18    first commit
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

/***************** Macros (Inline Functions) Definitions *********************/
#define FPIN_TEST_DEBUG_TAG "FPIN_TEST"
#define FPIN_TEST_DEBUG(format, ...) FT_DEBUG_PRINT_D(FPIN_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define FPIN_TEST_INFO(format, ...) FT_DEBUG_PRINT_I(FPIN_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define FPIN_TEST_WARRN(format, ...) FT_DEBUG_PRINT_W(FPIN_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define FPIN_TEST_ERROR(format, ...) FT_DEBUG_PRINT_E(FPIN_TEST_DEBUG_TAG, format, ##__VA_ARGS__)

#define TEST_INT_ID     71 /* E2000上保留中断irq-71，没有外设使用到这个中断号 */
#define IRQ_PRIORITY_1  1
#define IRQ_PRIORITY_2  2
/************************** Constant Definitions *****************************/
static const u32 input_pin_index = FGPIO_ID(FGPIO_CTRL_4, FGPIO_PIN_13);
/**************************** Type Definitions *******************************/
/************************** Variable Definitions *****************************/
static FGpio input_pin_instance;
static int mbis_intr_flag = 0;
/************************** Function Prototypes ******************************/
/************************** Function *****************************************/
void GicMbisTestIntrHandler(s32 vector, void *param)
{
    FPIN_TEST_INFO("MBIS intr trigger, int id = %d", vector);
    mbis_intr_flag = 1;
}

/* function of gpio interrupt trigger example */
int FGicMbisExample(void)
{
    int ret = 0;
    u32 cpu_id;
    u32 irq_num;
    mbis_intr_flag = 0;

    memset(&input_pin_instance, 0, sizeof(input_pin_instance));

    /* GPIO控制器初始化，还原实际使用场景，实际上控制器不初始化也能完成message中断检测 */
    FGpioConfig input_cfg = *FGpioLookupConfig(input_pin_index);

    FIOMuxInit();

    ret = FGpioCfgInitialize(&input_pin_instance, &input_cfg);
    if (ret)
    {
        FPIN_TEST_ERROR("FGpioCfgInitialize() fail.");
        goto exit;
    }

    irq_num = input_pin_instance.config.irq_num;
    
    FIOPadSetGpioMux(input_pin_instance.config.ctrl, (u32)input_pin_instance.config.pin);

    FGpioSetDirection(&input_pin_instance, FGPIO_DIR_INPUT);

    /* GIC配置 GPIO对应irq-189 */
    GetCpuId(&cpu_id);
    FPIN_TEST_INFO("cpu_id is cpu_id %d, irq_num %d", cpu_id, irq_num);
    InterruptSetTargetCpus(irq_num, cpu_id);
    InterruptSetPriority(irq_num, IRQ_PRIORITY_1); /* setup interrupt */
    InterruptInstall(irq_num,
                    FGpioInterruptHandler,
                    NULL,
                    NULL); /* register intr handler */
    InterruptUmask(irq_num);


    /* GIC配置 E2000上保留中断irq-71 */
    GetCpuId(&cpu_id);
    FPIN_TEST_INFO("cpu_id is cpu_id %d, irq_num %d", cpu_id, TEST_INT_ID);
    InterruptSetTargetCpus(TEST_INT_ID, cpu_id);
    InterruptSetPriority(TEST_INT_ID, IRQ_PRIORITY_2); /* setup interrupt */
    InterruptInstall(TEST_INT_ID,
                     GicMbisTestIntrHandler,
                     NULL,
                     NULL); /* register intr handler */
    InterruptUmask(TEST_INT_ID);

    /* GPIO外设有限中断屏蔽 */
    FGpioSetInterruptMask(&input_pin_instance, FALSE);
    FPIN_TEST_INFO("The wired interrupts from GPIO have been masked.");

    /* 检测GIC中MBIS位是否为1，为1说明支持MBIS */
    if(FGicGetMbis())
    {
        FPIN_TEST_INFO("MBIS feature is ok.");
    }
    else
    {
        FPIN_TEST_ERROR("MBIS feature is not supported.");
        ret = -1;
        goto exit; 
    }  

    /* 向irq-189发送消息中断，此时这个中断处于penging状态，这里是为了测试外设开启时MBIS功能是否正常 */
    printf("Send message intr to irq-%d, keep 100ms...\r\n", irq_num);
    FGicSetSpiMessage(irq_num, TRUE);

    /* 中断处于active and pending状态 */
    fsleep_millisec(100);

    /* 取消irq-189中断断言 */
    FGicSetSpiMessage(irq_num, FALSE);

    /* 向irq-71发送消息中断，这里是为了测试保留中断中是否可以使用MBIS功能 */
    printf("Send message intr to irq-%d, keep 100ms...\r\n", TEST_INT_ID);
    FGicSetSpiMessage(TEST_INT_ID, TRUE);

    fsleep_millisec(100);

    FGicSetSpiMessage(TEST_INT_ID, FALSE);
    printf("Stop message intr.\r\n");

    /* 等待中断响应完毕 */
    fsleep_millisec(1000);

exit:
    InterruptMask(irq_num);
    InterruptMask(TEST_INT_ID);
    /* print message on example run result */
    if (ret == 0 && mbis_intr_flag == 1)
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
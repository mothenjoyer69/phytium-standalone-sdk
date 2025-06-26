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
 * FilePath: spim_intr_trigger_test.c
 * Date: 2024-07-03 14:53:42
 * LastEditTime: 2024-07-12 17:46:03
 * Description:  This file is for spim intr trigger test function implmentation.
 *
 * Modify History:
 *  Ver      Who          Date         Changes
 * -----    ------      --------    --------------------------------------
 *  1.0     liyilun    2024/7/3     add spim intr trigger test
 */
/***************************** Include Files *********************************/
#include <stdio.h>
#include <string.h>

#include "fdebug.h"
#include "fsleep.h"
#include "finterrupt.h"
#include "fparameters.h"

#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
#warning "Please include sdkconfig.h"
#endif

#include "fio_mux.h"
#include "fspim_hw.h"
#include "fcache.h"

#include "spim_intr_trigger_test.h"

#if defined(CONFIG_E2000D_DEMO_BOARD) || defined(CONFIG_E2000Q_DEMO_BOARD)
#define FSPIM_TEST_ID 2 /*default spim test id*/

#else
#define FSPIM_TEST_ID 0 /*default spim test id*/

#endif

#define FSPIM_DEBUG_TAG "SPIM_INTR_TRIGGER_TEST"
#define FSPIM_ERROR(format, ...) FT_DEBUG_PRINT_E(FSPIM_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSPIM_WARN(format, ...) FT_DEBUG_PRINT_W(FSPIM_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSPIM_INFO(format, ...) FT_DEBUG_PRINT_I(FSPIM_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSPIM_DEBUG(format, ...) FT_DEBUG_PRINT_D(FSPIM_DEBUG_TAG, format, ##__VA_ARGS__)

#define FSPIM_CALL_INTR_EVT_HANDLDER(instance_p, evt) \
    if (instance_p->evt_handler[evt])                 \
    instance_p->evt_handler[evt](instance_p, instance_p->evt_param[evt])

#define EN_TEST TRUE

#define RX_SHRESHOLD            4
#define TX_SHRESHOLD            4

static FSpim spim;
static FSpimConfig spim_config;

static int rx_fifo_overflow = 0;
static int tx_fifo_overflow = 0;
static int rx_fifo_underflow = 0;
static int tx_fifo_empty = 0;
static int rx_fifo_full = 0;

enum
{
    FSPIM_OPS_OK = 0,
    FSPIM_OPS_ALREADY_INIT,
    FSPIM_OPS_NOT_YET_INIT,
    FSPIM_OPS_INVALID_PARA,
    FSPIM_OPS_NOT_SUPPORT,
    FSPIM_OPS_INIT_FAILED,
    FSPIM_OPS_TEST_ABORT,
    FSPIM_OPS_TEST_FAILED,
    FSPIM_OPS_TRANS_TIMEOUT,
    FSPIM_OPS_TRANS_FAILED,
};

#if defined(CONFIG_D2000_TEST_BOARD) || defined(CONFIG_FT2004_DSK_BOARD)
#include "fgpio.h"
/* D2000/FT2000-4 使用GPIO引脚控制片选信号 */
static u32 cs_pin_id = FGPIO_ID(FGPIO_CTRL_1, FGPIO_PORT_A, FGPIO_PIN_5);
static FGpio gpio;

static void FSpimSetupCs(void)
{
    FGpioConfig input_cfg = *FGpioLookupConfig(cs_pin_id);
    (void)FGpioCfgInitialize(&gpio, &input_cfg);
    FGpioSetDirection(&gpio, FGPIO_DIR_OUTPUT);

    return;
}

static void FSpimCsOnOff(boolean on)
{
    if (on)
    {
        FGpioSetOutputValue(&gpio, FGPIO_PIN_LOW);
    }
    else
    {
        FGpioSetOutputValue(&gpio, FGPIO_PIN_HIGH);
    }
}
#else

/* E2000 使用FSpimSetChipSelection控制片选信号 */
static void FSpimSetupCs(void)
{
    return;
}

static void FSpimCsOnOff(boolean on)
{
    FSpimSetChipSelection(&spim, on);
}
#endif

static void FSpimTxFifoOverflowCallback(void *instance_p, void *param)
{
    FASSERT(instance_p);
    tx_fifo_overflow++;
    FSPIM_INFO("Spim tx fifo overflow!!!\n");
}

static void FSpimRxFifoUnderflowCallback(void *instance_p, void *param)
{
    FASSERT(instance_p);
    rx_fifo_underflow++;
    FSPIM_INFO("Spim rx fifo underflow!!!\n");
}

static void FSpimRxFifoOverflowCallback(void *instance_p, void *param)
{
    FASSERT(instance_p);
    rx_fifo_overflow++;
    FSPIM_INFO("Spim rx fifo overflow!!!\n");
}

void FSpimInterruptTriggerHandler(s32 vector, void *param)
{
    FASSERT(param);
    FSpim *instance_p = (FSpim *)param;
    uintptr base_addr = instance_p->config.base_addr;
    u32 intr_status = FSPIM_RIS_R_ALL_BITS & FSPIM_READ_REG32(base_addr, FSPIM_RIS_R_OFFSET);
    if (0 == intr_status)
    {
        return;
    }

    if (FSPIM_RIS_R_TXEIR & intr_status)
    {
        tx_fifo_empty++;
        FSpimMaskIrq(base_addr, FSPIM_IMR_TXEIS);
        FSPIM_INFO("Transfer fifo is empty.\r\n");
    }

    if (FSPIM_IMR_RXFIS & intr_status)
    {
        rx_fifo_full++;
        FSpimMaskIrq(base_addr, FSPIM_IMR_RXFIS);
        FSPIM_INFO("Rx fifo is full.\r\n");
    }

    if ((FSPIM_RIS_R_TXOIR | FSPIM_RIS_R_RXOIR | FSPIM_RIS_R_RXUIR) & intr_status) /* 发送FIFO溢出 */
    {
        if (FSPIM_RIS_R_TXOIR & intr_status)
        {
            FSpimMaskIrq(instance_p->config.base_addr, FSPIM_IMR_TXOIS);
            FSPIM_CALL_INTR_EVT_HANDLDER(instance_p, FSPIM_INTR_EVT_TX_OVERFLOW);
        }

        if (FSPIM_RIS_R_RXUIR & intr_status)
        {
            FSpimMaskIrq(instance_p->config.base_addr, FSPIM_IMR_RXUIS);
            FSPIM_CALL_INTR_EVT_HANDLDER(instance_p, FSPIM_INTR_EVT_RX_UNDERFLOW);
        }

        if (FSPIM_RIS_R_RXOIR & intr_status)
        {
            FSpimMaskIrq(instance_p->config.base_addr, FSPIM_IMR_RXOIS);
            FSPIM_CALL_INTR_EVT_HANDLDER(instance_p, FSPIM_INTR_EVT_RX_OVERFLOW);
        }

        return;
    }
}

static FError FSpimSetupInterrupt(FSpim *instance_p)
{
    FASSERT(instance_p);
    FSpimConfig *config_p = &instance_p->config;
    uintptr base_addr = config_p->base_addr;
    u32 cpu_id = 0;

    GetCpuId(&cpu_id);

    InterruptSetTargetCpus(config_p->irq_num, cpu_id);

    FSpimRegisterInterruptHandler(instance_p, FSPIM_INTR_EVT_TX_OVERFLOW, FSpimTxFifoOverflowCallback, NULL);
    FSpimRegisterInterruptHandler(instance_p, FSPIM_INTR_EVT_RX_UNDERFLOW, FSpimRxFifoUnderflowCallback, NULL);
    FSpimRegisterInterruptHandler(instance_p, FSPIM_INTR_EVT_RX_OVERFLOW, FSpimRxFifoOverflowCallback, NULL);

    InterruptSetPriority(config_p->irq_num, config_p->irq_prority);
    /* register intr callback */
    InterruptInstall(config_p->irq_num, FSpimInterruptTriggerHandler, instance_p, NULL);

    /* enable tx fifo overflow / rx overflow / rx full */
    FSpimMaskIrq(base_addr, FSPIM_IMR_ALL_BITS);

    /* enable irq */
    InterruptUmask(config_p->irq_num);

    return FSPIM_SUCCESS;
}

static FError FSpimSetupConfig(void)
{

    FSpim *spim_p = &spim;
    FError ret = FT_SUCCESS;

    FIOMuxInit();
    FIOPadSetSpimMux(FSPIM_TEST_ID);

    FSpimSetupCs();
    spim_config = *FSpimLookupConfig(FSPIM_TEST_ID);

    spim_config.en_test = EN_TEST;
    spim_config.slave_dev_id = FSPIM_SLAVE_DEV_0;
    spim_config.cpha = FSPIM_CPHA_2_EDGE;
    spim_config.cpol = FSPIM_CPOL_HIGH;
    spim_config.n_bytes = FSPIM_1_BYTE;
    spim_config.sclk_hz = FSPI_DEFAULT_SCLK;
    ret = FSpimCfgInitialize(spim_p, &spim_config);
    if (FSPIM_SUCCESS != ret)
    {
        FSPIM_ERROR("Spim init failed.\r\n");
        return FSPIM_OPS_INIT_FAILED;
    }
    return ret;
}

int FSpimIntrTriggerTest(void)
{
    FSpim *spim_p = &spim;
    u16 data = 0xAA;
    u32 rx_fifo_level;
    u32 tx_fifo_level;

    u32 rx_depth;
    int i = 0;
    u32 reg_val;

    rx_fifo_overflow = 0;
    tx_fifo_overflow = 0;
    rx_fifo_underflow = 0;
    tx_fifo_empty = 0;

    FSpimSetupConfig();
    uintptr base_addr = spim_p->config.base_addr;

    FSpimSetupInterrupt(spim_p);
    FSpimCsOnOff(TRUE);
    FSpimSetEnable(base_addr, FALSE);

    reg_val = FSpimGetCtrlR0(base_addr);
    FSpimSetCtrlR0(base_addr, reg_val);

    rx_depth = FSpimGetRxFifoDepth(base_addr);

    FSpimSetRxFifoThreshold(base_addr, RX_SHRESHOLD);
    FSpimSetTxFifoThreshold(base_addr, TX_SHRESHOLD);

    /*enable irq*/
    FSpimUmaskIrq(base_addr, FSPIM_IMR_ALL_BITS);

    /*使能spi，即刻触发发送fifo空中断*/
    FSpimSetEnable(base_addr, TRUE);

    tx_fifo_level = FSpimGetTxFifoLevel(base_addr);
    printf("tx_fifo_empty_test: tx_fifo_level = %d\r\n", tx_fifo_level);
    if(tx_fifo_empty == 0)
    {
        goto exit;
    }

    /*接收FIFO为空时去读数据，会触发接收下溢中断*/
    rx_fifo_level = FSpimGetRxFifoLevel(base_addr);
    printf("rx_fifo_underflow test: rx_fifo_level = %d\r\n", rx_fifo_level);
    FSpimReadData(base_addr);

    /*wait value rx_fifo_underflow update*/
    fsleep_microsec(100);
    if(rx_fifo_underflow == 0)
    {
        goto exit;
    }

    /*接收的值等于接收阈值+1时，触发接收队列满中断*/
    while (i <= RX_SHRESHOLD)
    {
        FSpimWriteData(base_addr, data);
        i++;
    }
    /*delay for data transfer finish*/
    fsleep_microsec(200);

    rx_fifo_level = FSpimGetRxFifoLevel(base_addr);
    printf("[rx fifo full test]: write data nums = %d, rx_fifo_level = %d, rx_fifo_full = %d, rx_fifo_overflow = %d\r\n",
           i, rx_fifo_level, rx_fifo_full, rx_fifo_overflow);

    if(rx_fifo_full == 0)
    {
        goto exit;
    }

    /*rx fifo overflow*/
    while (i < rx_depth)
    {
        FSpimWriteData(base_addr, data);
        i++;
    }

    /*delay for rx_fifo_overflow update*/
    fsleep_microsec(200);

    rx_fifo_level = FSpimGetRxFifoLevel(base_addr);
    printf("[rx fifo overflow test]: write data nums = %d, rx_fifo_level = %d, rx_fifo_overflow = %d\r\n",
           i, rx_fifo_level, rx_fifo_overflow);

    /*当rx_fifo中的有效数据超过队列深度时，触发接收上溢中断*/
    FSpimWriteData(base_addr, data);
    i++;

    /*delay for rx_fifo_overflow update*/
    fsleep_microsec(200);

    printf("[rx fifo overflow test]: write data nums = %d, rx_fifo_level = %d, rx_fifo_overflow = %d\r\n",
           i, rx_fifo_level, rx_fifo_overflow);

    if(rx_fifo_overflow == 0)
    {
        goto exit;
    }

    /*接收上溢的情况下，继续发送数据，数据可能会丢失*/
    while (i < 19)
    {
        FSpimWriteData(base_addr, data);
        i++;
    }
    tx_fifo_level = FSpimGetTxFifoLevel(base_addr);
    rx_fifo_level = FSpimGetRxFifoLevel(base_addr);

    /*delay for tx_fifo_overflow update*/
    fsleep_microsec(200);
    printf("[tx fifo overflow]: write data nums = %d, tx_fifo_level = %d, rx_fifo_level = %d, tx_fifo_overflow = %d\r\n",
           i, tx_fifo_level, rx_fifo_level, tx_fifo_overflow);
    
    if(tx_fifo_overflow == 0)
    {
        goto exit;
    }

    FSpimSetEnable(base_addr, FALSE);

    FSpimCsOnOff(FALSE);

    

exit:

    if (tx_fifo_empty && rx_fifo_full && tx_fifo_overflow && rx_fifo_overflow && rx_fifo_underflow)
    {
        printf("%s@%d: Spim intr trigger test [success].\r\n", __func__, __LINE__);
    }
    else
    {
        printf("%s@%d: Spim intr trigger test [failure].\r\n", __func__, __LINE__);
    }
    return FT_SUCCESS;
}

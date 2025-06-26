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
 * FilePath: spim_intr_loopback_mode_example.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2024-07-15 17:46:03
 * Description:  This file is for spim intr loopback mode example function implmentation
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhangyan   2023/4/12   first release
 * 2.0   liyilun    2024/7/15   simplify spim intr example
 */

/***************************** Include Files *********************************/
#include <stdio.h>
#include <string.h>

#include "ftypes.h"
#include "fdebug.h"
#include "fio_mux.h"
#include "fparameters.h"
#include "finterrupt.h"
#include "fprintk.h"
#include "fspim.h"
#include "fspim_hw.h"
#include "fsleep.h"
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
#warning "Please include sdkconfig.h"
#endif
#include "spim_intr_loopback_mode_example.h"

/************************** Constant Definitions *****************************/
#define RX_TX_LENGTH 32
#define FSPIM_DELAY_MS 1000 /*timer Delay in milli-seconds */
/**************************** Type Definitions *******************************/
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

/************************** Variable Definitions *****************************/

static FSpim spim;
static u8 tx_buff[RX_TX_LENGTH];
static u8 rx_buff[RX_TX_LENGTH];

static boolean rx_done = FALSE;

/***************** Macros (Inline Functions) Definitions *********************/
#define FSPIM_DEBUG_TAG "SPIM_TEST"
#define FSPIM_ERROR(format, ...) FT_DEBUG_PRINT_E(FSPIM_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSPIM_WARN(format, ...) FT_DEBUG_PRINT_W(FSPIM_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSPIM_INFO(format, ...) FT_DEBUG_PRINT_I(FSPIM_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSPIM_DEBUG(format, ...) FT_DEBUG_PRINT_D(FSPIM_DEBUG_TAG, format, ##__VA_ARGS__)

#if defined(CONFIG_E2000D_DEMO_BOARD) || defined(CONFIG_E2000Q_DEMO_BOARD)
#define FSPIM_TEST_ID 2 /*default spim test id*/

#else
#define FSPIM_TEST_ID 0 /*default spim test id*/
#endif

/*test mode*/
#define EN_TEST             TRUE
/************************** Function Prototypes ******************************/

/************************** Function *****************************************/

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

static FError FSpimSetupConfig(void)
{

    FSpim *spim_p = &spim;
    FError ret = FT_SUCCESS;
    FSpimConfig spim_config;
    FIOMuxInit();
    FIOPadSetSpimMux(FSPIM_TEST_ID);

    FSpimSetupCs();
    spim_config = *FSpimLookupConfig(FSPIM_TEST_ID);

    spim_config.en_test = EN_TEST;
    spim_config.slave_dev_id = FSPIM_SLAVE_DEV_0;
    spim_config.cpha = FSPIM_CPHA_2_EDGE;
    spim_config.cpol = FSPIM_CPOL_LOW;
    spim_config.n_bytes = FSPIM_1_BYTE;
    spim_config.sclk_hz = FSPI_DEFAULT_SCLK;
    spim_config.trans_way = TRANS_WAY_POLL;
    ret = FSpimCfgInitialize(spim_p, &spim_config);
    if (FSPIM_SUCCESS != ret)
    {
        FSPIM_ERROR("Spim init failed.\r\n");
        return FSPIM_OPS_INIT_FAILED;
    }
    return ret;
}

static int FSpimClearConfig(FSpim *spim_p)
{
    /*interrupt deinit*/
    InterruptMask(spim_p->config.irq_num);
    /*spim deinit*/
    FSpimDeInitialize(spim_p);
    /*deinit iopad*/
    FIOMuxDeInit();
#if defined(CONFIG_D2000_TEST_BOARD) || defined(CONFIG_FT2004_DSK_BOARD)
    if (FT_COMPONENT_IS_READY == gpio.is_ready)
    {
        FGpioDeInitialize(&gpio);
    }
#endif
    return FSPIM_OPS_OK;
}

static void InitRxTxBuff(void)
{
    int i = 0;
    for (i = 0; i < RX_TX_LENGTH; i++)
    {
        tx_buff[i] = i + 1;
        rx_buff[i] = 0;
    }
}

static FError compare_tx_rx(void)
{
    int i = 0;
    for (i = 0; i < RX_TX_LENGTH; i++)
    {
        if (rx_buff[i] != tx_buff[i])
        {
            FSPIM_ERROR("Spim tranfer data error.");
            return FSPIM_OPS_TRANS_FAILED;
        }
    }
    return FSPIM_OPS_OK;
}

static void print_buff(void)
{
    int i = 0;
    printf("tx_buff:\r\n");
    for (i = 0; i < RX_TX_LENGTH; i++)
    {
        f_printk("%d\t", tx_buff[i]);
    }
    printf("\nrx_buff:\r\n");
    for (i = 0; i < RX_TX_LENGTH; i++)
    {
        f_printk("%d\t", rx_buff[i]);
    }
    printf("\r\n");
}

static int FSpimIntrWaitRxDone(int timeout)
{
    while (TRUE != rx_done)
    {
        fsleep_microsec(2);

        if (0 >= --timeout)
        {
            break;
        }
    }

    if (0 >= timeout)
    {
        FSPIM_ERROR("Wait for rx timeout");
        return FSPIM_OPS_TRANS_TIMEOUT;
    }
    return FSPIM_OPS_OK;
}

static void FSpimSendRxDoneEvent(void *instance_p, void *param)
{
    FASSERT(instance_p && param);
    boolean *done_flag = (boolean *)param;

    FSPIM_DEBUG("Spim send Rx done !!!\n");

    *done_flag = TRUE;

    return;
}

static void FSpimTxFifoOverflowCallback(void *instance_p, void *param)
{
    FASSERT(instance_p);
    FSPIM_WARN("Spim tx fifo overflow!!!\n");
}

static void FSpimRxFifoUnderflowCallback(void *instance_p, void *param)
{
    FASSERT(instance_p);
    FSPIM_WARN("Spim rx fifo underflow!!!\n");
}

static void FSpimRxFifoOverflowCallback(void *instance_p, void *param)
{
    FASSERT(instance_p);
    FSPIM_WARN("Spim rx fifo overflow!!!\n");
}

static FError FSpimSetupInterrupt(FSpim *instance_p)
{
    FASSERT(instance_p);
    FSpimConfig *config_p = &instance_p->config;
    uintptr base_addr = config_p->base_addr;
    u32 cpu_id = 0;

    GetCpuId(&cpu_id);

    InterruptSetTargetCpus(config_p->irq_num, cpu_id);

    rx_done = FALSE;
    FSpimRegisterInterruptHandler(instance_p, FSPIM_INTR_EVT_RX_DONE, FSpimSendRxDoneEvent, &rx_done);
    FSpimRegisterInterruptHandler(instance_p, FSPIM_INTR_EVT_TX_OVERFLOW, FSpimTxFifoOverflowCallback, NULL);
    FSpimRegisterInterruptHandler(instance_p, FSPIM_INTR_EVT_RX_UNDERFLOW, FSpimRxFifoUnderflowCallback, NULL);
    FSpimRegisterInterruptHandler(instance_p, FSPIM_INTR_EVT_RX_OVERFLOW, FSpimRxFifoOverflowCallback, NULL);

    InterruptSetPriority(config_p->irq_num, config_p->irq_prority);
    /* register intr callback */
    InterruptInstall(config_p->irq_num, FSpimInterruptHandler, instance_p, NULL);

    /* enable tx fifo overflow / rx overflow / rx full */
    FSpimMaskIrq(base_addr, FSPIM_IMR_ALL_BITS);

    /* enable irq */
    InterruptUmask(config_p->irq_num);

    return FSPIM_SUCCESS;
}

int FSpimIntrLoopbackExample(void)
{
    FError ret = FT_SUCCESS;
    FSpim *spim_p = &spim;
    /*spim init and configure mode*/
    ret = FSpimSetupConfig();
    if (ret != FT_SUCCESS)
    {
        FSPIM_ERROR("Spim init failed!!!\r\n");
        goto exit;
    }
    ret = FSpimSetupInterrupt(spim_p);
    /*spim interrupt init and loopback mode test*/
    InitRxTxBuff();
    printf("Before intr transfer:\r\n");
    print_buff();
    FSpimCsOnOff(TRUE);
    FSpimTransferByInterrupt(spim_p, tx_buff, rx_buff, RX_TX_LENGTH);
    if (FSPIM_OPS_OK != FSpimIntrWaitRxDone(FSPIM_DELAY_MS))
    {
        FSPIM_DEBUG("Wait for rx timeout !!!");
        ret = FSPIM_OPS_TRANS_TIMEOUT;
        goto exit;
    }
    FSpimCsOnOff(FALSE);
    printf("After poll transfer.\r\n");
    print_buff();
    ret = compare_tx_rx();
    if(ret != FSPIM_OPS_OK)
    {
        goto exit;
    }

exit:
    /*clear spim config*/
    FSpimClearConfig(spim_p);

    if (ret == FT_SUCCESS)
    {
        printf("%s@%d: Spim intr loopback mode example [success].\r\n", __func__, __LINE__);
        return 0;
    }
    else
    {
        printf("%s@%d: Spim intr loopback mode example [failure].\r\n", __func__, __LINE__);
        return 1;
    }
}

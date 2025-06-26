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
 * FilePath: spim_pressure_test.c
 * Date: 2024-07-03 14:53:42
 * LastEditTime: 2024-07-12 17:46:03
 * Description:  This file is for spim pressure test function implmentation.
 *
 * Modify History:
 *  Ver      Who          Date         Changes
 * -----    ------      --------    --------------------------------------
 *  1.0     liyilun    2024/7/3     add spim pressure test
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
#include "fgeneric_timer.h"

#define RX_TX_LENGTH_MAX 1024 /* 1KB */
#define SYS_TICKRATE_HZ 100
#define TEST_SPI_CLK_HZ (FSPI_CLK_FREQ_HZ / 2) /* 测试使用频率 */

#ifdef CONFIG_ENABLE_FDDMA
#include "fparameters_comm.h"
#include "fddma.h"
#include "fddma_hw.h"

#define DDMA_CONTROLLER_ID FDDMA0_ID
#define TX_CHAN_ID 0
#define RX_CHAN_ID 1

static u32 dma_rx_buff[RX_TX_LENGTH_MAX] __attribute__((aligned(FDDMA_DDR_ADDR_ALIGMENT)));
static u32 dma_tx_buff[RX_TX_LENGTH_MAX] __attribute__((aligned(FDDMA_DDR_ADDR_ALIGMENT)));

static FDdma ddma_instance;
static FDdmaConfig ddma_config;
static FDdmaChanConfig tx_chan_config;
static FDdmaChanConfig rx_chan_config;

static volatile boolean rx_dma_done = FALSE;
static volatile boolean tx_dma_done = FALSE;
#endif

#if defined(CONFIG_E2000D_DEMO_BOARD) || defined(CONFIG_E2000Q_DEMO_BOARD)
#define FSPIM_TEST_ID 2 /*default spim test id*/

#ifdef CONFIG_ENABLE_FDDMA
#define TX_SLAVE_ID FDDMA0_SPIM2_TX_SLAVE_ID
#define RX_SLAVE_ID FDDMA0_SPIM2_RX_SLAVE_ID
#endif
#else
#define FSPIM_TEST_ID 0 /*default spim test id*/

#ifdef CONFIG_ENABLE_FDDMA
#define TX_SLAVE_ID FDDMA0_SPIM0_TX_SLAVE_ID
#define RX_SLAVE_ID FDDMA0_SPIM0_RX_SLAVE_ID
#endif

#endif

#define EN_TEST TRUE

#define FSPIM_DELAY_MS 100000 /*timer Delay in milli-seconds */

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

#define FSPIM_DEBUG_TAG "SPIM_TEST"
#define FSPIM_ERROR(format, ...) FT_DEBUG_PRINT_E(FSPIM_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSPIM_WARN(format, ...) FT_DEBUG_PRINT_W(FSPIM_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSPIM_INFO(format, ...) FT_DEBUG_PRINT_I(FSPIM_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSPIM_DEBUG(format, ...) FT_DEBUG_PRINT_D(FSPIM_DEBUG_TAG, format, ##__VA_ARGS__)

static FSpim spim;
static FSpimConfig spim_config;
static boolean rx_done = FALSE;

static u8 tx_buff[RX_TX_LENGTH_MAX] = {0};
static u8 rx_buff[RX_TX_LENGTH_MAX] = {0};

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

static void InitRxTxBuff(u32 trans_size)
{
    for (int i = 0; i < trans_size; i++)
    {
        tx_buff[i] = i;
        rx_buff[i] = 0;
    }
}

static int compare_tx_rx(u32 trans_size)
{
    for (int i = 0; i < trans_size; i++)
    {
        __asm__ volatile("dsb sy" ::: "memory");
        __asm__ volatile("isb sy" ::: "memory");
        if (tx_buff[i] != rx_buff[i])
            return (i == 0) ? 1 : i;
    }
    return FT_SUCCESS;
}

static void SetupSystick(void)
{
    GenericTimerStop(GENERIC_TIMER_ID0);
    GenericTimerSetTimerValue(GENERIC_TIMER_ID0, GenericTimerFrequecy() / SYS_TICKRATE_HZ);
    GenericTimerStart(GENERIC_TIMER_ID0);
}

static inline u64 FSpimGetTick(void)
{
    return GenericTimerRead(GENERIC_TIMER_ID0);
}

static inline u32 FSpimTickCastSeconds(u64 tick)
{
    return (u32)(tick / (u64)GenericTimerFrequecy());
}

static inline u32 FSpimTickCastMilliSec(u64 tick)
{
    return (u32)(tick % (u64)GenericTimerFrequecy() / (((u64)GenericTimerFrequecy() * 1 + 999) / 1000));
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

#ifdef CONFIG_ENABLE_FDDMA

/* dma要求传输数据为4B的倍数；
 * spi使用dma传输时仅有低四位有效，因此初始化传输数据时，不要超过0xff，
 * 否则高位数据会被丢弃，导致获取到错误的数据。
 */
static void InitDmaRxTxBuff(u32 trans_size)
{
    for (int i = 0; i < trans_size; i++)
    {
        dma_tx_buff[i] = i % 255;
        dma_rx_buff[i] = 0;
    }
}

static int compare_dma_tx_rx(u32 trans_size)
{
    for (int i = 0; i < trans_size; i++)
    {
        __asm__ volatile("dsb sy" ::: "memory");
        __asm__ volatile("isb sy" ::: "memory");
        if (dma_tx_buff[i] != dma_rx_buff[i])
            return (i == 0) ? 1 : i;
    }
    return FT_SUCCESS;
}

static void FDdmaSpimTxDMADone()
{
    tx_dma_done = TRUE;
    return;
}

static void FDdmaSpimRxDMADone()
{
    rx_dma_done = TRUE;
    return;
}

static FError FDdmaCtrlInit(void)
{
    /* controller init */
    FError ret = FT_SUCCESS;
    ddma_config = *FDdmaLookupConfig(DDMA_CONTROLLER_ID);
    ret = FDdmaCfgInitialize(&ddma_instance, &ddma_config);
    if (FDDMA_SUCCESS != ret)
    {
        FSPIM_ERROR("Ddma-%d init error: configuration failed.", DDMA_CONTROLLER_ID);
        return ret;
    }

    /* irq set */
    FDdmaRegisterChanEvtHandler(&ddma_instance, TX_CHAN_ID, FDDMA_CHAN_EVT_REQ_DONE, FDdmaSpimTxDMADone, NULL);
    FDdmaRegisterChanEvtHandler(&ddma_instance, RX_CHAN_ID, FDDMA_CHAN_EVT_REQ_DONE, FDdmaSpimRxDMADone, NULL);

    u32 cpu_id = 0;
    GetCpuId(&cpu_id);
    InterruptSetTargetCpus(ddma_instance.config.irq_num, cpu_id);
    InterruptSetPriority(ddma_instance.config.irq_num, ddma_instance.config.irq_prority);
    InterruptInstall(ddma_instance.config.irq_num, FDdmaIrqHandler, &ddma_instance, NULL); /* register intr callback */

    return ret;
}

static FError FDdmaDeinit(void)
{
    FError ret;
    InterruptMask(ddma_instance.config.irq_num);

    FDdmaStop(&ddma_instance);

    ret = FDdmaChanDeactive(&ddma_instance, TX_CHAN_ID);
    ret = FDdmaChanDeconfigure(&ddma_instance, TX_CHAN_ID);
    if (FDDMA_SUCCESS != ret)
    {
        FSPIM_ERROR("TX channel revoke failed: 0x%x", ret);
        return FDDMA_ERR_IS_USED;
    }

    ret = FDdmaChanDeactive(&ddma_instance, RX_CHAN_ID);
    ret = FDdmaChanDeconfigure(&ddma_instance, RX_CHAN_ID);
    if (FDDMA_SUCCESS != ret)
    {
        FSPIM_ERROR("RX channel revoke failed: 0x%x", ret);
        return FDDMA_ERR_IS_USED;
    }

    FDdmaDeInitialize(&ddma_instance);

    return FT_SUCCESS;
}

static FError FDdmaChanReset(FSpim *spim_p, u32 trans_size)
{
    /* irq flag reset */
    FError ret = FT_SUCCESS;
    tx_dma_done = FALSE;
    rx_dma_done = FALSE;

    /* disable DDMA irq in gic */
    InterruptMask(ddma_instance.config.irq_num);

    FDdmaStop(&ddma_instance);

    /* tx and rx channel deconfigure */
    ret = FDdmaChanDeactive(&ddma_instance, TX_CHAN_ID);
    ret = FDdmaChanDeconfigure(&ddma_instance, TX_CHAN_ID);
    if (ret)
    {
        FSPIM_ERROR("TX channel FDdmaChanDeconfigure failed: 0x%x", ret);
        return FDDMA_ERR_IS_USED;
    }

    ret = FDdmaChanDeactive(&ddma_instance, RX_CHAN_ID);
    ret = FDdmaChanDeconfigure(&ddma_instance, RX_CHAN_ID);
    if (ret)
    {
        FSPIM_ERROR("RX channel FDdmaChanDeconfigure failed: 0x%x", ret);
        return FDDMA_ERR_IS_USED;
    }

    /* tx channel reset */
    tx_chan_config.slave_id = TX_SLAVE_ID;
    tx_chan_config.ddr_addr = (uintptr)dma_tx_buff;
    tx_chan_config.dev_addr = spim_p->config.base_addr + FSPIM_DR_OFFSET;
    tx_chan_config.req_mode = FDDMA_CHAN_REQ_TX;
    tx_chan_config.timeout = 0xffff;
    tx_chan_config.trans_len = trans_size * 4;

    ret = FDdmaChanConfigure(&ddma_instance, TX_CHAN_ID, &tx_chan_config);
    if (FDDMA_SUCCESS != ret)
    {
        FSPIM_ERROR("Ddma init error: tx FDdmaChanConfigure failed: 0x%x.", ret);
        return ret;
    }

    /* rx channel reset */
    rx_chan_config.slave_id = RX_SLAVE_ID;
    rx_chan_config.ddr_addr = (uintptr)dma_rx_buff;
    rx_chan_config.dev_addr = spim_p->config.base_addr + FSPIM_DR_OFFSET;
    rx_chan_config.req_mode = FDDMA_CHAN_REQ_RX;
    rx_chan_config.timeout = 0xffff;
    rx_chan_config.trans_len = trans_size * 4;

    ret = FDdmaChanConfigure(&ddma_instance, RX_CHAN_ID, &rx_chan_config);
    if (FDDMA_SUCCESS != ret)
    {
        FSPIM_ERROR("Ddma init error: rx FDdmaChanConfigure failed: 0x%x.", ret);
        return ret;
    }

    InterruptUmask(ddma_instance.config.irq_num); /* enable DDMA irq */

    if (FDdmaIsChanRunning(ddma_instance.config.base_addr, TX_CHAN_ID) ||
        FDdmaIsChanRunning(ddma_instance.config.base_addr, RX_CHAN_ID))
    {
        FSPIM_ERROR("RX or TX channel is already running!");
        return FDDMA_ERR_IS_USED;
    }

    /* enable tx and rx channel and ready for use */
    FDdmaChanActive(&ddma_instance, TX_CHAN_ID);
    FDdmaChanActive(&ddma_instance, RX_CHAN_ID);

    return ret;
}

#endif

static FError FSpimSetupConfig(FSpimTransWay trans_way)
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
    spim_config.cpol = FSPIM_CPOL_LOW;
    spim_config.n_bytes = FSPIM_1_BYTE;
    spim_config.sclk_hz = TEST_SPI_CLK_HZ;
    spim_config.trans_way = trans_way;
    ret = FSpimCfgInitialize(spim_p, &spim_config);
    if (FSPIM_SUCCESS != ret)
    {
        FSPIM_ERROR("Spim init failed.\r\n");
        return FSPIM_OPS_INIT_FAILED;
    }
    return ret;
}

static void printProgressBar(int progress, int total)
{
    const int barWidth = 70;
    int position = barWidth * progress / total;
    printf("[");
    for (int i = 0; i < barWidth; i++)
    {
        if (i < position)
            printf("=");
        else if (i == position)
            printf(">");
        else
            printf(" ");
    }
    printf("] %d%%\r", (100 * progress / total));
    fflush(stdout);
}

int FSpimPressureTest(void)
{

    FError ret = 0;

    FSpim *spim_instance = &spim;
    u32 trans_size = RX_TX_LENGTH_MAX;

    u32 total_times = 50;
    int current_times = 0;
    int poll_success_flag = 0;
    int intr_success_flag = 0;
    int ddma_success_flag = 1;

    u64 total_ticks_poll = 0;
    u64 total_ticks_intr = 0;
    u64 start_ticks = 0;

    FSpimClearConfig(spim_instance);

    /* POLL 模式下的持续压力测试，总共执行total_times次 */
    FSpimSetupConfig(TRANS_WAY_POLL);

    SetupSystick();

    printf("Spim pressure test start (poll).\r\n");

    FSpimCsOnOff(TRUE);
    trans_size = RX_TX_LENGTH_MAX;

    while (current_times < total_times)
    {
        InitRxTxBuff(trans_size);
        start_ticks = FSpimGetTick();
        ret += FSpimTransferPollFifo(spim_instance, tx_buff, rx_buff, trans_size);
        total_ticks_poll += FSpimGetTick() - start_ticks;
        ret += compare_tx_rx(trans_size);
        current_times++;
        if (current_times % 10 == 0)
        {
            printProgressBar(current_times, total_times);
        }
    }
    FSpimCsOnOff(FALSE);
    FSpimClearConfig(spim_instance);
    if (ret != FT_SUCCESS)
    {
        printf("%s@%d: Spim (poll) pressure test [failure].\r\n", __func__, __LINE__);
    }
    else
    {
        poll_success_flag++;
        printf("Poll mode: spend time: %d.%03ds for transfering %d times. every time transfer %d bytes.\r\n",
               FSpimTickCastSeconds(total_ticks_poll),
               FSpimTickCastMilliSec(total_ticks_poll),
               total_times,
               trans_size);
    }

    /* 中断模式下的持续压力测试，总共执行total_times次 */
    current_times = 0;

    ret = 0;

    FSpimSetupConfig(TRANS_WAY_INTERRUPT);

    printf("Spim pressure test start (interrupt).\r\n");

    FSpimCsOnOff(TRUE);

    while (current_times < total_times)
    {
        FSpimSetupInterrupt(spim_instance);

        InitRxTxBuff(trans_size);

        start_ticks = FSpimGetTick();

        ret += FSpimTransferByInterrupt(spim_instance, tx_buff, rx_buff, trans_size);

        if (FSPIM_OPS_OK != FSpimIntrWaitRxDone(FSPIM_DELAY_MS))
        {
            FSPIM_DEBUG("Wait for rx timeout !!!");
            ret = FSPIM_OPS_TRANS_TIMEOUT;
            goto exit;
        }

        total_ticks_intr += FSpimGetTick() - start_ticks;

        ret += compare_tx_rx(trans_size);

        current_times++;
        if (current_times % 10 == 0)
        {
            printProgressBar(current_times, total_times);
        }
    }
exit:
    if (ret != FT_SUCCESS)
    {
        printf("%s@%d: Spim (interrupt mode) pressure test [failure].\r\n", __func__, __LINE__);
    }
    else
    {
        intr_success_flag++;

        printf("Interrupt mode: spend time: %d.%03ds for transfering %d times. every time transfer %d bytes.\r\n",
               FSpimTickCastSeconds(total_ticks_intr),
               FSpimTickCastMilliSec(total_ticks_intr),
               total_times,
               trans_size);
    }
    FSpimCsOnOff(FALSE);
    FSpimClearConfig(spim_instance);

#ifdef CONFIG_ENABLE_FDDMA
    u64 total_ticks_ddma = 0;
    ddma_success_flag = 0;
    u32 timeout = 100000;
    /* DDMA 模式下的持续压力测试，总共执行total_times次 */
    current_times = 0;
    ret = 0;

    FSpimSetupConfig(TRANS_WAY_DDMA);

    FDdmaCtrlInit();

    printf("Spim pressure test [start] (ddma).\r\n");

    FSpimCsOnOff(TRUE);
    while (current_times < total_times)
    {
        InitDmaRxTxBuff(trans_size);
        FDdmaChanReset(spim_instance, trans_size);
        start_ticks = FSpimGetTick();
        ret += FSpimTransferDMA(spim_instance);
        FDdmaStart(&ddma_instance);

        while (FALSE == tx_dma_done)
        {
            if (--timeout <= 0)
            {
                break;
            }

            fsleep_millisec(1);
        }

        if (0 >= timeout)
        {
            FSPIM_ERROR("Wait DDMA TX end timeout %d!", timeout);
        }

        timeout = 100000;

        while (FALSE == rx_dma_done)
        {
            if (--timeout <= 0)
            {
                break;
            }
            fsleep_millisec(1);
        }

        if (0 >= timeout)
        {
            FSPIM_ERROR("Wait DDMA RX end timeout %d!", timeout);
        }

        total_ticks_ddma += FSpimGetTick() - start_ticks;
        ret += compare_dma_tx_rx(trans_size);

        current_times++;
        if (current_times % 10 == 0)
        {
            printProgressBar(current_times, total_times);
        }
    }

    FSpimCsOnOff(FALSE);
    FDdmaDeinit();

    FSpimClearConfig(spim_instance);

    if (ret != FT_SUCCESS)
    {
        printf("%s@%d: Spim (ddma mode) pressure test [failure].\r\n", __func__, __LINE__);
    }
    else
    {
        ddma_success_flag++;
        printf("Ddma mode: spend time: %d.%03ds for transfering %d times. every time transfer %d bytes.\r\n",
               FSpimTickCastSeconds(total_ticks_ddma),
               FSpimTickCastMilliSec(total_ticks_ddma),
               total_times,
               trans_size);
    }
#endif

    if (poll_success_flag && intr_success_flag && ddma_success_flag)
    {
        printf("%s@%d: Spim pressure test [success].\r\n", __func__, __LINE__);
    }
    else
    {
        printf("%s@%d: Spim pressure test [failure].\r\n", __func__, __LINE__);
    }
    return FT_SUCCESS;
}

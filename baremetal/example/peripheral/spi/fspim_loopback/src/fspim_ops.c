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
 * FilePath: fspim_ops.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 08:24:47
 * Description:  This file is for providing functions used in cmd_fspim.c file.
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0  zhugengyu   2022/4/15    first commit
 * 1.1  zhugengyu   2022/5/17    add spi lookback example
 */

/***************************** Include Files *********************************/
#include <stdio.h>
#include <string.h>

#include "fdebug.h"
#include "fsleep.h"
#include "finterrupt.h"
#include "fparameters.h"
#include "sdkconfig.h"
#include "fcpu_info.h"

#include "fpinctrl.h"
#include "fspim_hw.h" /* include low-level header file for internal probe */
#include "fspim_ops.h"
#if defined(FSPIM_VERSION_1)
    #include "fgpio.h"
#endif
/************************** Constant Definitions *****************************/
#define FSPIM_TX_RX_LENGTH      256
#define FSPIM_DELAY_MS          100 /* Timer Delay in milli-seconds */

/**************************** Type Definitions *******************************/
typedef int (*FSpimOpsTxRx)(u8 *tx_buf, fsize_t tx_len, u8 *rx_buf, fsize_t rx_len);

/************************** Variable Definitions *****************************/
static u8 tx_data[FSPIM_TX_RX_LENGTH] = {0}; /* SPI tx buffer */
static u8 rx_data[FSPIM_TX_RX_LENGTH] = {0}; /* SPI rx buffer */
static FSpimConfig spim_config;
static FSpim spim;
static boolean rx_done = FALSE;
static boolean is_ready = FALSE;

/***************** Macros (Inline Functions) Definitions *********************/
#define FSPIM_DEBUG_TAG "SPIM-LB"
#define FSPIM_ERROR(format, ...)   FT_DEBUG_PRINT_E(FSPIM_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSPIM_WARN(format, ...)    FT_DEBUG_PRINT_W(FSPIM_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSPIM_INFO(format, ...)    FT_DEBUG_PRINT_I(FSPIM_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSPIM_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FSPIM_DEBUG_TAG, format, ##__VA_ARGS__)

/************************** Function Prototypes ******************************/
FSpim *FSpimOpsGetInstance(void)
{
    return &spim;
}

#if defined(FSPIM_VERSION_1)
/* D2000/FT2000-4 使用GPIO引脚控制片选信号 */
static FGpioPinId cs_pin_id =
{
    .ctrl = FGPIO1_ID,
    .port = FGPIO_PORT_A,
    .pin = FGPIO_PIN_5
};

static FGpio gpio;
static FGpioPin cs_pin;

static void FSpimSetupCs(void)
{
    FGpioConfig input_cfg = *FGpioLookupConfig(cs_pin_id.ctrl);

    FPinSetFunc(FIOCTRL_SPI0_CSN0_PAD, FPIN_FUNC1); /* work as gpio */
    (void)FGpioCfgInitialize(&gpio, &input_cfg);
    (void)FGpioPinInitialize(&gpio, &cs_pin, cs_pin_id);
    FGpioSetDirection(&cs_pin, FGPIO_DIR_OUTPUT);

    return;
}

static void FSpimCsOnOff(boolean on)
{
    if (on)
    {
        FGpioSetOutputValue(&cs_pin, FGPIO_PIN_LOW);
    }
    else
    {
        FGpioSetOutputValue(&cs_pin, FGPIO_PIN_HIGH);
    }
}

#elif defined(FSPIM_VERSION_2)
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


static int FSpimWaitRxDone(int timeout)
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

static int FSpimTxRxInterrupt(u8 *tx_buf, fsize_t tx_len, u8 *rx_buf, fsize_t rx_len)
{
    FASSERT_MSG((tx_len == rx_len), "tx_len != rx_len");
    int ret = FSPIM_OPS_OK;
    FSpim *spim_p = &spim;
    FError err = FSPIM_SUCCESS;

    FSpimCsOnOff(TRUE);

    rx_done = FALSE;
    err = FSpimTransferByInterrupt(spim_p, tx_buf, rx_buf, tx_len);
    if (FSPIM_SUCCESS != err)
    {
        ret = FSPIM_OPS_TRANS_FAILED;
    }

    if (FSPIM_OPS_OK != FSpimWaitRxDone(100))
    {
        FSPIM_DEBUG("Wait for rx timeout !!!");
        ret = FSPIM_OPS_TRANS_TIMEOUT;
    }

    FSpimCsOnOff(FALSE);
    return ret;
}

static FError FSpimSetupInterrupt(FSpim *instance_p)
{
    FASSERT(instance_p);
    FSpimConfig *config_p = &instance_p->config;
    uintptr base_addr = config_p->base_addr;
    u32 evt;
    u32 mask;
    u32 cpu_id = 0;

    GetCpuId(&cpu_id);
    FSPIM_INFO("cpu id is cpu_id %d", cpu_id);
    InterruptSetTargetCpus(config_p->irq_num, cpu_id);

    InterruptSetPriority(config_p->irq_num, config_p->irq_prority);

    /* register intr callback */
    InterruptInstall(config_p->irq_num,
                     FSpimInterruptHandler,
                     instance_p,
                     NULL);

    /* enable tx fifo overflow / rx overflow / rx full */
    FSpimMaskIrq(base_addr, FSPIM_IMR_ALL_BITS);

    /* enable irq */
    InterruptUmask(config_p->irq_num);

    return FSPIM_SUCCESS;
}

static void FSpimSendRxDoneEvent(void *instance_p, void *param)
{
    FASSERT(instance_p && param);
    FSpim *spim_p = (FSpim *)instance_p;
    boolean *done_flag = (boolean *)param;

    *done_flag = TRUE;
    return;
}

static int FSpimTxRxPollFifo(u8 *tx_buf, fsize_t tx_len, u8 *rx_buf, fsize_t rx_len)
{
    FASSERT_MSG((tx_len == rx_len), "tx_len != rx_len");
    FSpim *spim_p = &spim;
    FError err = FSPIM_SUCCESS;
    int ret = FSPIM_OPS_OK;

    FSpimCsOnOff(TRUE);

    err = FSpimTransferPollFifo(spim_p, tx_buf, rx_buf, tx_len);
    if (FSPIM_SUCCESS != err)
    {
        ret = FSPIM_OPS_TRANS_FAILED;
    }

    FSpimCsOnOff(FALSE);
    return ret;
}

int FSpimOpsInit(u32 spi_id, boolean test_mode, boolean en_dma, boolean bit_16)
{
    if (TRUE == is_ready)
    {
        return FSPIM_OPS_ALREADY_INIT;
    }

    if (spi_id >= FSPI_NUM)
    {
        return FSPIM_OPS_INVALID_PARA;
    }

    FError ret = FSPIM_SUCCESS;
    FSpim *spim_p = &spim;

#if defined(CONFIG_TARGET_E2000)
    FIOPadSetSpimMux(spi_id);
#endif

    spim_config = *FSpimLookupConfig(spi_id);
    spim_config.slave_dev_id = FSPIM_SLAVE_DEV_0;
    spim_config.cpha = FSPIM_CPHA_2_EDGE;
    spim_config.cpol = FSPIM_CPOL_LOW;
    spim_config.n_bytes = bit_16 ? FSPIM_2_BYTE : FSPIM_1_BYTE;
    spim_config.en_test = test_mode;
    spim_config.en_dma = en_dma;

    ret = FSpimCfgInitialize(spim_p, &spim_config);
    if (FSPIM_SUCCESS != ret)
    {
        return FSPIM_OPS_INIT_FAILED;
    }

    FSpimSetupCs();

    FSPIM_INFO("Initialization of spi-%d was successful !!!", spi_id);
    is_ready = TRUE;
    return FSPIM_OPS_OK;
}

int FSpimOpsDeInit(void)
{
    FSpim *spim_p = &spim;
    FError ret = FSPIM_SUCCESS;

    FSpimDeInitialize(spim_p);
    is_ready = FALSE;
    return FSPIM_OPS_OK;
}

int FSpimLoopBack(u32 bytes, FSpimOpsLoopBackType type)
{
    u32 loop;
    static const FSpimOpsTxRx handlers[] =
    {
        [FSPIM_OPS_LOOPBACK_POLL_FIFO] = FSpimTxRxPollFifo,
        [FSPIM_OPS_LOOPBACK_INTERRUPT] = FSpimTxRxInterrupt
    };
    static const char *test_types[] =
    {
        "poll-fifo", "interrupt"
    };
    FSpimOpsTxRx tx_rx_handler = handlers[type];
    FError err = FSPIM_SUCCESS;
    FSpim *spim_p = &spim;

    if (FALSE == is_ready)
    {
        FSPIM_ERROR("spi is not initialized");
        return FSPIM_OPS_NOT_YET_INIT;
    }

    if (FSPIM_TX_RX_LENGTH < bytes)
    {
        FSPIM_ERROR("transfer buffer is %d bytes < %d as demand", FSPIM_TX_RX_LENGTH, bytes);
        return FSPIM_OPS_TEST_ABORT;
    }

    if (FSPIM_OPS_LOOPBACK_INTERRUPT == type)
    {
        err = FSpimSetupInterrupt(spim_p);
        if (FSPIM_SUCCESS != err)
        {
            return FSPIM_OPS_INIT_FAILED;
        }

        FSpimRegisterIntrruptHandler(spim_p, FSPIM_INTR_EVT_RX_DONE, FSpimSendRxDoneEvent, &rx_done);
    }

    for (loop = 0; loop < bytes; loop++)
    {
        tx_data[loop] = (u8)loop;
        rx_data[loop] = 0;
    }

    if (FSPIM_OPS_OK != tx_rx_handler(tx_data, bytes, rx_data, bytes))
    {
        return FSPIM_OPS_TEST_ABORT;
    }

    /* Validate that we got all transmitted bytes back in the exact order */
    for (loop = 0; loop < bytes; loop++)
    {
        if (tx_data[loop] != rx_data[loop])
        {
            FSPIM_ERROR("loopback test failed: %d != %d", tx_data[loop], rx_data[loop]);
            return FSPIM_OPS_TEST_FAILED;
        }
    }

    printf("%s test with %d-round success !!!\r\n", test_types[type], bytes);
    return FSPIM_OPS_OK;
}
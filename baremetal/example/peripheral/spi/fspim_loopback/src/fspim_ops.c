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
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

/***************************** Include Files *********************************/
#include <stdio.h>
#include <string.h>

#include "ft_debug.h"
#include "fsleep.h"
#include "interrupt.h"
#include "parameters.h"
#include "sdkconfig.h"

#include "fpinctrl.h"
#include "fgpio.h"
#include "fspim_hw.h" /* include low-level header file for internal probe */

#include "fspim_ops.h"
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
static FGpio gpio;
static boolean rx_done = FALSE;
static FGpioPinIndex cs_pin =
{
    .port = FGPIO_PORT_A,
    .pin = FGPIO_PIN_5
}; /* gpio1_porta_5 */
static boolean is_ready = FALSE;

/***************** Macros (Inline Functions) Definitions *********************/
#define FSPIM_DEBUG_TAG "SPIM-LB"
#define FSPIM_ERROR(format, ...)   FT_DEBUG_PRINT_E(FSPIM_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSPIM_WARN(format, ...)    FT_DEBUG_PRINT_W(FSPIM_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSPIM_INFO(format, ...)    FT_DEBUG_PRINT_I(FSPIM_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSPIM_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FSPIM_DEBUG_TAG, format, ##__VA_ARGS__)

/************************** Function Prototypes ******************************/
static int FSpimSetupCs(u32 spi_id)
{
#if defined(CONFIG_TARGET_D2000) || defined(CONFIG_TARGET_F2000_4)
    FGpioConfig input_cfg = (FSPI0_ID == spi_id) ? 
                            *FGpioLookupConfig(FGPIO_ID_1) : /* gpio1_portb_5 */
                            *FGpioLookupConfig(FGPIO_ID_0); /* gpio0_portb_5 */
#elif defined(CONFIG_TARGET_E2000S)
    FASSERT_MSG((FSPI0_ID == spi_id), "only support spim-0 in E2000S");
    FGpioConfig input_cfg = *FGpioLookupConfig(FGPIO_ID_1); /* gpio1_portb_5 */
#endif
    FGpio *gpio_p = &gpio;
    FError ret = FSPIM_SUCCESS;

#if defined(CONFIG_TARGET_D2000) || defined(CONFIG_TARGET_F2000_4)
    if (FSPI0_ID == spi_id)
    {
        cs_pin.port = FGPIO_PORT_A;
        cs_pin.pin = FGPIO_PIN_5;
        FPinSetFunc(FIOCTRL_SPI0_CSN0_PAD, FPIN_FUNC1);  /* spi0-csn0: func 1, work as gpio to ctrl cs */
    }
    else
    {
        cs_pin.port = FGPIO_PORT_B;
        cs_pin.pin = FGPIO_PIN_5;
        FPinSetFunc(FIOCTRL_UART_2_RXD_PAD, FPIN_FUNC2); /* spi1_csn0: func 2, work as gpio to ctrl cs */
    }
#elif defined(CONFIG_TARGET_E2000S)
    if (FSPI0_ID == spi_id)
    {
        FSPIM_INFO("setup cs for e2000s");
        cs_pin.port = FGPIO_PORT_B;
        cs_pin.pin = FGPIO_PIN_1;
        FPinSetFunc(FIOPAD_U49_PAD, FPIN_FUNC3);  /* spi0-csn0: func 3, work as gpio to ctrl cs */        
    }
#endif

    memset(gpio_p, 0, sizeof(*gpio_p));

    (void)FGpioCfgInitialize(gpio_p, &input_cfg);
    FGpioSetDirection(gpio_p, cs_pin, FGPIO_DIR_OUTPUT);
    return FSPIM_OPS_OK;
}

FSpim *FSpimOpsGetInstance(void)
{
    return &spim;
}

void FSpimSetCs(boolean on)
{
    FGpio *gpio_p = &gpio;

    if (FALSE == is_ready)
    {
        FSPIM_ERROR("spi not inited");
        return;
    }

    if (on)
        FGpioSetOutputValue(gpio_p, cs_pin, FGPIO_PIN_LOW);
    else
        FGpioSetOutputValue(gpio_p, cs_pin, FGPIO_PIN_HIGH);

    fsleep_microsec(10);
}

static int FSpimWaitRxDone(int timeout)
{
    while (TRUE != rx_done)
    {
        fsleep_microsec(2);

        if (0 >= --timeout)
            break;
    }

    if (0 >= timeout)
    {
        FSPIM_ERROR("wait rx timeout");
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

    FSpimSetCs(FSPIM_CS_ON);

    rx_done = FALSE;
    err = FSpimTransferIntrrupt(spim_p, tx_buf, rx_buf, tx_len);
    if (FSPIM_SUCCESS != err)
    {
        ret = FSPIM_OPS_TRANS_FAILED;
    }

    if (FSPIM_OPS_OK != FSpimWaitRxDone(100))
    {
        FSPIM_DEBUG("wait rx timeout !!!");
        ret = FSPIM_OPS_TRANS_TIMEOUT;
    }

    FSpimSetCs(FSPIM_CS_OFF);
    return ret;
}

static FError FSpimSetupInterrupt(FSpim *instance_p)
{
	FASSERT(instance_p);
    FSpimConfig *config_p = &instance_p->config;
    uintptr base_addr = config_p->base_addr;
    u32 evt;
    u32 mask;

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

    FSpimSetCs(FSPIM_CS_ON);

    err = FSpimTransferPollFifo(spim_p, tx_buf, rx_buf, tx_len);
    if (FSPIM_SUCCESS != err)
    {
        ret = FSPIM_OPS_TRANS_FAILED;
    }

    FSpimSetCs(FSPIM_CS_OFF);
    return ret;
}

static int FSpimTxRxPollBytes(u8 *tx_buf, fsize_t tx_len, u8 *rx_buf, fsize_t rx_len)
{
    FASSERT_MSG((tx_len == rx_len), "tx_len != rx_len");
    FSpim *spim_p = &spim;
    FError err = FSPIM_SUCCESS;
    int ret = FSPIM_OPS_OK;

    FSpimSetCs(FSPIM_CS_ON);

    err = FSpimTransferPollByte(spim_p, tx_buf, tx_len, rx_buf, rx_len);
    if (FSPIM_SUCCESS != err)
    {
        ret = FSPIM_OPS_TRANS_FAILED;
    }

    FSpimSetCs(FSPIM_CS_OFF);
    return ret;
}

int FSpimOpsInit(u32 spi_id, boolean test_mode, boolean en_dma)
{
    if (TRUE == is_ready)
    {
        return FSPIM_OPS_ALREADY_INIT;
    }

    if (spi_id >= FSPI_DEVICE_NUM)
    {
        return FSPIM_OPS_INVALID_PARA;
    }

    if ((FSPI1_ID == spi_id) && (FALSE == test_mode))
    {
        return FSPIM_OPS_NOT_SUPPORT;
    }

    FError ret = FSPIM_SUCCESS;
    FSpim *spim_p = &spim;

    if (FSPIM_OPS_OK != FSpimSetupCs(spi_id))
    {
        return FSPIM_OPS_INIT_FAILED;
    }

#if defined(CONFIG_TARGET_D2000) || defined(CONFIG_TARGET_F2000_4)
    if (FSPI1_ID == spi_id) /* 设置 SPI-1 引脚复用 */
    {
        FPinSetFunc(FIOCTRL_UART_2_TXD_PAD, FPIN_FUNC1); /* spi1_sck: func 1 */
        FPinSetFunc(FIOCTRL_UART_3_RXD_PAD, FPIN_FUNC1); /* spi1_so: func 1 */
        FPinSetFunc(FIOCTRL_UART_3_TXD_PAD, FPIN_FUNC1); /* spi1_si: func 1 */
        FPinSetPull(FIOCTRL_UART_3_TXD_PAD, FPIN_PULL_UP); /* si 设置为上拉 */
        FPinSetPull(FIOCTRL_UART_3_RXD_PAD, FPIN_PULL_DOWN); /* so 设置为下拉 */
    }
    else
    {
        FPinSetPull(FIOCTRL_SPI0_SI_PAD, FPIN_PULL_UP); /* si 设置为上拉 */
        FPinSetPull(FIOCTRL_SPI0_SO_PAD, FPIN_PULL_DOWN); /* so 设置为下拉 */
    }
    
#elif defined(CONFIG_TARGET_E2000S)
    if (FSPI0_ID == spi_id)
    {  
        FSPIM_INFO("setup iopad for e2000s");
        FPinSetFunc(FIOPAD_W51_PAD, FPIN_FUNC2); /* spim0_sclk, func 0 */
        FPinSetFunc(FIOPAD_W49_PAD, FPIN_FUNC2); /* spim0_tx, func 1 */
        FPinSetFunc(FIOPAD_U51_PAD, FPIN_FUNC2); /* spim0_rx, func 1 */
    }
    else
    {
        FASSERT_MSG(0, "spi-%d not supported !!!", spi_id);
    }
#endif

    spim_config = *FSpimLookupConfig(spi_id);
    spim_config.slave_dev_id = FSPIM_SLAVE_DEV_0;
    spim_config.cpha = FSPIM_CPHA_2_EDGE;
    spim_config.cpol = FSPIM_CPOL_LOW;
    spim_config.n_bytes = 1;
    spim_config.en_test = test_mode;
    spim_config.en_dma = en_dma;

    ret = FSpimCfgInitialize(spim_p, &spim_config);
    if (FSPIM_SUCCESS != ret)
    {
        return FSPIM_OPS_INIT_FAILED;
    }

    FSPIM_INFO("init spi-%d success !!!", spi_id);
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
        [FSPIM_OPS_LOOPBACK_POLL_BYTES] = FSpimTxRxPollBytes,
        [FSPIM_OPS_LOOPBACK_POLL_FIFO] = FSpimTxRxPollFifo,
        [FSPIM_OPS_LOOPBACK_INTERRUPT] = FSpimTxRxInterrupt
    };
    static const char *test_types[] =
    {
        "poll-bytes", "poll-fifo", "interrupt"
    };
    FSpimOpsTxRx tx_rx_handler = handlers[type];
    FError err = FSPIM_SUCCESS;
    FSpim *spim_p = &spim;

    if (FALSE == is_ready)
    {
        FSPIM_ERROR("spi not inited");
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
            return FSPIM_OPS_INIT_FAILED;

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
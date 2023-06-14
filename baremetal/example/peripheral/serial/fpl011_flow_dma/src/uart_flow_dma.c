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
 * FilePath: uart_flow_dma.c
 * Date: 2022-09-13 11:06:28
 * LastEditTime: 2022-09-13 11:06:28
 * Description:  This file is for providing functions to file cmd_uart_flow_dma.c
 *
 * Modify History:
 *  Ver     Who            Date        Changes
 * -----    ------         --------    --------------------------------------
 * 1.0    liushengming   2022/09/13  init
 */
#include "ftypes.h"
#include "fpl011.h"
#include "stdio.h"
#include "fdebug.h"
#include "ferror_code.h"
#include "fparameters.h"
#include "uart_flow_dma.h"
#include <string.h>
#include "fpl011_hw.h"
#include "finterrupt.h"
#include "fsleep.h"
#include "fpinctrl.h"
#include "fcpu_info.h"
#include "sdkconfig.h"
#include "fddma.h"
#include "fddma_hw.h"

/************************** Constant Definitions *****************************/
#define FDDMA_TX_RX_BUF_LEN     1024 /*大量数据请配合修改 timeout 大小*/
#define FDDMA_RX_POLL_BUF       10
#define UART_TEST_DEBUG_TAG "UART_FLOW_DMA"

#define UART_TEST_DEBUG_I(format, ...) FT_DEBUG_PRINT_I(UART_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define UART_TEST_DEBUG_W(format, ...) FT_DEBUG_PRINT_W(UART_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define UART_TEST_DEBUG_E(format, ...) FT_DEBUG_PRINT_E(UART_TEST_DEBUG_TAG, format, ##__VA_ARGS__)

/************************** Variable Definitions *****************************/
static const u32 pl011_rx_slave_id[FUART_NUM] =
{
    [FUART0_ID] = FDDMA0_UART0_RX_SLAVE_ID,
    [FUART1_ID] = FDDMA0_UART1_RX_SLAVE_ID,
    [FUART2_ID] = FDDMA0_UART2_RX_SLAVE_ID,
    [FUART3_ID] = FDDMA0_UART3_RX_SLAVE_ID
};

static const u32 pl011_tx_slave_id[FUART_NUM] =
{
    [FUART0_ID] = FDDMA0_UART0_TX_SLAVE_ID,
    [FUART1_ID] = FDDMA0_UART1_TX_SLAVE_ID,
    [FUART2_ID] = FDDMA0_UART2_TX_SLAVE_ID,
    [FUART3_ID] = FDDMA0_UART3_TX_SLAVE_ID
};

static u32 tx_buf[FDDMA_TX_RX_BUF_LEN] __attribute__((aligned(FDDMA_DDR_ADDR_ALIGMENT))) = {0};
static u32 rx_buf[FDDMA_TX_RX_BUF_LEN] __attribute__((aligned(FDDMA_DDR_ADDR_ALIGMENT))) = {0};

static u8 rx_poll_buf[FDDMA_RX_POLL_BUF];

static FDdmaConfig ddmac_config;
static FDdma ddma;
static FPl011Config pl011_config;
static FPl011 pl011;
static FPl011DDMA pl011_dma =
{
    .ddma = &ddma,
    .pl011 = &pl011
};

static volatile boolean rx_dma_done = FALSE;
static volatile boolean tx_dma_done = FALSE;

/* 115200 8 0 1 */
static FPl011Format format = {115200, FPL011_FORMAT_WORDLENGTH_8BIT, FPL011_FORMAT_NO_PARITY, FPL011_FORMAT_1_STOP_BIT};

/*****************************************************************************/
/**
 * @name: FDdmaSetupInterrupt
 * @msg: 设置DDMA中断，绑定中断处理函数
 * @return {*}
 * @param {FDdma} *instance, DDMA实例
 */
static void FDdmaSetupInterrupt(FDdma *const instance)
{
    FASSERT(instance);
    FDdmaConfig *config = &instance->config;
    uintptr base_addr = config->base_addr;
    u32 cpu_id = 0;

    GetCpuId(&cpu_id);
    InterruptSetTargetCpus(config->irq_num, cpu_id);
    InterruptSetPriority(config->irq_num, config->irq_prority);

    /* register intr callback */
    InterruptInstall(config->irq_num,
                     FDdmaIrqHandler,
                     instance,
                     NULL);

    /* enable ddma0 irq */
    InterruptUmask(config->irq_num);

    UART_TEST_DEBUG_I("ddma interrupt setup done !!!\r\n");
    return;
}

static void FDdmaPl011RxDMADone(FDdmaChan *const dma_chan, void *arg)
{
    FASSERT(dma_chan);

    UART_TEST_DEBUG_I("******rx done ...\r\n");
    rx_dma_done = TRUE;

    return;
}

static void FDdmaPl011TxDMADone(FDdmaChan *const dma_chan, void *arg)
{
    FASSERT(dma_chan);

    UART_TEST_DEBUG_I("******tx done ...\r\n");
    tx_dma_done = TRUE;

    return;
}
/**
 * @name: FPl011SetupRxDMAChannel
 * @msg: SetupRxDMAChannel
 * @return {*}
 * @param {FPl011DDMA} *instance
 * @param {FDdmaChanIndex} chan
 * @param {void} *mem_dst
 * @param {uintptr} trans_len
 */
FError FPl011SetupRxDMAChannel(FPl011DDMA *const instance, FDdmaChanIndex chan, void *mem_dst, uintptr trans_len)
{
    FASSERT(instance);
    FASSERT(instance->pl011);
    FASSERT(instance->ddma);
    FPl011 *pl011_p = instance->pl011;
    FDdma *ddma_p = instance->ddma;
    FDdmaChanConfig *chan_config = &instance->rx_chan.config;
    u32 pl011_id = pl011_p->config.instance_id;
    uintptr pl011_base = pl011_p->config.base_address;
    FError ret = FT_SUCCESS;

    if ((FT_COMPONENT_IS_READY != pl011_p->is_ready) || (FT_COMPONENT_IS_READY != ddma_p->is_ready))
    {
        UART_TEST_DEBUG_E("PL011-%d or DDMA-%d not yet init !!!", pl011_id, ddma_p->config.id);
        return FDDMA_ERR_NOT_INIT;
    }

    /* parpare rx channel configs */
    chan_config->id = chan;
    chan_config->slave_id = pl011_rx_slave_id[pl011_id];
    chan_config->ddr_addr = (uintptr)mem_dst;
    chan_config->dev_addr = pl011_base + FPL011DR_OFFSET; /* pl011 fifo */
    chan_config->req_mode = FDDMA_CHAN_REQ_RX;
    chan_config->timeout = 0xffff;
    chan_config->trans_len = trans_len;

    UART_TEST_DEBUG_I("rx channel: %d, slave id: %d, ddr: 0x%x, dev: 0x%x, req mode: %s, trans len: %d.\r\n",
                      chan_config->id,
                      chan_config->slave_id,
                      chan_config->ddr_addr,
                      chan_config->dev_addr,
                      (FDDMA_CHAN_REQ_TX == chan_config->req_mode) ? "mem=>dev" : "dev=>mem",
                      chan_config->trans_len);

    /* allocate rx channel */
    ret = FDdmaAllocateChan(ddma_p, &(instance->rx_chan), chan_config);
    if (FDDMA_SUCCESS != ret)
    {
        UART_TEST_DEBUG_E("rx channel bind failed: 0x%x", ret);
        return ret;
    }


    return ret;
}

FError FPl011SetupTxDMAChannel(FPl011DDMA *const instance, FDdmaChanIndex chan, void *mem_src, uintptr trans_len)
{
    FASSERT(instance);
    FASSERT(instance->pl011);
    FASSERT(instance->ddma);
    FPl011 *pl011_p = instance->pl011;
    FDdma *ddma_p = instance->ddma;
    FDdmaChanConfig *chan_config = &instance->tx_chan.config;
    u32 pl011_id = pl011_p->config.instance_id;
    uintptr pl011_base = pl011_p->config.base_address;
    FError ret = FT_SUCCESS;

    if ((FT_COMPONENT_IS_READY != pl011_p->is_ready) || (FT_COMPONENT_IS_READY != ddma_p->is_ready))
    {
        UART_TEST_DEBUG_E("PL011-%d or DDMA-%d not yet init !!!", pl011_id, ddma_p->config.id);
        return FDDMA_ERR_NOT_INIT;
    }

    chan_config->id = chan;
    chan_config->slave_id = pl011_tx_slave_id[pl011_id];
    chan_config->ddr_addr = (uintptr)mem_src;
    chan_config->dev_addr = pl011_base + FPL011DR_OFFSET; /* pl011 fifo */
    chan_config->req_mode = FDDMA_CHAN_REQ_TX;
    chan_config->timeout = 0xffff;
    chan_config->trans_len = trans_len;

    UART_TEST_DEBUG_I("tx channel: %d, slave id: %d, ddr: 0x%x, dev: 0x%x, req mode: %s, trans len: %d.\r\n",
                      chan_config->id,
                      chan_config->slave_id,
                      chan_config->ddr_addr,
                      chan_config->dev_addr,
                      (FDDMA_CHAN_REQ_TX == chan_config->req_mode) ? "mem=>dev" : "dev=>mem",
                      chan_config->trans_len);

    /* allocate tx channel */
    ret = FDdmaAllocateChan(ddma_p, &(instance->tx_chan), chan_config);
    if (FDDMA_SUCCESS != ret)
    {
        UART_TEST_DEBUG_E("tx channel bind failed: 0x%x.", ret);
        return ret;
    }


    return ret;
}

FError FPl011RevokeRxDMAChannel(FPl011DDMA *const instance)
{
    FASSERT(instance);
    FASSERT(instance->pl011);
    FASSERT(instance->ddma);
    FPl011 *pl011_p = instance->pl011;
    FDdma *ddma_p = instance->ddma;
    FError ret = FT_SUCCESS;

    if ((FT_COMPONENT_IS_READY != pl011_p->is_ready) || (FT_COMPONENT_IS_READY != ddma_p->is_ready))
    {
        UART_TEST_DEBUG_E("PL011-%d or DDMA-%d not yet init !!!", pl011_p->config.instance_id, ddma_p->config.id);
        return FDDMA_ERR_NOT_INIT;
    }

    ret = FDdmaDeactiveChan(&(instance->rx_chan));
    if (FDDMA_SUCCESS != ret)
    {
        UART_TEST_DEBUG_E("rx channel stop failed: 0x%x", ret);
        return FDDMA_ERR_CHAN_RUNNING;
    }

    return FDdmaDellocateChan(&(instance->rx_chan));
}

FError FPl011RevokeTxDMAChannel(FPl011DDMA *const instance)
{
    FASSERT(instance);
    FASSERT(instance->pl011);
    FASSERT(instance->ddma);
    FPl011 *pl011_p = instance->pl011;
    FDdma *ddma_p = instance->ddma;
    FError ret = FT_SUCCESS;

    if ((FT_COMPONENT_IS_READY != pl011_p->is_ready) || (FT_COMPONENT_IS_READY != ddma_p->is_ready))
    {
        UART_TEST_DEBUG_E("PL011-%d or DDMA-%d not yet init !!!", pl011_p->config.instance_id, ddma_p->config.id);
        return FDDMA_ERR_NOT_INIT;
    }

    ret = FDdmaDeactiveChan(&(instance->tx_chan));
    if (FDDMA_SUCCESS != ret)
    {
        UART_TEST_DEBUG_E("tx channel stop failed: 0x%x", ret);
        return FDDMA_ERR_CHAN_RUNNING;
    }

    return FDdmaDellocateChan(&(instance->tx_chan));
}

FError FPl011StartDMATransfer(FPl011DDMA *const instance, boolean tx, boolean rx)
{
    FASSERT(instance);
    FASSERT(instance->pl011);
    FASSERT(instance->ddma);
    u32 reg_val;
    FPl011 *pl011_p = instance->pl011;
    FDdma *ddma_p = instance->ddma;
    uintptr pl011_base = pl011_p->config.base_address;
    uintptr ddma_base = ddma_p->config.base_addr;
    FDdmaChanIndex rx_chan_id = instance->rx_chan.config.id;
    FDdmaChanIndex tx_chan_id = instance->tx_chan.config.id;
    FError ret = FT_SUCCESS;

    if ((FT_COMPONENT_IS_READY != pl011_p->is_ready) || (FT_COMPONENT_IS_READY != ddma_p->is_ready))
    {
        UART_TEST_DEBUG_E("PL011-%d or DDMA-%d not yet init !!!", pl011_p->config.instance_id, ddma_p->config.id);
        return FDDMA_ERR_NOT_INIT;
    }

    if (FDdmaIsChanRunning(ddma_base, rx_chan_id) ||
        FDdmaIsChanRunning(ddma_base, tx_chan_id))
    {
        UART_TEST_DEBUG_E("rx or tx chan is already running !!!");
        return FDDMA_ERR_CHAN_BINDED;
    }

    /* enable rx channel and ready for use */
    if (rx == TRUE)
    {
        ret = FDdmaActiveChan(&(instance->rx_chan));
        if (FDDMA_SUCCESS != ret)
        {
            UART_TEST_DEBUG_E("rx channel start failed: 0x%x", ret);
            return ret;
        }
    }

    /* enable tx channel and ready for use */
    if (tx == TRUE)
    {
        ret = FDdmaActiveChan(&(instance->tx_chan));
        if (FDDMA_SUCCESS != ret)
        {
            UART_TEST_DEBUG_E("tx channel start failed: 0x%x", ret);
            return ret;
        }
    }

    ret = FDdmaStart(ddma_p);
    if (FDDMA_SUCCESS != ret)
    {
        UART_TEST_DEBUG_E("start ddma failed: 0x%x", ret);
        return ret;
    }
    return ret;
}

FError FPl011StopDMATransfer(FPl011DDMA *const instance)
{
    FASSERT(instance);
    FASSERT(instance->pl011);
    FASSERT(instance->ddma);
    FPl011 *pl011_p = instance->pl011;
    FDdma *ddma_p = instance->ddma;
    uintptr pl011_base = pl011_p->config.base_address;

    if ((FT_COMPONENT_IS_READY != pl011_p->is_ready) || (FT_COMPONENT_IS_READY != ddma_p->is_ready))
    {
        UART_TEST_DEBUG_E("PL011-%d or DDMA-%d not yet init !!!", pl011_p->config.instance_id, ddma_p->config.id);
        return FDDMA_ERR_NOT_INIT;
    }

    return FDdmaStop(ddma_p);
}

/**
 * @name: FU8buff2U32buff
 * @msg:
 * @return {*}
 * @param {u8} *buff
 * @param {u32} size
 */
static void FU8buff2U32buff(u32 *buff1, const u8 *buff2, u32 size)
{
    FASSERT(buff1 && buff2);
    FASSERT(size < (FDDMA_TX_RX_BUF_LEN + 1));

    for (size_t i = 0; i < size; i++)
    {
        buff1[i] = buff2[i];
    }

    return;
}

/**
 * @name: FU32buff2U8buff
 * @msg:
 * @return {*}
 * @param {u8} *buff
 * @param {u32} size
 */
static void FU32buff2U8buff(u8 *buff1, u32 *buff2, u32 size)
{
    FASSERT(buff1 && buff2);
    FASSERT(size < (FDDMA_TX_RX_BUF_LEN + 1));

    for (size_t i = 0; i < size; i++)
    {
        buff1[i] = buff2[i];
    }

    return;
}

/**
 * @name: FFlowDmaUartInit
 * @msg: init pl011 device,use DMA and Flow control.
 * @return {*}
 * @param {u32} id
 * @param {u8} mode
 */
FError FFlowDmaUartInit(u32 id, u8 mode)
{
    FPl011Config config_value;
    const FPl011Config *config_p;
    FError ret;
    config_p = FPl011LookupConfig(id);
    if (NULL == config_p)
    {
        UART_TEST_DEBUG_E("Lookup ID is error ");
        return ERR_GENERAL;
    }
    memcpy(&config_value, config_p, sizeof(FPl011Config));

    ret = FPl011CfgInitialize(&pl011, &config_value);
    if (ret != FT_SUCCESS)
    {
        UART_TEST_DEBUG_E("Uart initialize is error ");
        return ERR_GENERAL;
    }

    ret = FPl011SetDataFormat(&pl011, &format);
    if (ret != FT_SUCCESS)
    {
        UART_TEST_DEBUG_E("Pl011SetDataFormat is error ");
        return ERR_GENERAL;
    }

    /* Start Uart */
    FPl011SetInterruptMask(&pl011, ~FPL011IMSC_ALLM); /*close all intr*/

    if (mode == FPL011_FLOW_MODE_ONLY)
    {
        FPl011SetInterruptMask(&pl011, FPL011IMSC_CTSMIM);/* open CTS intr for receive data */
        FPl011SetOptions(&pl011, FPL011_OPTION_UARTEN | FPL011_OPTION_RXEN | FPL011_OPTION_TXEN | FPL011_OPTION_RTSEN | FPL011_OPTION_CTSEN);
    }
    else if (mode == FPl011_DMA_MODE_ONLY)
    {
        FPl011SetOptions(&pl011, FPL011_OPTION_UARTEN | FPL011_OPTION_RXEN | FPL011_OPTION_TXEN | FPL011_OPTION_TXDMAEN | FPL011_OPTION_RXDMAEN);
    }
    else if (mode == FPL011_FLOW_DMA_BOTH)
    {
        FPl011SetOptions(&pl011, FPL011_OPTION_UARTEN | FPL011_OPTION_RXEN | FPL011_OPTION_TXEN | FPL011_OPTION_RTSEN | FPL011_OPTION_CTSEN | FPL011_OPTION_TXDMAEN | FPL011_OPTION_RXDMAEN);
    }
    else
    {
        FPl011SetOptions(&pl011, FPL011_OPTION_UARTEN | FPL011_OPTION_RXEN | FPL011_OPTION_TXEN | FPL011_OPTION_DTR | FPL011_OPTION_RTS);
    }

    UART_TEST_DEBUG_I("FTestUartInit addr:0x%x,baudrate:%d,data_bits:%d,parity:%d,stopbits:%d is ok.", format.baudrate, format.data_bits + 5, format.parity, format.stopbits + 1);
    return FT_SUCCESS;
}

/*
print hello world
*/
void FUartHelloWorld(void)
{
    u8 HelloWorld[] = "Hello World.\r\n";
    u32 i = 0;

    while (i < (sizeof(HelloWorld) - 1))
    {
        /* Transmit the data */
        i += FPl011Send(&pl011,
                        &HelloWorld[i], 1);
    }

    UART_TEST_DEBUG_I("uart_hello_world is passed ");
}

/**
 * @name: FDdmaUartTest
 * @msg:
 * @return {*}
 * @param {u32} uart_id
 * @param {FDdmaChanIndex} tx_chan_idx
 * @param {FDdmaChanIndex} rx_chan_idx
 * @param {u32} tx_bytes
 * @param {u32} rx_bytes
 */
FError FDdmaFlowUartTest(u32 uart_id, u32 mode, FDdmaChanIndex tx_chan_idx, FDdmaChanIndex rx_chan_idx, const u8 *ptxchar, u32 tx_bytes, u32 rx_bytes)
{
    FASSERT(tx_bytes <= (FDDMA_TX_RX_BUF_LEN) && tx_bytes >= (FDDMA_MIN_TRANSFER_LEN)); 
    FError err = FT_SUCCESS;
    const u32 ddma_id = FDDMA0_ID; /* uart use ddma0 only */
    u32 recv_count;
    int timeout = 1000;

    u8 prxchar[FDDMA_TX_RX_BUF_LEN];
    memset(rx_buf, 0, sizeof(rx_buf));
    memset(prxchar, 0, sizeof(prxchar));

    FU8buff2U32buff(tx_buf, ptxchar, tx_bytes);

    if (FFlowDmaUartInit(uart_id, mode) != FT_SUCCESS)
    {
        UART_TEST_DEBUG_E("Uart initialize is error ");
        return ERR_GENERAL;
    }

    /* Use local loopback mode. */

    if (mode == FPl011_DMA_MODE_ONLY || mode == FPL011_FLOW_DMA_BOTH)
    {
        printf("input:%d\r\n", tx_bytes);
        /* DDMA init */
        ddmac_config = *FDdmaLookupConfig(ddma_id);
        ddmac_config.irq_prority = IRQ_PRIORITY_VALUE_0;
        err = FDdmaCfgInitialization(pl011_dma.ddma, &ddmac_config);
        if (FDDMA_SUCCESS != err)
        {
            UART_TEST_DEBUG_E("Init ddma-%d failed, err: 0x%x !!!", ddma_id, err);
            return FDDMA_OPS_INIT_DDMA_FAILED;
        }

        printf("Uart DDMA test...... \r\n");
        printf("tx buf ===> \r\n");
        FtDumpHexByte((u8 *)ptxchar, tx_bytes);
        printf("rx buf <=== \r\n");
        FtDumpHexByte((u8 *)prxchar, rx_bytes);

        memset(&pl011_dma.rx_chan, 0, sizeof(pl011_dma.rx_chan));
        memset(&pl011_dma.tx_chan, 0, sizeof(pl011_dma.tx_chan));

        err = FPl011SetupRxDMAChannel(&pl011_dma, rx_chan_idx, (void *)rx_buf, rx_bytes * 4);
        if (FDDMA_SUCCESS != err)
        {
            UART_TEST_DEBUG_E("Setup rx chan-%d failed, err: 0x%x !!!", rx_chan_idx, err);
            return FDDMA_OPS_ALLOCATE_CHAN_FAILED;
        }

        err = FPl011SetupTxDMAChannel(&pl011_dma, tx_chan_idx, (void *)tx_buf, tx_bytes * 4);
        if (FDDMA_SUCCESS != err)
        {
            UART_TEST_DEBUG_E("Setup tx chan-%d failed, err: 0x%x !!!", tx_chan_idx, err);
            return FDDMA_OPS_ALLOCATE_CHAN_FAILED;
        }

        rx_dma_done = FALSE;
        tx_dma_done = FALSE;

        FDdmaRegisterChanEvtHandler(&pl011_dma.rx_chan, FDDMA_CHAN_EVT_REQ_DONE,
                                    FDdmaPl011RxDMADone, NULL);
        FDdmaRegisterChanEvtHandler(&pl011_dma.tx_chan, FDDMA_CHAN_EVT_REQ_DONE,
                                    FDdmaPl011TxDMADone, NULL);
        FDdmaSetupInterrupt(pl011_dma.ddma);

        UART_TEST_DEBUG_I("Start tx/rx DDMA trans...\r\n");

        err = FPl011StartDMATransfer(&pl011_dma, TRUE, TRUE);
        if (FT_SUCCESS != err)
        {
            return FDDMA_OPS_UART_TRANS_FAILED;
        }

        /* wait in interrupt mode until tx and rx all finished or timeout */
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
            UART_TEST_DEBUG_E("Wait dma end timeout %d !!!", timeout);
            FDdmaDumpRegisters(pl011_dma.ddma->config.base_addr);
            FDdmaDumpChanRegisters(pl011_dma.ddma->config.base_addr, pl011_dma.tx_chan.config.id);
            FDdmaDumpChanRegisters(pl011_dma.ddma->config.base_addr, pl011_dma.rx_chan.config.id);
            return FDDMA_OPS_UART_TRANS_TIMEOUT;
        }

        /* wait in interrupt mode until tx and rx all finished or timeout */
        while (FALSE == rx_dma_done)
        {
            fsleep_millisec(1);
        }

        FU32buff2U8buff(prxchar, rx_buf, rx_bytes);
        printf("After test ..... \r\n");
        printf("tx buf ===> \r\n");
        FtDumpHexByte((u8 *)ptxchar, tx_bytes);
        printf("rx buf <=== \r\n");
        FtDumpHexByte((u8 *)prxchar, rx_bytes);
    }
    else if (mode == FPL011_FLOW_MODE_ONLY || mode == FPL011_FLOW_DMA_NONE)
    {
        printf("Flow control TX start,please open RTS...\r\n");
        FUartHelloWorld();

        printf("Flow control RX start,please wait > 10 byte data coming in...\r\n");
        recv_count = 0;
        while (recv_count < FDDMA_RX_POLL_BUF)
        {
            recv_count += FPl011Receive(pl011_dma.pl011, &rx_poll_buf[recv_count], (FDDMA_RX_POLL_BUF - recv_count));
        }
        printf("rx buf <=== \r\n");
        FtDumpHexByte((u8 *)rx_poll_buf, FDDMA_RX_POLL_BUF);
    }

    return err;
}

/*set uart id to default config and unenable*/
FError FPl011DeInitialize(void)
{
    FError ret;
    /*load default farmat*/
    ret = FPl011SetDataFormat(&pl011, &format);
    if (ret != FT_SUCCESS)
    {
        UART_TEST_DEBUG_E("Pl011ResetDataFormat is error ");
        return ERR_GENERAL;
    }
    /* Stop Uart */
    u32 reg = 0U;
    reg &= ~(FPL011_OPTION_UARTEN | FPL011_OPTION_RXEN | FPL011_OPTION_TXEN);
    FPl011SetOptions(&pl011, reg);
    /*set is_ready to no_ready*/
    pl011.is_ready = 0U;
    UART_TEST_DEBUG_I("FTestUartDeinit is ok.\r\n");
    return FT_SUCCESS;
}


/**
 * @name: FFlowDmaUartDeinit
 * @msg:
 * @return {*}
 */
void FDdmaUartDeinit(void)
{
    InterruptMask(pl011_dma.ddma->config.irq_num);
    FPl011StopDMATransfer(&pl011_dma);
    FPl011RevokeRxDMAChannel(&pl011_dma);
    FPl011RevokeTxDMAChannel(&pl011_dma);
    FDdmaDeInitialization(pl011_dma.ddma);
}
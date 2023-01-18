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
 * FilePath: spi_test.c
 * Date: 2022-04-07 08:08:45
 * LastEditTime: 2022-04-07 08:08:46
 * Description: This file is for shared peripheral interrupts test function implementation.
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   huanghe  2022/4/7   init commit
 */


#include "fpl011.h"
#include "ferror_code.h"
#include "fdebug.h"
#include "finterrupt.h"
#include "fparameters.h"
#include "share_resource.h"
#include <string.h>
#include "fcache.h"

#define FGIC_SPI_TEST_DEBUG_TAG "FGIC_SPI_TEST"

#define FGIC_SPI_TEST_DEBUG_I(format, ...) FT_DEBUG_PRINT_I(FGIC_SPI_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGIC_SPI_TEST_DEBUG_W(format, ...) FT_DEBUG_PRINT_W(FGIC_SPI_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGIC_SPI_TEST_DEBUG_E(format, ...) FT_DEBUG_PRINT_E(FGIC_SPI_TEST_DEBUG_TAG, format, ##__VA_ARGS__)

#ifdef CONFIG_TARGET_UART1_ID
    #define UART_SELECT_TARGET FUART1_ID
#endif

#ifdef CONFIG_TARGET_UART0_ID
    #define UART_SELECT_TARGET FUART0_ID
#endif

#define SPI_ROUTE_TRANS_LENGTH 1

/*
 * The following constant controls the length of the buffers to be sent
 * and received with the UART,This parameter should be guaranteed to trigger an interrupt
 */
#define TEST_BUFFER_SIZE    120

/*
 * The following buffers are used in this example to send and receive data
 * with the UART.
 */
static u8 send_buffer[TEST_BUFFER_SIZE];    /* Buffer for Transmitting Data */
static u8 recv_buffer[TEST_BUFFER_SIZE];    /* Buffer for Receiving Data */

static u32 *share_flg_pointor ;
static u8 *share_recv_buffer ;

/*
 * The following counters are used to determine when the entire buffer has
 * been sent and received.
 */
volatile int total_received_count;
volatile int total_sent_count;
int total_error_count;

FPl011 *uart_p = (FPl011 *)FGIC_SPI_UART_INSTANCE_ADDRESS;

static int FGicSpiInit(void)
{
    FPl011Config config_value;
    FPl011Format format;
    const FPl011Config *config_p;
    FError ret;
    config_p = FPl011LookupConfig(FGIC_SPI_UART_INDEX);
    if (NULL == config_p)
    {
        FGIC_SPI_TEST_DEBUG_E("Lookup ID is error ");
        return ERR_GENERAL;
    }
    memcpy(&config_value, config_p, sizeof(FPl011Config)) ;

    ret = FPl011CfgInitialize(uart_p, &config_value);
    if (ret != FT_SUCCESS)
    {
        FGIC_SPI_TEST_DEBUG_E("Uart initialize is error ");
        return ERR_GENERAL;
    }

    format.baudrate = 115200;      /* In bps, ie 1200 */
    format.data_bits = FPL011_FORMAT_WORDLENGTH_8BIT;
    format.parity = FPL011_FORMAT_NO_PARITY;
    format.stopbits = FPL011_FORMAT_1_STOP_BIT;

    ret = FPl011SetDataFormat(uart_p, &format);
    if (ret != FT_SUCCESS)
    {
        FGIC_SPI_TEST_DEBUG_E("Pl011SetDataFormat is error ");
        return ERR_GENERAL;
    }

    /* Start Uart */
    FPl011SetOptions(uart_p, FPL011_OPTION_UARTEN | FPL011_OPTION_RXEN | FPL011_OPTION_TXEN | FPL011_OPTION_DTR | FPL011_OPTION_RTS);

    FGIC_SPI_TEST_DEBUG_I("TestUartInit is ok");
    return FT_SUCCESS;
}


static void IntrTestHandler(void *args, u32 event, u32 event_data)
{
    /* All of the data has been sent */
    if (event == FPL011_EVENT_SENT_DATA)
    {
        total_sent_count = event_data;
    }

    /* All of the data has been received */
    if (event == FPL011_EVENT_RECV_DATA)
    {
        total_received_count = event_data;
    }
    /*
     * Data was received, but not the expected number of bytes, a
     * timeout just indicates the data stopped for 8 character times
     */
    if (event == FPL011_EVENT_RECV_TOUT)
    {
        total_received_count = event_data;
    }

    /*
     * Data was received with an error, keep the data but determine
     * what kind of errors occurred
     */
    if (event == FPL011_EVENT_RECV_ERROR)
    {
        total_received_count = event_data;
        total_error_count++;
    }

    /*
     * Data was received with an parity or frame or break error, keep the data
     * but determine what kind of errors occurred. Specific to Zynq Ultrascale+
     * MP.
     */
    if (event == FPL011_EVENT_PARE_FRAME_BRKE)
    {
        total_received_count = event_data;
        total_error_count++;
    }


}

FError FGicSpiTest(FPl011 *uart_p)
{
    u32 intr_mask;
    int i;
    int bad_byte_count = 0;
    InterruptSetTargetCpus(uart_p->config.irq_num, MASTER_CORE_ID);
    InterruptUmask(uart_p->config.irq_num);

    intr_mask = (FPL011IMSC_RXIM |
                 FPL011IMSC_TXIM |
                 FPL011IMSC_RTIM |
                 FPL011IMSC_FEIM |
                 FPL011IMSC_PEIM |
                 FPL011IMSC_BEIM |
                 FPL011IMSC_OEIM);

    FPl011SetInterruptMask(uart_p, intr_mask);

    /* Use local loopback mode. */
    FPl011SetOperMode(uart_p, FPL011_OPER_MODE_LOCAL_LOOP);

    for (i = 0; i < TEST_BUFFER_SIZE; i++)
    {
        send_buffer[i] = (i % 26) + 'A';
        recv_buffer[i] = 0;
    }

    total_received_count = 0;
    total_sent_count = 0;
    total_error_count = 0;
    FPl011Receive(uart_p, recv_buffer, TEST_BUFFER_SIZE);
    total_sent_count  = FPl011Send(uart_p, send_buffer, TEST_BUFFER_SIZE);

    while ((total_error_count == 0) && ((total_sent_count != TEST_BUFFER_SIZE) || (total_received_count != TEST_BUFFER_SIZE)))
        ;

    for (i = 0; i < TEST_BUFFER_SIZE; i++)
    {
        if (recv_buffer[i] != send_buffer[i])
        {
            FGIC_SPI_TEST_DEBUG_E("send is %c ,recv get is %c", send_buffer[i], recv_buffer[i]);
            bad_byte_count++;
        }
    }

    FPl011SetOperMode(uart_p, FPL011_OPER_MODE_NORMAL);
    FPl011SetInterruptMask(uart_p, ~intr_mask);

    if (bad_byte_count != 0)
    {
        FGIC_SPI_TEST_DEBUG_E("SpiTest  is error %d \r\n", bad_byte_count);
        return ERR_GENERAL;
    }

    FGIC_SPI_TEST_DEBUG_I("SpiTest is ok");

    return FT_SUCCESS;
}

FError FGicSpiRouteTest(FPl011 *uart_p)
{
    u32 intr_mask;
    int i;
    int bad_byte_count = 0;
    u32 timeout_cnt = 0;
    FError ret = FT_SUCCESS;
    *share_flg_pointor = 0;

    InterruptSetTargetCpus(uart_p->config.irq_num, SLAVE_CORE_ID);
    InterruptUmask(uart_p->config.irq_num);

    intr_mask = (FPL011IMSC_RXIM |
                 FPL011IMSC_RTIM);

    FPl011SetInterruptMask(uart_p, intr_mask);

    /* Use local loopback mode. */
    FPl011SetOperMode(uart_p, FPL011_OPER_MODE_LOCAL_LOOP);

    for (i = 0; i < SPI_ROUTE_TRANS_LENGTH; i++)
    {
        send_buffer[i] = (i % 26) + 'A';
        share_recv_buffer[i] = 0;
    }
    FCacheDCacheFlushLine((intptr)share_recv_buffer);
    FPl011BlockSend(uart_p, send_buffer, 1);
    while (*share_flg_pointor != SHARE_BUFFER_FLG_FROM_SLAVE)
    {
        if (timeout_cnt ++ >= 0xf00000)
        {
            FGIC_SPI_TEST_DEBUG_E("master recive time out");
            goto end_label;
        }

        FCacheDCacheInvalidateLine((intptr)share_flg_pointor);
    }
    FCacheDCacheInvalidateLine((intptr)share_recv_buffer);
    for (i = 0; i < SPI_ROUTE_TRANS_LENGTH; i++)
    {
        if (share_recv_buffer[i] != send_buffer[i])
        {
            bad_byte_count++;
            FGIC_SPI_TEST_DEBUG_E("Spi routing test recv data is error");
            ret = ERR_GENERAL;
        }
    }

end_label:

    FPl011SetOperMode(uart_p, FPL011_OPER_MODE_NORMAL);
    FPl011SetInterruptMask(uart_p, ~intr_mask);

    if (bad_byte_count != 0)
    {
        FGIC_SPI_TEST_DEBUG_E("RouteTest  is error %d \r\n", bad_byte_count);
        return ERR_GENERAL;
    }

    FGIC_SPI_TEST_DEBUG_I("RouteTest is %s", (ret == FT_SUCCESS) ? "ok" : "fail");

    return ret;
}

int FGicSpiStartUp(unsigned int priority)
{
    int ret = 0;
    ret = FGicSpiInit();

    if (ret != 0)
    {
        FGIC_SPI_TEST_DEBUG_I("Spi init is error %x", ret);
        return ret;
    }

    /* common uart isr init */
    FPl011SetHandler(uart_p, IntrTestHandler, NULL);
    InterruptSetPriority(uart_p->config.irq_num, priority);
    InterruptInstall(uart_p->config.irq_num, (IrqHandler)FPl011InterruptHandler, uart_p, "uart");
    FPl011SetRxFifoThreadhold(uart_p, FPL011IFLS_RXIFLSEL_1_4);
    FPl011SetTxFifoThreadHold(uart_p, FPL011IFLS_TXIFLSEL_1_4);

    ret = FGicSpiTest(uart_p);

    if (ret != 0)
    {
        return ret;
    }

    FCacheDCacheFlushRange((intptr)uart_p, sizeof(FPl011)); /* flush uart instance to slave */
    FGIC_SPI_TEST_DEBUG_I("FGicSpiRouteTest is start ");
    return FGicSpiRouteTest(uart_p);
}


int FGicSpiEarlyInit(void)
{
    share_flg_pointor = (u32 *)SHARE_BUFFER_BASE;
    share_recv_buffer = (u8 *)SHARE_BUFFER_BASE + SHARE_BUFFER_DATA_OFFSET;
}

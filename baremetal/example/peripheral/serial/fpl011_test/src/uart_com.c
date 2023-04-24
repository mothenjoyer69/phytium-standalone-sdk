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
 * FilePath: uart_com.c
 * Date: 2022-04-06 14:46:52
 * LastEditTime: 2022-04-06 14:46:53
 * Description:  This file is for providing functions to file
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0  huanghe     2021/11/02  init
 * 1.1  liushengming 2022/02/17 fix bug
 * 1.2  wangxiaodong 2023/01/30 add normal mode test
 */

#include "ftypes.h"
#include "fpl011.h"
#include "stdio.h"
#include "fdebug.h"
#include "ferror_code.h"
#include "fparameters.h"
#include "uart_test.h"
#include <string.h>
#include "fpl011_hw.h"
#include "finterrupt.h"
#include "fsleep.h"
#include "fpinctrl.h"
#include "fcpu_info.h"
#include "sdkconfig.h"

#if defined(CONFIG_TARGET_E2000) || defined(TARDIGRADE)
    #include "fmio.h"
    #include "fmio_hw.h"
    FMioCtrl uart_test;
#endif

#define UART_TEST_DEBUG_TAG "UART_TEST"

#define UART_TEST_DEBUG_I(format, ...) FT_DEBUG_PRINT_I(UART_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define UART_TEST_DEBUG_W(format, ...) FT_DEBUG_PRINT_W(UART_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define UART_TEST_DEBUG_E(format, ...) FT_DEBUG_PRINT_E(UART_TEST_DEBUG_TAG, format, ##__VA_ARGS__)

/*
 * The following constant controls the length of the buffers to be sent
 * and received with the UART,This parameter should be guaranteed to trigger an interrupt
 */
#define INTR_TEST_BUFFER_SIZE   10000
#define NORMAL_TEST_BUFFER_SIZE	10
#define POLL_TEST_BUFFER_SIZE   26 //poll mode use the fifo space,no more than 26

/*
 * The following buffers are used in this example to send and receive data
 * with the UART.
 */
static u8 send_buffer_i[INTR_TEST_BUFFER_SIZE]; /*intr Buffer for Transmitting Data */
static u8 recv_buffer_i[INTR_TEST_BUFFER_SIZE]; /*intr Buffer for Receiving Data */

static u8 send_buffer_p[POLL_TEST_BUFFER_SIZE]; /*poll Buffer for Transmitting Data */
static u8 recv_buffer_p[POLL_TEST_BUFFER_SIZE]; /*poll Buffer for Receiving Data */

FPl011Format format_default =
{
    .baudrate = FPL011_BAUDRATE,
    .data_bits = FPL011_FORMAT_WORDLENGTH_8BIT,
    .parity = FPL011_FORMAT_NO_PARITY,
    .stopbits = FPL011_FORMAT_1_STOP_BIT
};
/*
 * The following counters are used to determine when the entire buffer has
 * been sent and received.
 */
volatile int total_received_count;
volatile int total_sent_count;
volatile int total_error_count;

#if defined(CONFIG_TARGET_E2000) || defined(TARDIGRADE)
FError FTestMioUartInit(u32 id, FPl011Format *format, FPl011 *uart_p)
{
    FPl011Config config_value;
    const FPl011Config *config_p;
    FMioCtrl *pctrl = &uart_test;
    const FMioConfig *mioconfig_p ;
    FError ret;

    mioconfig_p = FMioLookupConfig(id);
    if (NULL == mioconfig_p)
    {
        UART_TEST_DEBUG_E("Mio error inval parameters.\r\n ");
        return FMIO_ERR_INVAL_PARM;
    }

    pctrl->config = *mioconfig_p;
    ret = FMioFuncInit(pctrl, FMIO_FUNC_SET_UART);
    if (ret != FT_SUCCESS)
    {
        UART_TEST_DEBUG_E("Mio initialize is error.\r\n ");
        return ERR_GENERAL;
    }

    /* load a standard configuration of uart */
    config_p = FPl011LookupConfig(1);
    if (NULL == config_p)
    {
        UART_TEST_DEBUG_E("Lookup ID is error ");
        return ERR_GENERAL;
    }

#if defined(CONFIG_TARGET_E2000) || defined(TARDIGRADE)
    FIOPadSetMioMux(id);
#endif

    memcpy(&config_value, config_p, sizeof(FPl011Config));

    config_value.base_address = FMioFuncGetAddress(pctrl, FMIO_FUNC_SET_UART);
    config_value.irq_num = FMioFuncGetIrqNum(pctrl, FMIO_FUNC_SET_UART);

    config_value.ref_clock_hz = FMIO_CLK_FREQ_HZ;
    ret = FPl011CfgInitialize(uart_p, &config_value);
    if (ret != FT_SUCCESS)
    {
        UART_TEST_DEBUG_E("Mio initialize is error ");
        return ERR_GENERAL;
    }

    ret = FPl011SetDataFormat(uart_p, format);
    if (ret != FT_SUCCESS)
    {
        UART_TEST_DEBUG_E("MioUartSetDataFormat is error ");
        return ERR_GENERAL;
    }

    /* Start Uart */
    FPl011SetOptions(uart_p, FPL011_OPTION_UARTEN | FPL011_OPTION_FIFOEN | FPL011_OPTION_RXEN | FPL011_OPTION_TXEN );

    UART_TEST_DEBUG_I("FMioTestUartInit baudrate:%d,data_bits:%d,parity:%d,stopbits:%d is ok.", format->baudrate, format->data_bits + 5, format->parity, format->stopbits + 1);
    return FT_SUCCESS;
}
#endif

FError FTestUartInit(u32 id, FPl011Format *format, FPl011 *uart_p)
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
    memcpy(&config_value, config_p, sizeof(FPl011Config)) ;

#if defined(CONFIG_TARGET_E2000) || defined(TARDIGRADE)
    FIOPadSetUartMux(id);
#endif

    ret = FPl011CfgInitialize(uart_p, &config_value);
    if (ret != FT_SUCCESS)
    {
        UART_TEST_DEBUG_E("Uart initialize is error ");
        return ERR_GENERAL;
    }

    ret = FPl011SetDataFormat(uart_p, format);
    if (ret != FT_SUCCESS)
    {
        UART_TEST_DEBUG_E("Pl011SetDataFormat is error ");
        return ERR_GENERAL;
    }

    /* Start Uart */
    FPl011SetOptions(uart_p, FPL011_OPTION_UARTEN | FPL011_OPTION_FIFOEN | FPL011_OPTION_RXEN | FPL011_OPTION_TXEN | FPL011_OPTION_DTR | FPL011_OPTION_RTS);
    UART_TEST_DEBUG_I("FTestUartInit baudrate:%d,data_bits:%d,parity:%d,stopbits:%d is ok.", format->baudrate, format->data_bits + 5, format->parity, format->stopbits + 1);
    return FT_SUCCESS;
}

/*
print hello world
*/
void FUartHelloWorld(FPl011 *uart_p)
{
    u8 HelloWorld[] = "Hello World";
    u32 i = 0;

    while (i < (sizeof(HelloWorld) - 1))
    {
        /* Transmit the data */
        i += FPl011Send(uart_p,
                        &HelloWorld[i], 1);
    }

    UART_TEST_DEBUG_I("uart_hello_world is passed ");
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

    /*
     * Data was received with an overrun error, keep the data but determine
     * what kind of errors occurred. Specific to Zynq Ultrascale+ MP.
     */
    if (event == FPL011_EVENT_RECV_ORERR)
    {
        total_received_count = event_data;
        total_error_count++;
    }
}



FError FUartIntr(FPl011 *uart_ptr)
{
    u32 intr_mask;
    int i;
    int bad_byte_count = 0;
    total_received_count = 0;/**/

    u32 cpu_id;
    GetCpuId(&cpu_id);
    InterruptSetTargetCpus(uart_ptr->config.irq_num, cpu_id);

    InterruptInstall(uart_ptr->config.irq_num, (IrqHandler)FPl011InterruptHandler, uart_ptr, "uart");
    InterruptUmask(uart_ptr->config.irq_num);
    FPl011SetHandler(uart_ptr, IntrTestHandler, NULL);
    FPl011SetRxFifoThreadhold(uart_ptr, FPL011IFLS_RXIFLSEL_1_4);
    FPl011SetTxFifoThreadHold(uart_ptr, FPL011IFLS_TXIFLSEL_1_2);

    intr_mask = (FPL011IMSC_RXIM |
                 FPL011IMSC_TXIM |
                 FPL011IMSC_RTIM |
                 FPL011IMSC_FEIM |
                 FPL011IMSC_PEIM |
                 FPL011IMSC_BEIM |
                 FPL011IMSC_OEIM);

    FPl011SetInterruptMask(uart_ptr, intr_mask);

    /* Use local loopback mode. */
    FPl011SetOperMode(uart_ptr, FPL011_OPER_MODE_LOCAL_LOOP);

    for (i = 0; i < INTR_TEST_BUFFER_SIZE; i++)
    {
        send_buffer_i[i] = (i % 26) + 'A';
        recv_buffer_i[i] = 0;
    }

    FPl011Receive(uart_ptr, recv_buffer_i, INTR_TEST_BUFFER_SIZE);
    total_error_count = 0;
    total_sent_count = FPl011Send(uart_ptr, send_buffer_i, INTR_TEST_BUFFER_SIZE);

    while ((total_error_count == 0) && ((total_sent_count != INTR_TEST_BUFFER_SIZE) || (total_received_count != INTR_TEST_BUFFER_SIZE)))
        ;

    for (i = 0; i < INTR_TEST_BUFFER_SIZE; i++)
    {
        if (recv_buffer_i[i] != send_buffer_i[i])
        {
            bad_byte_count++;
        }
    }

    FPl011SetOperMode(uart_ptr, FPL011_OPER_MODE_NORMAL);
    intr_mask ^= FPl011GetInterruptMask(uart_ptr);
    FPl011SetInterruptMask(uart_ptr, intr_mask);

    if (bad_byte_count != 0)
    {
        UART_TEST_DEBUG_E("uart_intr  is error %d \r\n", bad_byte_count);
        return ERR_GENERAL;
    }

    UART_TEST_DEBUG_I("uart_intr is ok");

    return FT_SUCCESS;
}

FError FUartNormalTest(FPl011 *uart_ptr)
{
    u32 intr_mask;
    int i;
    int bad_byte_count = 0;
	total_received_count = 0;
    u32 cpu_id;
    GetCpuId(&cpu_id);
    InterruptSetTargetCpus(uart_ptr->config.irq_num, cpu_id);
    InterruptInstall(uart_ptr->config.irq_num, (IrqHandler)FPl011InterruptHandler, uart_ptr, "uart");
    InterruptUmask(uart_ptr->config.irq_num);
	FPl011SetHandler(uart_ptr, IntrTestHandler, NULL);
	FPl011SetRxFifoThreadhold(uart_ptr,FPL011IFLS_RXIFLSEL_1_4);
    FPl011SetTxFifoThreadHold(uart_ptr,FPL011IFLS_TXIFLSEL_1_2);

    printf("base = %p, irq= %d \n", uart_ptr->config.base_address, uart_ptr->config.irq_num );

    intr_mask = (FPL011IMSC_RXIM |
				FPL011IMSC_TXIM |
				FPL011IMSC_RTIM |
				FPL011IMSC_FEIM |
				FPL011IMSC_PEIM | 
				FPL011IMSC_BEIM |
				FPL011IMSC_OEIM);

    FPl011SetInterruptMask(uart_ptr, intr_mask);

	/* Use normal mode. */
    FPl011SetOperMode(uart_ptr, FPL011_OPER_MODE_NORMAL);

    for (i = 0; i < NORMAL_TEST_BUFFER_SIZE; i++) {
		send_buffer_i[i] = (i % 26) + 'A';
		recv_buffer_i[i] = 0;
	}

    printf("uart send %c~%c characters.\n", 'A', 'A'+ NORMAL_TEST_BUFFER_SIZE-1);
    printf("uart recv begin, you can put %d characters from uart to test.\n", NORMAL_TEST_BUFFER_SIZE);
   
    FPl011Receive(uart_ptr,recv_buffer_i,NORMAL_TEST_BUFFER_SIZE);
    total_error_count = 0;
    total_sent_count = FPl011Send(uart_ptr, send_buffer_i, NORMAL_TEST_BUFFER_SIZE);
    while ((total_error_count == 0) && ((total_sent_count != NORMAL_TEST_BUFFER_SIZE) || (total_received_count != NORMAL_TEST_BUFFER_SIZE)))
    {
        
    }
    for (i = 0; i < total_received_count; i++)
    {
        printf("Received %d character = %c.\n", i, recv_buffer_i[i]);
    }
    intr_mask ^= FPl011GetInterruptMask(uart_ptr);
    FPl011SetInterruptMask(uart_ptr, intr_mask);

	return FT_SUCCESS;
}



FError FUartPolled(FPl011 *uart_ptr)
{
    int i = 0;
    u32 poll_total_send_count, recv_count, poll_bad_byte_count = 0;
    /* Use local loopback mode. */
    FPl011SetOperMode(uart_ptr, FPL011_OPER_MODE_LOCAL_LOOP);
    for (i = 0; i < POLL_TEST_BUFFER_SIZE; i++)
    {
        send_buffer_p[i] = (i % 26) + 'A';
        recv_buffer_p[i] = 0;
    }

    poll_total_send_count = FPl011Send(uart_ptr, send_buffer_p, POLL_TEST_BUFFER_SIZE);
    while (FUART_ISTRANSMITBUSY(uart_ptr->config.base_address))
        ;
    if (poll_total_send_count != POLL_TEST_BUFFER_SIZE)
    {
        UART_TEST_DEBUG_E("Polled send is error %d", poll_total_send_count);
        return ERR_GENERAL;
    }

    recv_count = 0;
    while (recv_count < POLL_TEST_BUFFER_SIZE)
    {
        recv_count += FPl011Receive(uart_ptr, &recv_buffer_p[recv_count], (POLL_TEST_BUFFER_SIZE - recv_count));
    }

    /* Verify the entire receive buffer was successfully received */
    for (i = 0; i < POLL_TEST_BUFFER_SIZE; i++)
    {
        if (recv_buffer_p[i] != send_buffer_p[i])
        {
            poll_bad_byte_count++;
        }
    }

    /* Set the UART in Normal Mode */
    FPl011SetOperMode(uart_ptr, FPL011_OPER_MODE_NORMAL);

    if (poll_bad_byte_count != 0)
    {
        UART_TEST_DEBUG_E("uart_polled recv is error ");
        return ERR_GENERAL;
    }
    UART_TEST_DEBUG_I("uart_polled is ok ");
    return ERR_SUCCESS;
}

#if defined(CONFIG_TARGET_E2000) || defined(TARDIGRADE)
/*set uart id to default config and unenable*/
FError FTestMioUartDeinit(FPl011 *uart_p)
{
    FError ret;
    FMioCtrl *pctrl = &uart_test;

    FASSERT(uart_p != NULL);

    ret = FMioFuncDeinit(pctrl);
    if (ret != FT_SUCCESS)
    {
        UART_TEST_DEBUG_E("MIO deinit is error.\r\n ");
        return ret;
    }

    /*load default farmat*/
    ret = FPl011SetDataFormat(uart_p, &format_default);
    if (ret != FT_SUCCESS)
    {
        UART_TEST_DEBUG_E("Pl011ResetDataFormat is error ");
        return ERR_GENERAL;
    }
    /* Stop Uart */
    u32 reg = 0U;
    reg &= ~(FPL011_OPTION_UARTEN | FPL011_OPTION_FIFOEN | FPL011_OPTION_RXEN | FPL011_OPTION_TXEN);
    FPl011SetOptions(uart_p, reg);
    /*set is_ready to no_ready*/
    uart_p->is_ready = 0U;
    UART_TEST_DEBUG_I("FTestUartDeinit is ok.\r\n");
    return FT_SUCCESS;
}
#endif

/*set uart id to default config and unenable*/
FError FTestUartDeinit(FPl011 *uart_p)
{
    FError ret;
    FASSERT(uart_p != NULL);
    /*load default farmat*/
    ret = FPl011SetDataFormat(uart_p, &format_default);
    if (ret != FT_SUCCESS)
    {
        UART_TEST_DEBUG_E("Pl011ResetDataFormat is error ");
        return ERR_GENERAL;
    }
    /* Stop Uart */
    u32 reg = 0U;
    reg &= ~(FPL011_OPTION_UARTEN | FPL011_OPTION_FIFOEN | FPL011_OPTION_RXEN | FPL011_OPTION_TXEN | FPL011_OPTION_DTR | FPL011_OPTION_RTS);
    FPl011SetOptions(uart_p, reg);
    /*set is_ready to no_ready*/
    uart_p->is_ready = 0U;
    UART_TEST_DEBUG_I("FTestUartDeinit is ok.\r\n");
    return FT_SUCCESS;
}

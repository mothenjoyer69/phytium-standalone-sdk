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
 * FilePath: uart_intr.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:47:21
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */


#include "fpl011.h"
#include "fpl011_hw.h"
#include "interrupt.h"
#include "ft_error_code.h"
#include "ft_debug.h"
#include "fsleep.h"
#include "parameters.h"
#include "ft_debug.h"
#include <string.h>

#define INTR_TEST_DEBUG_TAG "INTR_TEST"

#define INTR_TEST_DEBUG_I(format, ...) FT_DEBUG_PRINT_I(INTR_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define INTR_TEST_DEBUG_W(format, ...) FT_DEBUG_PRINT_W(INTR_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define INTR_TEST_DEBUG_E(format, ...) FT_DEBUG_PRINT_E(INTR_TEST_DEBUG_TAG, format, ##__VA_ARGS__)

/*
 * The following constant controls the length of the buffers to be sent
 * and received with the UART,This parameter should be guaranteed to trigger an interrupt
 */
#define TEST_BUFFER_SIZE	60

/*
 * The following buffers are used in this example to send and receive data
 * with the UART.
 */
static u8 send_buffer[TEST_BUFFER_SIZE];	/* Buffer for Transmitting Data */
static u8 recv_buffer[TEST_BUFFER_SIZE];	/* Buffer for Receiving Data */

/*
 * The following counters are used to determine when the entire buffer has
 * been sent and received.
 */
volatile int total_received_count;
volatile int total_sent_count;
int total_error_count;

static void IntrTestHandler(void *args, u32 event, u32 event_data)
{
    /* All of the data has been sent */
	if (event == FPL011_EVENT_SENT_DATA) {
		total_sent_count = event_data;
	}

	/* All of the data has been received */
	if (event == FPL011_EVENT_RECV_DATA) {
		total_received_count = event_data;
	}
	/*
	 * Data was received, but not the expected number of bytes, a
	 * timeout just indicates the data stopped for 8 character times
	 */
	if (event == FPL011_EVENT_RECV_TOUT) {
		total_received_count = event_data;
	}

	/*
	 * Data was received with an error, keep the data but determine
	 * what kind of errors occurred
	 */
	if (event == FPL011_EVENT_RECV_ERROR) {
		total_received_count = event_data;
		total_error_count++;
	}

	/*
	 * Data was received with an parity or frame or break error, keep the data
	 * but determine what kind of errors occurred. Specific to Zynq Ultrascale+
	 * MP.
	 */
	if (event == FPL011_EVENT_PARE_FRAME_BRKE) {
		total_received_count = event_data;
		total_error_count++;
	}

	/*
	 * Data was received with an overrun error, keep the data but determine
	 * what kind of errors occurred. Specific to Zynq Ultrascale+ MP.
	 */
	if (event == FPL011_EVENT_RECV_ERROR) {
		total_received_count = event_data;
		total_error_count++;
	}
}



FError UartIntr(FPl011 *uart_p)
{
    u32 intr_mask;
    int i;
    int bad_byte_count = 0;
    InterruptInstall(uart_p->config.irq_num, (IrqHandler)FPl011InterruptHandler, uart_p, "uart");
    InterruptUmask(uart_p->config.irq_num);
	FPl011SetHandler(uart_p, IntrTestHandler, NULL);
	FPl011SetRxFifoThreadhold(uart_p,FPL011IFLS_RXIFLSEL_1_4);
    FPl011SetTxFifoThreadHold(uart_p,FPL011IFLS_TXIFLSEL_1_2);

    intr_mask = (FPL011IMSC_RXIM |
				FPL011IMSC_TXIM |
				FPL011IMSC_RTIM |
				FPL011IMSC_FEIM |
				FPL011IMSC_PEIM | 
				FPL011IMSC_BEIM |
				FPL011IMSC_OEIM);

    FPl011SetInterruptMask(uart_p,intr_mask);

	/* Use local loopback mode. */
	FPl011SetOperMode(uart_p, FPL011_OPER_MODE_LOCAL_LOOP);

    for (i = 0; i < TEST_BUFFER_SIZE; i++) {
		send_buffer[i] = (i % 26) + 'A';
		recv_buffer[i] = 0;
	}

    FPl011Receive(uart_p,recv_buffer,TEST_BUFFER_SIZE);
	total_sent_count = FPl011Send(uart_p, send_buffer, TEST_BUFFER_SIZE);

	while ((total_error_count == 0) && ((total_sent_count != TEST_BUFFER_SIZE)|| (total_received_count != TEST_BUFFER_SIZE)))
		;
		
	for (i = 0; i < TEST_BUFFER_SIZE; i++)
	{
        if (recv_buffer[i] != send_buffer[i]) {
			bad_byte_count++;
		}
    }

    FPl011SetOperMode(uart_p, FPL011_OPER_MODE_NORMAL);
	FPl011SetInterruptMask(uart_p,~intr_mask);

    if (bad_byte_count != 0) {
		INTR_TEST_DEBUG_E("uart_intr  is error %d \r\n",bad_byte_count);	
		return ERR_GENERAL;
	}
	
	INTR_TEST_DEBUG_I("uart_intr is ok");

	return FT_SUCCESS;
}
/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-10-19 13:42:58
 * @LastEditTime: 2021-10-26 15:47:11
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include "fpl011.h"
#include "fpl011_hw.h"
#include "ft_error_code.h"
#include "ft_debug.h"
#include "parameters.h"
#include "ft_debug.h"
#include <string.h>

#define POLLED_TEST_DEBUG_TAG "POLLED_TEST"

#define POLLED_TEST_DEBUG_I(format, ...) FT_DEBUG_PRINT_I(POLLED_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define POLLED_TEST_DEBUG_W(format, ...) FT_DEBUG_PRINT_W(POLLED_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define POLLED_TEST_DEBUG_E(format, ...) FT_DEBUG_PRINT_E(POLLED_TEST_DEBUG_TAG, format, ##__VA_ARGS__)


#define TEST_BUFFER_SIZE	10
/*
 * The following buffers are used in this example to send and receive data
 * with the UART.
 */
static u8 send_buffer[TEST_BUFFER_SIZE];	/* Buffer for Transmitting Data */
static u8 recv_buffer[TEST_BUFFER_SIZE];	/* Buffer for Receiving Data */


FError UartPolled(FPl011 *uart_p)
{
    int i = 0;
    u32 total_send_count ,recv_count,bad_byte_count = 0;
    /* Use local loopback mode. */
    FPl011SetOperMode(uart_p, FPL011_OPER_MODE_LOCAL_LOOP);
    for (i = 0; i < TEST_BUFFER_SIZE; i++)
    {
        send_buffer[i] = (i % 26) + 'A';
        recv_buffer[i] = 0;
    }
    
    total_send_count = FPl011Send(uart_p, send_buffer, TEST_BUFFER_SIZE);
    while (FUART_ISTRANSMITBUSY(uart_p->config.base_address))
        ;
    if(total_send_count != TEST_BUFFER_SIZE)
    {
        POLLED_TEST_DEBUG_E("Polled send is error %d",total_send_count);
        return ERR_GENERAL;
    }

    recv_count = 0;
    while (recv_count < TEST_BUFFER_SIZE)
    {
        recv_count += FPl011Receive(uart_p,&recv_buffer[recv_count],(TEST_BUFFER_SIZE - recv_count));
    }

    /* Verify the entire receive buffer was successfully received */
    for (i = 0; i < TEST_BUFFER_SIZE;i++)
    {
        if(recv_buffer[i] != send_buffer[i])
        {
            bad_byte_count++;
        }
    }
    
    /* Set the UART in Normal Mode */
    FPl011SetOperMode(uart_p, FPL011_OPER_MODE_NORMAL);

    if(bad_byte_count != 0)
    {
        POLLED_TEST_DEBUG_E("uart_polled recv is error ");
        return ERR_GENERAL;
    }
    POLLED_TEST_DEBUG_I("uart_polled is ok ");
    return ERR_SUCCESS;
}
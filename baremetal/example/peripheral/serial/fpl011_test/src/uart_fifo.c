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
 * FilePath: uart_fifo.c
 * Date: 2023-02-06 09:39:10
 * LastEditTime: 2023-02-06 09:39:10
 * Description:  This file is for E2000 fifo deep and interrupt test
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0  liushengming 2023/02/14 init
 */
#include <string.h>
#include "ftypes.h"
#include "fpl011.h"
#include "stdio.h"
#include "fdebug.h"
#include "ferror_code.h"
#include "fparameters.h"
#include "uart_test.h"
#include "fpl011_hw.h"
#include "finterrupt.h"
#include "fsleep.h"
#include "fcpu_info.h"
#include "sdkconfig.h"

#define INTR_RX_BUFFER_SIZE   50
#define INTR_TX_BUFFER_SIZE   16

#define UART_TEST_DEBUG_TAG "UART_FIFO"

#define UART_TEST_DEBUG_I(format, ...) FT_DEBUG_PRINT_I(UART_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define UART_TEST_DEBUG_W(format, ...) FT_DEBUG_PRINT_W(UART_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define UART_TEST_DEBUG_E(format, ...) FT_DEBUG_PRINT_E(UART_TEST_DEBUG_TAG, format, ##__VA_ARGS__)

volatile int fifo_sent_count;
volatile u32 intr_times;
/*
 * The following buffers are used in this example to send and receive data
 * with the UART.
 */
static u8 send_buffer_i[INTR_TX_BUFFER_SIZE]; /*intr Buffer for Transmitting Data */
static u8 recv_buffer_i[INTR_RX_BUFFER_SIZE]; /*intr Buffer for Receiving Data */

void FPl011InterruptHandlerFifoDemo(s32 vector, void *param)
{
    intr_times++;
    UART_TEST_DEBUG_I("Intr times:%d.",intr_times);
    FPl011InterruptHandler(vector, param);
}

static void IntrTestHandler(void *args, u32 event, u32 event_data)
{
    /* All of the data has been sent */
    if (event == FPL011_EVENT_SENT_DATA)
    {
        fifo_sent_count = event_data;
        UART_TEST_DEBUG_I("All of the data has been sent.");
    }

    /* All of the data has been received */
    if (event == FPL011_EVENT_RECV_DATA)
    {
        UART_TEST_DEBUG_I("All of the data has been received.");
    }
}

/**
 * @name: FTestUartTestRxFifo
 * @msg: 测试fifo接收阈值与中断触发的关系
 * @return {*}
 * @param {FPl011} *uart_ptr
 * @param {u8} fifo_level 设置fifo阈值深度
 */
void FTestUartTestRxFifo(FPl011 *uart_ptr,u8 fifo_level)
{
    u32 intr_mask;
    u32 reg = 0U;
    u32 i;
    u32 cpu_id;
    intr_times = 0;
    for (i = 0; i < INTR_RX_BUFFER_SIZE; i++)
    {
        recv_buffer_i[i] = 0;
    }
    
    for (i = 1; i < INTR_RX_BUFFER_SIZE - 1; i++)
    {
        send_buffer_i[i] = 'A' + i -1;
    }
    send_buffer_i[0] = 0x01;
    send_buffer_i[INTR_RX_BUFFER_SIZE-1] = 0xff;

    GetCpuId(&cpu_id);
    InterruptSetTargetCpus(uart_ptr->config.irq_num, cpu_id);
    InterruptInstall(uart_ptr->config.irq_num, (IrqHandler)FPl011InterruptHandlerFifoDemo, uart_ptr, "uart");
    InterruptUmask(uart_ptr->config.irq_num);
    FPl011SetHandler(uart_ptr, IntrTestHandler, NULL);

    intr_mask = (FPL011IMSC_RXIM);
    FPl011SetInterruptMask(uart_ptr, intr_mask);

    if (fifo_level == 1)
    {
        printf("Set fifo level:1/8 full.\r\n");
        FPl011SetSpecificOptions(uart_ptr,FPL011_OPTION_FIFOEN);
        FPl011SetRxFifoThreadhold(uart_ptr, FPL011IFLS_RXIFLSEL_1_8);
    }
    else if (fifo_level == 2)
    {
        printf("Set fifo level:1/4 full.\r\n");
        FPl011SetSpecificOptions(uart_ptr,FPL011_OPTION_FIFOEN);
        FPl011SetRxFifoThreadhold(uart_ptr, FPL011IFLS_RXIFLSEL_1_4);
    }
    else if (fifo_level == 3)
    {
        printf("Set fifo level:1/2 full.\r\n");
        FPl011SetSpecificOptions(uart_ptr,FPL011_OPTION_FIFOEN);
        FPl011SetRxFifoThreadhold(uart_ptr, FPL011IFLS_RXIFLSEL_1_2);
    }
    else if (fifo_level == 4)
    {
        printf("Set fifo level:3/4 full.\r\n");
        FPl011SetSpecificOptions(uart_ptr,FPL011_OPTION_FIFOEN);
        FPl011SetRxFifoThreadhold(uart_ptr, FPL011IFLS_RXIFLSEL_3_4);
    }
    else if (fifo_level == 5)
    {
        printf("Set fifo level:7/8 full.\r\n");
        FPl011SetSpecificOptions(uart_ptr,FPL011_OPTION_FIFOEN);
        FPl011SetRxFifoThreadhold(uart_ptr, FPL011IFLS_RXIFLSEL_7_8);
    }
    else/* close fifo,根据上次设定的深度阈值触发中断 */
    {
        printf("Close fifo.\r\n");
        FPl011ClearSpecificOptions(uart_ptr, FPL011_OPTION_FIFOEN);
    }

    /* Use normal mode,flush the transmit FIFO,then enable FIFO,enable uart. */
    FPl011SetOperMode(uart_ptr, FPL011_OPER_MODE_LOCAL_LOOP);
    
    FPl011Receive(uart_ptr, recv_buffer_i, INTR_RX_BUFFER_SIZE);
    
    printf("Waiting message coming in...\r\n");

    i = 0;
    while (0 == (INTR_RX_BUFFER_SIZE - uart_ptr->receive_buffer.remaining_bytes))
    {
        FPl011Send(uart_ptr,&send_buffer_i[i],1);
        if (i >= (sizeof(send_buffer_i)))
        {
            i = 0;
        }
        i++;
    } /* 注意此处数据并未接收完，仅仅是测试fifo阈值触发到接收中断，收到的字节数 */
    printf("remaining_bytes:%d.\r\n", (INTR_RX_BUFFER_SIZE - uart_ptr->receive_buffer.remaining_bytes));
    /*Now in the interrupt*/
    for (i = 0; i < (INTR_RX_BUFFER_SIZE - uart_ptr->receive_buffer.remaining_bytes); i++)
    {
        printf(" rev buff:%c.\r\n",recv_buffer_i[i]);
    }
    intr_mask ^= FPl011GetInterruptMask(uart_ptr);
    FPl011SetInterruptMask(uart_ptr, intr_mask);

    return;
}

/**
 * @name: FTestUartTestTxFifo
 * @msg: 测试fifo发送阈值与中断触发的关系
 * @return {*}
 * @param {FPl011} *uart_ptr
 * @param {u8} fifo_level 设置fifo阈值深度
 */
void FTestUartTestTxFifo(FPl011 *uart_ptr,u8 fifo_level)
{
    u32 intr_mask;
    u32 reg = 0U;
    u32 i;
    u32 cpu_id;
    u32 send_num;
    intr_times = 0;
    GetCpuId(&cpu_id);
    InterruptSetTargetCpus(uart_ptr->config.irq_num, cpu_id);
    InterruptInstall(uart_ptr->config.irq_num, (IrqHandler)FPl011InterruptHandlerFifoDemo, uart_ptr, "uart");
    InterruptUmask(uart_ptr->config.irq_num);
    FPl011SetHandler(uart_ptr, IntrTestHandler, NULL);

    intr_mask = (FPL011IMSC_TXIM);
    FPl011SetInterruptMask(uart_ptr, intr_mask);

    if (fifo_level == 1)/* fifo */
    {
        printf("Set fifo level:1/8 full.\r\n");
        FPl011SetSpecificOptions(uart_ptr,FPL011_OPTION_FIFOEN);
        FPl011SetTxFifoThreadHold(uart_ptr, FPL011IFLS_TXIFLSEL_1_8);
    }
    else if (fifo_level == 2)
    {
        printf("Set fifo level:1/4 full.\r\n");
        FPl011SetSpecificOptions(uart_ptr,FPL011_OPTION_FIFOEN);
        FPl011SetTxFifoThreadHold(uart_ptr, FPL011IFLS_TXIFLSEL_1_4);
    }
    else if (fifo_level == 3)
    {
        printf("Set fifo level:1/2 full.\r\n");
        FPl011SetSpecificOptions(uart_ptr,FPL011_OPTION_FIFOEN);
        FPl011SetTxFifoThreadHold(uart_ptr, FPL011IFLS_TXIFLSEL_1_2);
    }
    else if (fifo_level == 4)
    {
        printf("Set fifo level:3/4 full.\r\n");
        FPl011SetSpecificOptions(uart_ptr,FPL011_OPTION_FIFOEN);
        FPl011SetTxFifoThreadHold(uart_ptr, FPL011IFLS_TXIFLSEL_3_4);
    }
    else if (fifo_level == 5)
    {
        printf("Set fifo level:7/8 full.\r\n");
        FPl011SetSpecificOptions(uart_ptr,FPL011_OPTION_FIFOEN);
        FPl011SetTxFifoThreadHold(uart_ptr, FPL011IFLS_TXIFLSEL_7_8);
    }
    else/* close fifo */
    {
        printf("Close fifo.\r\n");
        FPl011ClearSpecificOptions(uart_ptr, FPL011_OPTION_FIFOEN);/*关闭fifo，打开中断，不推荐使用FPl011Send函数，选择FPl011BlockSend阻塞发送接口*/
    }
    

    for (i = 1; i < INTR_TX_BUFFER_SIZE - 1; i++)
    {
        send_buffer_i[i] = 'A' + i -1;
    }
    send_buffer_i[0] = 0x01;
    send_buffer_i[INTR_TX_BUFFER_SIZE-1] = 0xff;
    
    send_num = FPl011Send(uart_ptr, send_buffer_i, INTR_TX_BUFFER_SIZE);

    /* 等待填入FIFO的数据慢慢发送到触发阈值位置一下，会发现发送完成的回调函数打印，建议测试 INTR_TX_BUFFER_SIZE = FIFO_LEVEL(阈值字节数) + 2(高出阈值的字节数) */
    while (fifo_sent_count != INTR_TX_BUFFER_SIZE && send_num < INTR_TX_BUFFER_SIZE)
    ; /*wait send ok in interrupt handle function*/

    printf("send_num:%d.\r\n",send_num);/* 中断前发送的字节数 */
    printf("remaining_bytes:%d.\r\n", uart_ptr->send_buffer.remaining_bytes);

    intr_mask ^= FPl011GetInterruptMask(uart_ptr);
    FPl011SetInterruptMask(uart_ptr, intr_mask);

    return;
}

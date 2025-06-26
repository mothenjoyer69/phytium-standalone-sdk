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
 * FilePath: serial_msg_example.c
 * Created Date: 2024-10-17 16:32:35
 * Last Modified: 2025-06-09 16:34:48
 * Description:  This file is for
 * 
 * Modify History:
 *  Ver      Who        Date               Changes
 * -----  ----------  --------  ---------------------------------
 *  1.0     LiuSM     2024-10-17   first version
 */

#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#include "fio_mux.h"
#include "fuart_msg.h"
#include "fuart_msg_hw.h"
#include "fdebug.h"
#include "fsleep.h"

#define FUART_DEBUG_TAG "MSG_POLL_TEST"
#define FUART_ERROR(format, ...)   FT_DEBUG_PRINT_E(FUART_DEBUG_TAG, format, ##__VA_ARGS__)
#define FUART_WARN(format, ...)   FT_DEBUG_PRINT_W(FUART_DEBUG_TAG, format, ##__VA_ARGS__)
#define FUART_INFO(format, ...)    FT_DEBUG_PRINT_I(FUART_DEBUG_TAG, format, ##__VA_ARGS__)

#define FUART_DUMPER(base_addr, reg_off, reg_name) \
    FUART_INFO("\t\t[%s]@0x%x\t=\t0x%x", reg_name, (reg_off), FUART_READREG32((base_addr), (reg_off)))
/************************** Constant Definitions *****************************/
FUartMsgFormat format_default_msg =
{
    .baudrate = FUART_MSG_DEFAULT_BAUDRATE,
    .data_bits = FUART_FORMAT_WORDLENGTH_8BIT,
    .parity = FUART_FORMAT_NO_PARITY,
    .stopbits = FUART_FORMAT_1_STOP_BIT
};
/**************************** Type Definitions *******************************/
/* data structure used in example */

/************************** Variable Definitions *****************************/
/* variables used in example */

/***************** Macros (Inline Functions) Definitions *********************/
#define POLL_TEST_BUFFER_SIZE   840 /* 单次突发传输的最大长度为840 */
#define TIMEOUT_MS 10000
/************************** Constant Definitions *****************************/
static u8 send_buffer_p[POLL_TEST_BUFFER_SIZE]; /*poll Buffer for Transmitting Data */
static u8 recv_buffer_p[POLL_TEST_BUFFER_SIZE]; /*poll Buffer for Receiving Data */
static volatile u32 test_count = 0;
/************************** Function Prototypes ******************************/
/******************************* Functions ***********************************/
static FError FSerialPolled(FUartMsg *uart_ptr)
{
    int i = 0;
    u32 poll_total_send_count, recv_count, poll_bad_byte_count = 0;
    u32 timeout = TIMEOUT_MS; /*由传输的波特率与传输数据量决定，与fsleep_millisec构成等待1000ms超时时间*/

    for (i = 0; i < test_count; i++)
    {
        send_buffer_p[i] = (i % 26) + 'A';
        recv_buffer_p[i] = 0;
    }
    poll_total_send_count = FUartMsgSend(uart_ptr, send_buffer_p, test_count);
    if (poll_total_send_count != test_count)
    {
        printf("Polled send is error %d != %d !\n", poll_total_send_count, test_count);
        return ERR_GENERAL;
    }

    recv_count = 0;
    while (recv_count < test_count)
    {
        recv_count += FUartMsgReceive(uart_ptr, &recv_buffer_p[recv_count], (test_count - recv_count));
        if (--timeout == 0)
        {
            break;
        }
        fsleep_millisec(1);     
    }
    printf("send_count:0d%d,recv_count:0d%d.\r\n",poll_total_send_count,recv_count);
    FUartMsgStopRx(&uart_ptr->config.msg);
    FUartMsgStopTx(&uart_ptr->config.msg);
    if(timeout == 0)
    {
        printf("RX timeout! \r\n");
        return ERR_GENERAL;
    }
    /* Verify the entire receive buffer was successfully received */
    for (i = 0; i < test_count; i++)
    {
        if (recv_buffer_p[i] != send_buffer_p[i])
        {
            poll_bad_byte_count++;
            printf("recv_buffer_p[%d] = 0x%x, send_buffer_p[%d] = 0x%x.\r\n", i, recv_buffer_p[i], i, send_buffer_p[i]);
        }
    }

    if (poll_bad_byte_count != 0)
    {
        printf("FSerialPoll is wrong!\n");
        return ERR_GENERAL;
    }
    printf("FSerialPoll is ok.\n");

    return ERR_SUCCESS;
}

static FError FSerialPollInit(u32 id, FUartMsgFormat *format, FUartMsg *uart_p)
{
    FUartMsgConfig config_value;
    const FUartMsgConfig *config_p;
    u8 modem;
    FError ret;
    config_p = FUartMsgLookupConfig(id);
    if (NULL == config_p)
    {
        printf("Lookup ID is error!\n");
        return ERR_GENERAL;
    }
    memcpy(&config_value, config_p, sizeof(FUartMsgConfig));
    /*init iomux*/
    FIOMuxInit();
    FIOPadSetUartMux(FUART2_MSG_ID);

    ret = FUartMsgCfgInitialize(uart_p, &config_value);
    if (ret != FT_SUCCESS)
    {
        printf("Uart initialize is error!\n");
        return ERR_GENERAL;
    }

    ret = FUartMsgSetDataFormat(&(uart_p->config.msg), format);
    if (ret != FT_SUCCESS)
    {
        printf("UartSetDataFormat is error!\n");
        return ERR_GENERAL;
    }

    /* set UART */
    modem = FUartMsgSetStartUp(uart_p);
    printf("modem:%d\n", modem);
    return FT_SUCCESS;
}

static FError FSerialPollDeinit(FUartMsg *uart_p)
{
    FError ret;
    FASSERT(uart_p != NULL);

    /* load default farmat */
    ret = FUartMsgSetDataFormat(&(uart_p->config.msg), &format_default_msg);
    if (ret != FT_SUCCESS)
    {
        printf("UartResetDataFormat is error!\n");
        return ERR_GENERAL;
    }

    /* stop UART */
    FUartMsgSetShutdown(uart_p);
    FIOMuxDeInit();
    /* set is_ready to no_ready */
    uart_p->is_ready = 0U;
    printf("FSerialPollDeinit is ok.\r\n");
    return FT_SUCCESS;
}

/* function of serial polled loopback mode example */
int FSerialMsgPollExample()
{
    int ret = 0;
    FUartMsg uart_p;
    FUartMsgFormat format =
    {
        .baudrate = FUART_MSG_DEFAULT_BAUDRATE,
        .data_bits = FUART_FORMAT_WORDLENGTH_8BIT,
        .parity = FUART_FORMAT_NO_PARITY,
        .stopbits = FUART_FORMAT_1_STOP_BIT
    };
    memset(&uart_p, 0, sizeof(FUartMsg));

    for ( test_count = POLL_TEST_BUFFER_SIZE; test_count < POLL_TEST_BUFFER_SIZE + 1 ; test_count++)
    {
        /* init instance */
        ret = FSerialPollInit(FUART2_MSG_ID, &format, &uart_p);
        if (ret != FT_SUCCESS)
        {
            printf("FSerialPollInit uart_id :%d is error!\n",FUART2_MSG_ID);
            break;
        }
        /* poll mode enable */
        ret = FSerialPolled(&uart_p);
        if (ret != FT_SUCCESS)
        {
            FUART_ERROR("FSerialPolled uart_id :%d is error!\n",FUART2_MSG_ID);
        }

        /* deinit instance */
        ret = FSerialPollDeinit(&uart_p);
        memset(&uart_p, 0, sizeof(FUartMsg));
        if (ret != FT_SUCCESS)
        {
            printf("FSerialPollDeinit uart_id :%d is error!\n",FUART2_MSG_ID);
            break;
        }
        fsleep_millisec(100);
    }
    /* print message on example run result */
    if (0 == ret)
    {
        printf("%s@%d: Serial poll example [success].\r\n", __func__, __LINE__);
    }
    else
    {
        printf("%s@%d: Serial poll example [failure].\r\n", __func__, __LINE__);
    }

    return 0;
}

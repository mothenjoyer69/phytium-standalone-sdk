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
 * FilePath: serial_msg_example_intr.c
 * Created Date: 2024-10-17 16:32:35
 * Last Modified: 2025-06-09 16:37:42
 * Description:  This file is for
 * 
 * Modify History:
 *  Ver      Who        Date               Changes
 * -----  ----------  --------  ---------------------------------
 *  1.0     LiuSM     2024-10-28   first version
 */

#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#include "fio_mux.h"
#include "serial_msg_example_intr.h"
#include "fuart_msg.h"
#include "fuart_msg_hw.h"
#include "fdebug.h"

#define FUART_DEBUG_TAG "MSG_INTR_TEST"
#define FUART_ERROR(format, ...)   FT_DEBUG_PRINT_E(FUART_DEBUG_TAG, format, ##__VA_ARGS__)
#define FUART_WARN(format, ...)   FT_DEBUG_PRINT_W(FUART_DEBUG_TAG, format, ##__VA_ARGS__)
#define FUART_INFO(format, ...)    FT_DEBUG_PRINT_I(FUART_DEBUG_TAG, format, ##__VA_ARGS__)

#define FUART_DUMPER(base_addr, reg_off, reg_name) \
    FUART_INFO("\t\t[%s]@0x%x\t=\t0x%x", reg_name, (reg_off), FUART_READREG32((base_addr), (reg_off)))
/************************** Constant Definitions *****************************/
FUartMsgFormat format_default_intr =
{
    .baudrate = FUART_MSG_DEFAULT_BAUDRATE,
    .data_bits = FUART_FORMAT_WORDLENGTH_8BIT,
    .parity = FUART_FORMAT_NO_PARITY,
    .stopbits = FUART_FORMAT_1_STOP_BIT
};
/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/

/***************** Macros (Inline Functions) Definitions *********************/
#define INTR_TEST_BUFFER_SIZE   10000
#define TIMEOUT_MS 10000
/************************** Constant Definitions *****************************/
static u8 send_buffer_i[INTR_TEST_BUFFER_SIZE]; /*intr Buffer for Transmitting Data */
static u8 recv_buffer_i[INTR_TEST_BUFFER_SIZE]; /*intr Buffer for Receiving Data */
static volatile int total_received_count;
static volatile int total_sent_count;
static volatile int total_error_count;
static volatile int modem_status;
static volatile u32 test_count = 0;
/************************** Function Prototypes ******************************/
/******************************* Functions ***********************************/
static void IntrTestHandler(void *args, u32 event, u32 event_data)
{
    /* All of the data has been sent */
    if (event == FUART_EVENT_SENT_DATA)
    {
        total_sent_count = event_data;
        printf("send data:%d.\r\n",event_data);/*可以根据需要注释*/
    }
    /* All of the data has been received */
    if (event == FUART_EVENT_RECV_DATA)
    {
        total_received_count = event_data;
        printf("recv data:%d.\r\n",event_data);/*可以根据需要注释*/
    }
    if (event == FUART_EVENT_MODEM)
    {
        modem_status = event_data;
    }
}

static FError FSerialIntr(FUartMsg *uart_ptr)
{
    // u32 intr_mask = INTR_MASK_ALL;
    int i;
    int bad_byte_count = 0;
    total_received_count = 0;
    u32 timeout = TIMEOUT_MS; /*由传输的波特率与传输数据量决定，与fsleep_millisec构成等待1000ms超时时间*/
    u32 cpu_id;
    GetCpuId(&cpu_id);
    InterruptSetTargetCpus(uart_ptr->config.irq_num, cpu_id);

    InterruptInstall(uart_ptr->config.irq_num, (IrqHandler)FUartMsgInterruptHandler, uart_ptr, "uart");
    InterruptUmask(uart_ptr->config.irq_num);
    FUartMsgSetHandler(uart_ptr, IntrTestHandler, NULL);

    FUartMsgEnableInterrups(uart_ptr);
    
    for (i = 0; i < test_count; i++)
    {
        send_buffer_i[i] = (i % 26) + 'A';
        recv_buffer_i[i] = 0;
    }

    FUartMsgReceive(uart_ptr, recv_buffer_i, test_count);
    total_error_count = 0;
    total_sent_count = FUartMsgSend(uart_ptr, send_buffer_i, test_count);

    while ((total_error_count == 0) && ((total_sent_count != test_count) || (total_received_count != test_count)))
    {
        if (--timeout == 0)
        {
            break;
        }
        fsleep_millisec(1);
    }
    printf("send_count:0d%d,recv_count:0d%d.\r\n",total_sent_count,total_received_count);
    FUartMsgStopRx(&uart_ptr->config.msg);
    FUartMsgStopTx(&uart_ptr->config.msg);
    if(timeout == 0)
    {
        printf("timeout! \r\n");
        //return ERR_GENERAL;
    }
    for (i = 0; i < test_count; i++)
    {
        if (recv_buffer_i[i] != send_buffer_i[i])
        {
            bad_byte_count++;
            printf("recv_buffer_i[%d] = 0x%x, send_buffer_i[%d] = 0x%x.\r\n", i, recv_buffer_i[i], i, send_buffer_i[i]);
        }
    }
    InterruptMask(uart_ptr->config.irq_num);
    FUartMsgInterruptDisable(uart_ptr);
    if (bad_byte_count != 0)
    {
        printf("FSerialIntr is wrong, the bad_byte_count is %d.\r\n", bad_byte_count);
        return ERR_GENERAL;
    }

    printf("FSerialIntr is ok.\n");

    return FT_SUCCESS;
}

static FError FSerialIntrInit(u32 id, FUartMsgFormat *format, FUartMsg *uart_p)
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
    memcpy(&config_value, config_p, sizeof(FUartMsgConfig)) ;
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

static FError FSerialIntrDeinit(FUartMsg *uart_p)
{
    FError ret;
    FASSERT(uart_p != NULL);

    /* load default farmat */
    ret = FUartMsgSetDataFormat(&(uart_p->config.msg), &format_default_intr);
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
    printf("FSerialIntrDeinit is ok.\r\n");
    return FT_SUCCESS;
}  

/* function of serial intr loopback mode example */
int FSerialMsgIntrExample()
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

    for (test_count = INTR_TEST_BUFFER_SIZE; test_count < INTR_TEST_BUFFER_SIZE + 1 ; test_count++)
    {
        /* init process */
        ret = FSerialIntrInit(FUART2_MSG_ID, &format, &uart_p);
        if (ret != FT_SUCCESS)
        {
            printf("FSerialIntrInit uart_id :%d is error!\n",FUART2_MSG_ID);
            break;
        }
        /* intr mode enable */
        ret = FSerialIntr(&uart_p);
        if (ret != FT_SUCCESS)
        {
            FUART_ERROR("FSerialIntr uart_id :%d is error!\n",FUART2_MSG_ID);
        }
        /* deinit process */
        ret = FSerialIntrDeinit(&uart_p);
        memset(&uart_p, 0, sizeof(FUartMsg));
        if (ret != FT_SUCCESS)
        {
            printf("FSerialIntrDeinit uart_id :%d is error!\n",FUART2_MSG_ID);
            break;
        }
    }
    
    if (0 == ret)
    {
        printf("%s@%d: Serial intr example [success].\r\n", __func__, __LINE__);
    }
    else
    {
        printf("%s@%d: Serial intr example [failure].\r\n", __func__, __LINE__);
    }

    return ret;
}

/*
 * Copyright (C) 2025, Phytium Technology Co., Ltd.   All Rights Reserved.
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
 * FilePath: can_spi_intr_loopback_mode_example.c
 * Date: 2025-02-24 14:53:42
 * LastEditTime: 2022-03-31 17:46:03
 * Description:  This file is for can spi intr loopback mode example function implementation.
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   liyilun   2025/3/31   first release
 */


/***************************** Include Files ​*********************************/
#include <stdio.h>
#include <string.h>
#include "ftypes.h"
#include "fdebug.h"
#include "fparameters.h"
#include "fcanspi.h"
#include "fmcp2515.h"
#include "fsleep.h"

/************************** Constant Definitions ​****************************/
#define TEST_CAN_ID        0x123
#define TEST_DATA_LENGTH   8
#define RETRY_COUNT        1000000  // 增大超时计数应对异步操作

/**************************** Type Definitions ​*******************************/
enum
{
    TEST_PASS = 0,
    TEST_FAIL = 1
};

/***************** Macros (Inline Functions) Definitions ​*********************/
#define CAN_INTR_TEST_DEBUG_TAG "CAN_INTR_TEST"
#define CAN_TEST_ERROR(format, ...) FT_DEBUG_PRINT_E(CAN_INTR_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define CAN_TEST_INFO(format, ...)  FT_DEBUG_PRINT_I(CAN_INTR_TEST_DEBUG_TAG, format, ##__VA_ARGS__)

/************************** Static Variables ​*********************************/

static FCanSpiMsg g_tx_msg;
static volatile int test_complete = 0;
static volatile int test_result = TEST_FAIL;

/************************** Function Prototypes ​*****************************/
static void InitCanMessage(FCanSpiMsg *msg, u8 id_type, u32 id, u8 dlc);
static int CompareCanMessages(const FCanSpiMsg *msg1, const FCanSpiMsg *msg2);
static void TestRxCallback(FCanSpiMsg *rx_msg);

/************************** Function Implementation ​*************************/
int FCanSpiInterruptModeExample(void)
{
    FError ret;
    int timeout;

    test_complete = 0;
    test_result = TEST_FAIL;

    /* Step 1: Initialize CAN controller */
    ret = FCanSpiInitialize();
    if (ret != FCANSPI_SUCESS) {
        CAN_TEST_ERROR("CAN controller init failed: 0x%x", ret);
        return TEST_FAIL;
    }

    /* Step 2: Configure loopback mode */
    FMcp2515WriteByte(FMCP2515_CANCTRL, FMCP2515_CANCTRL_REQOP_LOOPBACK);  // 设置环回模式

    /* Step 3: 注册中断回调 */
    FCanSpiSetupInterrupt(TestRxCallback);

    /* Step 4: 准备测试消息 */
    InitCanMessage(&g_tx_msg, FCANSPI_STANDARD_ID_TYPE, TEST_CAN_ID, TEST_DATA_LENGTH);
    printf("Send CAN message ID:0x%03X, DLC:%d", 
                 g_tx_msg.frame.id, g_tx_msg.frame.dlc);

    /* Step 5: 发送测试消息 */
    if (!FCanSpiTransmit(&g_tx_msg)) {
        CAN_TEST_ERROR("CAN transmission failed");
        test_result =  TEST_FAIL;
        goto exit;
    }

    /* Step 6: 等待回调完成或超时 */
    timeout = RETRY_COUNT;
    while ((!test_complete) && (--timeout > 0))
    {
        fsleep_microsec(10);
    };

    FCanSpiIntrEnable(FALSE);  // 关闭中断

    for(int i = 0; i < g_tx_msg.frame.dlc; i++)
    {
        printf("%02X ", g_tx_msg.frame.data[i]);
    }
    printf("\r\n");
    if (timeout <= 0) {
        CAN_TEST_ERROR("Test timeout waiting for interrupt");
        test_result  = TEST_FAIL;
        goto exit;
    }

exit:
    if(test_result == TEST_PASS)
    {
        printf("%s@%d: Can spi intr loopback mode example [success].\r\n", __func__, __LINE__);
    }
    else
    {
        printf("%s@%d: Can spi intr loopback mode example [failure].\r\n", __func__, __LINE__);
    }
    return test_result;
}

/* 接收回调函数 */
static void TestRxCallback(FCanSpiMsg *rx_msg)
{
    CAN_TEST_INFO("Received CAN message ID:0x%03X, DLC:%d", 
                 rx_msg->frame.id, rx_msg->frame.dlc);

    /* 数据比对 */
    if (CompareCanMessages(&g_tx_msg, rx_msg) != 0) {
        CAN_TEST_ERROR("Data verification failed in callback.\r\n");
        test_result = TEST_FAIL;
    } else {
        CAN_TEST_INFO("Data verification success\r\n");
        test_result = TEST_PASS;
    }

    test_complete = 1;  // 标记测试完成
}

/* 初始化CAN消息结构体 */
static void InitCanMessage(FCanSpiMsg *msg, u8 id_type, u32 id, u8 dlc)
{
    memset(msg, 0, sizeof(FCanSpiMsg));
    msg->frame.id_type = id_type;
    msg->frame.id = id;
    msg->frame.dlc = (dlc > 8) ? 8 : dlc;
    
    /* 填充测试数据模式 */
    for (int i = 0; i < msg->frame.dlc; i++) {
        msg->frame.data[i] = i + 0xAA;  // 使用更明显的测试模式
        printf("%02X ", msg->frame.data[i]);
    }
    printf("\r\n");
}

/* CAN消息比对函数 */
static int CompareCanMessages(const FCanSpiMsg *msg1, const FCanSpiMsg *msg2)
{
    /* 基本参数检查 */
    if ((msg1->frame.id_type != msg2->frame.id_type) ||
        (msg1->frame.id != msg2->frame.id) ||
        (msg1->frame.dlc != msg2->frame.dlc)) {
        return -1;
    }

    /* 数据内容比对 */
    return memcmp(msg1->frame.data, msg2->frame.data, msg1->frame.dlc);
}
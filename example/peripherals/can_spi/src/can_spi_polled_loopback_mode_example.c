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
 * FilePath: can_spi_polled_loopback_mode_example.h
 * Date: 2025-02-24 14:53:42
 * LastEditTime: 2022-03-31 17:46:03
 * Description:  This file is for can spi polled loopback mode example function implementation.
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

/************************** Constant Definitions ​****************************/
#define TEST_CAN_ID 0x123
#define TEST_DATA_LENGTH 8
#define RETRY_COUNT 100000

/**************************** Type Definitions ​*******************************/
enum
{
    TEST_PASS = 0,
    TEST_FAIL = 1
};

/***************** Macros (Inline Functions) Definitions ​**********************/
#define CAN_TEST_DEBUG_TAG "CAN_SPI_TEST"
#define CAN_TEST_ERROR(format, ...) FT_DEBUG_PRINT_E(CAN_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define CAN_TEST_INFO(format, ...) FT_DEBUG_PRINT_I(CAN_TEST_DEBUG_TAG, format, ##__VA_ARGS__)

/************************** Function Prototypes ​******************************/
static void InitCanMessage(FCanSpiMsg *msg, u8 id_type, u32 id, u8 dlc);
static int CompareCanMessages(const FCanSpiMsg *msg1, const FCanSpiMsg *msg2);

/************************** Function Implementation ​**************************/
int FCanSpiPolledLoopbackModeExample(void)
{
    FError ret;
    FCanSpiMsg tx_msg, rx_msg;
    int timeout;
    int result = TEST_PASS;

    /* Step 1: Initialize CAN controller */
    ret = FCanSpiInitialize();
    if (ret != FCANSPI_SUCESS)
    {
        CAN_TEST_ERROR("CAN SPI controller init failed: 0x%x", ret);
        result = TEST_FAIL;
        goto exit;
    }

    /* Step 2: Configure loopback mode */
    FMcp2515WriteByte(FMCP2515_CANCTRL, FMCP2515_CANCTRL_REQOP_LOOPBACK); // Set loopback mode

    /* Step 3: Prepare test message */
    InitCanMessage(&tx_msg, FCANSPI_STANDARD_ID_TYPE, TEST_CAN_ID, TEST_DATA_LENGTH);
    CAN_TEST_INFO("Send CAN message ID:0x%03X, DLC:%d", tx_msg.frame.id, tx_msg.frame.dlc);

    /* Step 4: Transmit message */
    if (!FCanSpiTransmit(&tx_msg))
    {
        CAN_TEST_ERROR("CAN transmission failed");
        result = TEST_FAIL;
        goto exit;
    }

    /* Step 5: Receive message */
    timeout = RETRY_COUNT;
    while ((FCanSpiGetMessageCount() == 0) && (--timeout > 0));

    if (timeout <= 0)
    {
        CAN_TEST_ERROR("Receive timeout");
        result = TEST_FAIL;
        goto exit;
    }

    if (!FCanSpiReceive(&rx_msg))
    {
        CAN_TEST_ERROR("CAN reception failed");
        result = TEST_FAIL;
        goto exit;
    }
    printf("Received CAN message ID:0x%03X, DLC:%d\r\n", rx_msg.frame.id, rx_msg.frame.dlc);
    for(int i = 0; i < rx_msg.frame.dlc; i++)
    {
        printf("%02X ", rx_msg.frame.data[i]);
    }
    printf(" \r\n");

    /* Step 6: Verify data consistency */
    if (CompareCanMessages(&tx_msg, &rx_msg) != 0)
    {
        CAN_TEST_ERROR("Data verification failed");
        result = TEST_FAIL;
        goto exit;
    }
    else
    {
        result = TEST_PASS;
    }

exit:
    if (result == TEST_PASS)
    {
        printf("%s@%d: Can spi polled loopback mode example [success].\r\n", __func__, __LINE__);
    }
    else
    {
        printf("%s@%d: Can spi polled loopback mode example [failure].\r\n", __func__, __LINE__);
    }
    return result;
}

static void InitCanMessage(FCanSpiMsg *msg, u8 id_type, u32 id, u8 dlc)
{
    memset(msg, 0, sizeof(FCanSpiMsg));
    msg->frame.id_type = id_type;
    msg->frame.id = id;
    msg->frame.dlc = (dlc > 8) ? 8 : dlc;

    /* Fill test pattern */
    for (int i = 0; i < msg->frame.dlc; i++)
    {
        msg->frame.data[i] = i + 1;
        printf("%02X ", msg->frame.data[i]);
    }
    printf("\r\n");
}

static int CompareCanMessages(const FCanSpiMsg *msg1, const FCanSpiMsg *msg2)
{
    /* Compare message metadata */
    if ((msg1->frame.id_type != msg2->frame.id_type) ||
        (msg1->frame.id != msg2->frame.id) ||
        (msg1->frame.dlc != msg2->frame.dlc))
    {
        return -1;
    }

    /* Compare payload data */
    return memcmp(msg1->frame.data, msg2->frame.data, msg1->frame.dlc);
}

/*
 * Copyright (C) 2022, Phytium Technology Co., Ltd.   All Rights Reserved.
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
 * FilePath: canfd_common.h
 * Date: 2022-02-25 14:53:42
 * LastEditTime: 2022-02-28 17:46:03
 * Description:  This file is for canfd common definition
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhangyan   2023/2/17   first release
 * 1.1   huangjin   2023/11/01  add macro definition
 */
#ifndef  CAN_COMMON_H
#define  CAN_COMMON_H

#include "fdebug.h"

#ifdef __cplusplus
extern "C"
{
#endif

#define FCAN_TEST_DEBUG_TAG "FCAN_TEST"
#define FCAN_TEST_DEBUG(format, ...) FT_DEBUG_PRINT_D(FCAN_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define FCAN_TEST_INFO(format, ...) FT_DEBUG_PRINT_I(FCAN_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define FCAN_TEST_WARN(format, ...) FT_DEBUG_PRINT_W(FCAN_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define FCAN_TEST_ERROR(format, ...) FT_DEBUG_PRINT_E(FCAN_TEST_DEBUG_TAG, format, ##__VA_ARGS__)

#define CAN_TEST_SEND_ID 0x23
#define CAN_TEST_SEND_LENGTH 8
#define CAN_TEST_SEND_STID_LENGTH 8
#define CAN_TEST_SEND_EXID_LENGTH 16
#define CAN_LOOPBACK_TEST_TIMES 30
#define CAN_LOOPBACK_TEST_PERIAD_MS 100
#define CAN_ID_FILTER_TEST_TIMES 2

#define CANFD_TEST_ARB_BAUD_RATE 1000000
#define CANFD_TEST_DATA_BAUD_RATE 2000000

#ifdef __cplusplus
}
#endif

#endif
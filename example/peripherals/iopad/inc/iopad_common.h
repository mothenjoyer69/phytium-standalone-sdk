/*
 * Copyright (C) 2023, Phytium Technology Co., Ltd.   All Rights Reserved.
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
 * FilePath: iopad_common.h
 * Date: 2023-02-28 14:53:42
 * LastEditTime: 2023-03-05 17:46:03
 * Description:  This file is for iopad common definition.
 *
 * Modify History:
 *  Ver      Who        Date         Changes
 * -----   -------    --------     --------------------------------------
 *  1.0  liqiaozhong  2023/03/05   first commit
 */

#ifndef  IOPAD_COMMON_H
#define  IOPAD_COMMON_H

#ifdef __cplusplus
extern "C"
{
#endif

#include "fdebug.h"
#include "ftypes.h"
#include "fkernel.h"

#define FIOPAD_TEST_DEBUG_TAG "FIOPAD_TEST"
#define FIOPAD_TEST_DEBUG(format, ...) FT_DEBUG_PRINT_D(FIOPAD_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define FIOPAD_TEST_INFO(format, ...) FT_DEBUG_PRINT_I(FIOPAD_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define FIOPAD_TEST_WARRN(format, ...) FT_DEBUG_PRINT_W(FIOPAD_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define FIOPAD_TEST_ERROR(format, ...) FT_DEBUG_PRINT_E(FIOPAD_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
/**************************** Type Definitions *******************************/

/************************** Function Prototypes ******************************/
#ifdef __cplusplus
}
#endif

#endif
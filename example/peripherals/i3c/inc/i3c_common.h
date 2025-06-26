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
 * FilePath: i3c_common.h
 * Date: 2022-02-25 14:53:42
 * LastEditTime: 2022-02-28 17:46:03
 * Description:  This file is for i3c common definition
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhangyan   2023/10/12   first release
 */
#ifndef  I3C_COMMON_H
#define  I3C_COMMON_H

#ifdef __cplusplus
extern "C"
{
#endif

#include "fdebug.h"

#define I3C_TEST_DEBUG_TAG "RTC_TEST"
#define I3C_TEST_DEBUG(format, ...) FT_DEBUG_PRINT_I(I3C_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define I3C_TEST_INFO(format, ...) FT_DEBUG_PRINT_W(I3C_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define I3C_TEST_ERROR(format, ...) FT_DEBUG_PRINT_E(I3C_TEST_DEBUG_TAG, format, ##__VA_ARGS__)

#ifdef __cplusplus
}
#endif

#endif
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
 * FilePath: pmbus_mp_detect_example.h
 * Date: 2023-10-08 17:15:16
 * LastEditTime: 2023-10-08 17:15:16
 * Description:  This file is for pmbus mp chip detect example defintion.
 *
 * Modify History:
 *  Ver      Who         Date         Changes
 * -----   ------      --------    --------------------------------------
 *  1.0  liqiaozhong  2023/10/08   add mp detect and voltage examples
 */

#ifndef PMBUS_MP_DETECT_EXAMPLE_H
#define PMBUS_MP_DETECT_EXAMPLE_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* includes */
#include "ftypes.h"

/* global functions */
int FPmbusMpWriteExample(u8 reg_id, int size, u8* data);
int FPmbusMpReadExample(u8 reg_id, int size, u8* data);
int FPmbusMpDetectExample(void);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif  /* PMBUS_MP_DETECT_EXAMPLE_H */

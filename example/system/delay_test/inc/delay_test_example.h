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
 * FilePath: delay_test_example.h
 * Date: 2024-05-27 17:55:49
 * LastEditTime: 2024-05-28 13:36:11
 * Description:  This file is for delay test function definition.
 * Modify History:
 *  Ver      Who        Date         Changes
 * -----   -------    --------     --------------------------------------
 *  1.0    liyilun  2024/05/27  first commit
 */

#ifndef  DELAY_TEST_EXAMPLE_H
#define  DELAY_TEST_EXAMPLE_H

#ifdef __cplusplus
extern "C"
{
#endif
/***************************** Include Files *********************************/
#include "ftypes.h"
#include "fkernel.h"
/**************************** Type Definitions *******************************/

/************************** Function Prototypes ******************************/

typedef enum
{
    SECOND,
    MILLISEC,
    MICROSEC,
    GPIO_REVERSE
}TimeType;

typedef void (*TimeTestHandler)(u32,u32);

int FDelayTestExample(TimeType timeType);

#ifdef __cplusplus
}
#endif

#endif
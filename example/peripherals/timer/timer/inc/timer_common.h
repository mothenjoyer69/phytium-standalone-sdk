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
 * FilePath: timer_common.h
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:46:03
 * Description:  This file is for timer common definition
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhangyan   2023/5/22   first release
 */

#include "fkernel.h"
#include "ferror_code.h"
#ifndef  TIMER_COMMON_H
#define  TIMER_COMMON_H

#ifdef __cplusplus
extern "C"
{
#endif


#define MAX_32_VAL GENMASK(31, 0)
#define MAX_64_VAL GENMASK_ULL(63, 0)

#define US2TICKS(us) ((FTIMER_CLK_FREQ_HZ * (us) / 1000000ULL ) + 1ULL)
#define MS2TICKS(ms) (US2TICKS(1000ULL) * (ms))

#define TIMER_EXAMPLE_TEST_ID 0

/*init timer*/
FError FTimerFunctionInit(u8 id, boolean timer_mode, u64 times);
/*start timer */
FError FTimerStartTest(void);
/*deinit timer*/
void FTimerDeInitTest(void);

#ifdef __cplusplus
}
#endif

#endif


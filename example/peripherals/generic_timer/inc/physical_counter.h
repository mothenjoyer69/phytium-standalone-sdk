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
 * FilePath: physical_counter.h
 * Date: 2023-05-25 14:53:41
 * LastEditTime: 2023-05-27 17:36:39
 * Description:  This file is for the generic timer physical counter test example functions definition
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   wangxiaodong  2023/5/27  first release
 */


#ifndef  TIMER_TEST_EXAMPLE_H
#define  TIMER_TEST_EXAMPLE_H

#ifdef __cplusplus
extern "C"
{
#endif


void FGenericPhysicalTimerStart(void);
void FGenericPhysicalTimerStop(void);

void FGenericVirtualTimerStart(void);
void FGenericVirtualTimerStop(void);

#ifdef __cplusplus
}
#endif

#endif
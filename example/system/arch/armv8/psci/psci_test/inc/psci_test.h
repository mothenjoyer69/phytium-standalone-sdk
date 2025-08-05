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
 * FilePath: psci_test.h
 * Created Date: 2023-06-16 15:42:14
 * Last Modified: 2025-08-05 10:43:46
 * Description:  This file is for example header.
 * 
 * Modify History:
 *  Ver      Who        Date               Changes
 * -----  ----------  --------  ---------------------------------
 * 1.0    huanghe     2023-06-30        first version
 * 1.1    kangkaiping 2025-08-05   add get cpuinfo
 */
#ifndef  PSCI_EXAMPLE_H
#define  PSCI_EXAMPLE_H

#ifdef __cplusplus
extern "C"
{
#endif
#include "fcompiler.h"
int FPsciFeatureTest(void) ;
int FPsciHotplugTest(void) ;
#if defined(FAARCH64_USE)
int FPsciGetCpuInfo(void) ;
#endif
#ifdef __cplusplus
}
#endif

#endif
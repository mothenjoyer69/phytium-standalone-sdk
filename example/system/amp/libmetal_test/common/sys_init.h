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
 * FilePath: sys_init.h
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:56:14
 * Description:  This file is for
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */


#ifndef SYS_INIT_H
#define SYS_INIT_H

#include "ftypes.h"

#ifdef __cplusplus
extern "C"
{
#endif

int FLibmetalSysInit() ;
void FLibmetalSysCleanup() ;
int FRegisterMetalDevice(void);

#ifdef __cplusplus
}
#endif

#endif // !

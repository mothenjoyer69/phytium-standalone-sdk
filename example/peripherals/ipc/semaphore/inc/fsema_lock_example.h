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
 * FilePath: fsema_lock_example.h
 * Date: 2023-05-25 16:03:21
 * LastEditTime: 2023-05-31 15:58:02
 * Description:  This file is for semaphore lock example function definition. 
 * 
 * Modify History:
 *  Ver    Who         Date            Changes
 * -----  ------      --------    --------------------------------------
 *  1.0  liuzhihong   2023/5/26      first release
 */


#ifndef  FSEMA_LOCK_EXAMPLE_H
#define  FSEMA_LOCK_EXAMPLE_H

/***************************** Include Files *********************************/
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#include "strto.h"
#include "fkernel.h"

#include "sdkconfig.h"
#include "ftypes.h"
#include "fdebug.h"
#include "fassert.h"
#include "fparameters.h"

#include "fsleep.h"
#include "fsemaphore.h"
#ifdef __cplusplus
extern "C"
{
#endif

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/
/* entry function for fsema example */
int FSemaLockExample();

#ifdef __cplusplus
}
#endif

#endif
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
 * FilePath: serial_poll_example.h
 * Date: 2023-04-12 14:53:42
 * LastEditTime: 2023-04-14 17:46:03
 * Description:  This file is for serial poll example function definition.
 *
 * Modify History:
 *  Ver     Who          Date             Changes
 * -----   ------      --------    --------------------------------------
 *  1.0   liuzhihong   2023/4/12        first release
 */

#ifndef  SERIAL_POLL_EXAMPLE_H
#define  SERIAL_POLL_EXAMPLE_H
/***************************** Include Files *********************************/
#include <stdio.h>
#include <string.h>
#include "fsleep.h"
#include "ftypes.h"
#if defined(CONFIG_TARGET_PE220X)
#endif
#include "fparameters.h"

#include "fpl011.h"

#ifdef __cplusplus
extern "C" 
{
#endif
/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/

/************************** Function Prototypes ******************************/
/* entry function for serial poll example */
int FSerialPollExample(void);

#ifdef __cplusplus
}
#endif

#endif
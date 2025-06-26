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
 * FilePath: can_ddma_example.h
 * Date: 2024-05-24 14:53:42
 * LastEditTime: 2024-05-24 17:57:24
 * Description:  This file is for can transfer under control of DDMA example function definition.
 *
 * Modify History:
 *  Ver     Who          Date             Changes
 * -----   ------      --------    --------------------------------------
 *  1.0    huangjin    2024/5/24     first release
 */

#ifndef  CAN_DDMA_EXAMPLE_H
#define  CAN_DDMA_EXAMPLE_H
/***************************** Include Files *********************************/
#include <stdio.h>
#include <string.h>

#include "ftypes.h"
#include "fdebug.h"
#include "fsleep.h"
#include "fcpu_info.h"
#include "finterrupt.h"
#include "fparameters.h"

#ifdef __cplusplus
extern "C" 
{
#endif
/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/

/************************** Function Prototypes ******************************/
/* entry function for can transfer under control of DDMA example */
#if defined(CONFIG_E2000D_DEMO_BOARD) || defined(CONFIG_E2000Q_DEMO_BOARD)
#include "fcan.h"
#include "fddma.h"
#include "fddma_hw.h"

int FCanDdmaExample(void);
#endif

#ifdef __cplusplus
}
#endif

#endif
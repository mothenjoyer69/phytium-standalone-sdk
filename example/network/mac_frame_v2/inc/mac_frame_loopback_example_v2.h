/*
 * Copyright (C) 2025, Phytium Technology Co., Ltd.   All Rights Reserved.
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
 * FilePath: mac_frame_loopback_example_v2.h
 * Created Date: 2025-07-03 11:28:16
 * Last Modified: 2025-07-03 15:03:46
 * Description:  This file is for mac frame loopback example v2 function implementation.
 * 
 * Modify History:
 *  Ver      Who         Date               Changes
 * -----  ----------   --------  ---------------------------------
 *  1.0   haungjin     2025/07/03          first release
 */
#ifndef  MAC_FRAME_LOOPBACK_EXAMPLE_V2_H
#define  MAC_FRAME_LOOPBACK_EXAMPLE_V2_H

/***************************** Include Files *********************************/
#include "ftypes.h"

#ifdef __cplusplus
extern "C"
{
#endif

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/
/* entry function for mac frame loopback example v2*/
int FXmacMsgDmaIntrLoopbackExample(void);

#ifdef __cplusplus
}
#endif

#endif
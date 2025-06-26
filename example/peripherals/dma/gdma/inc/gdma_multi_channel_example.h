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
 * FilePath: gdma_multi_channnel_example.h
 * Created Date: 2023-10-26 15:51:02
 * Last Modified: 2023-10-27 15:32:20
 * Description:  This file is for the gdma multi-channel transfer example function definition.
 *
 * Modify History:
 *  Ver      Who         Date         Changes
 * -----   ------      --------     --------------------------------------
 *  2.0  liqiaozhong   2023/10/20   adapt to modified driver
 */

#ifndef GDMA_MULTI_CHANNEL_EXAMPLE_H
#define GDMA_MULTI_CHANNEL_EXAMPLE_H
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
/* entry function */
int FGdmaMultiChannelExample(void);

#ifdef __cplusplus
}
#endif

#endif
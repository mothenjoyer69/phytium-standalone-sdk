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
 * FilePath: lwip_http_example.h
 * Created Date: 2024-08-26 14:37:22
 * Last Modified: 2024-08-26 14:23:07
 * Description:  This file is for lwip http example function definition.
 * 
 * Modify History:
 *  Ver      Who         Date                 Changes
 * -----  ----------   --------    ---------------------------------
 *  1.0   huangjin     2024/08/26          first release
 */
#ifndef  LWIP_HTTP_EXAMPLE_H
#define  LWIP_HTTP_EXAMPLE_H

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
/* entry function for lwip http client example */
int LwipHttpCreate(void);
void LwipHttpDeinit(void);

#ifdef __cplusplus
}
#endif

#endif
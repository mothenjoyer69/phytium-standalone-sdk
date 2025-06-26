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
 * FilePath: i2c_msg_wr_example.h
 * Date: 2025-03-02 16:58:44
 * LastEditTime: 2025-03-03 12:46:07
 * Description:  This file is for i2c_msg example function definition.
 * Modify History:
 *  Ver      Who        Date         Changes
 * -----   -------    --------     --------------------------------------
 *  1.0  wangzq         2025/03/03   first commit
 */

#ifndef  I2C_MSG_WR_EXAMPLE_H
#define  I2C_MSG_WR_EXAMPLE_H

#ifdef __cplusplus
extern "C"
{
#endif
/***************************** Include Files *********************************/
#include "ftypes.h"
#include "ferror_code.h"
#include "fkernel.h"
/**************************** Type Definitions *******************************/

/************************** Function Prototypes ******************************/
FError FI2cMasterWrExample(void);
#ifdef __cplusplus
}
#endif

#endif
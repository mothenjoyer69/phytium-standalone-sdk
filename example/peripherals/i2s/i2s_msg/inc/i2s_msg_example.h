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
 * FilePath: i2s_msg_example.h
 * Created Date: 2025-05-19 17:56:36
 * Last Modified: 2025-06-03 14:46:36
 * Description:  This file is for
 * 
 * Modify History:
 *   Ver      Who        Date               Changes
 * -----  ----------  --------  ---------------------------------
 */


#ifndef I2S_MSG_EXAMPLE_H
#define I2S_MSG_EXAMPLE_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* includes */
#include "ftypes.h"
#include "ferror_code.h"

FError FI2sMsgPlayExample(void);

FError FI2sMsgStop();
/* This structure holds the Real-Time Clock configuration values */
#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif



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
 * FilePath: i2s_dp_init.h
 * Date: 2023-05-23 09:15:16
 * LastEditTime: 2023-05-23 17:15:16
 * Description:  This file is for the I2S DP init example function definition.
 *
 * Modify History:
 *  Ver       Who             Date         Changes
 * -----   ----------       --------     ---------------------------------
 *  1.0   wangzongqiang    2023/07/23    init
 *  1.1   liqiaozhong      2023/12/19    solve bdl miss intr issue
 */

#ifndef I2S_DP_INIT_H
#define I2S_DP_INIT_H

#include "ftypes.h"
#include "ferror_code.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */
/************************** Function Prototypes ******************************/
/* set the dcdp can use*/
FError FMediaCtrlProbe(void);

u8 FMediaChannelIsSelected(u32 channel_index);

/* init the media*/
FError FMediaInit(void);

/* This structure holds the Real-Time Clock configuration values */
#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif
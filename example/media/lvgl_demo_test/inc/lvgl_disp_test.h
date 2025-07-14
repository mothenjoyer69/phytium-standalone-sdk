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
 * FilePath: lvgl_disp_test.h
 * Created Date: 2023-06-07 09:19:18
 * Last Modified: 2025-07-01 11:19:36
 * Description:  This file is for providing the lvgl test config
 *
 * Modify History:
 *   Ver      Who        Date               Changes
 * -----  ----------  --------  ---------------------------------
 *  1.0       Wangzq     2023/06/09         Modify the format and establish the version
 */
#ifndef LVGL_DSIP_TEST_H
#define LVGL_DSIP_TEST_H

#include "ftypes.h"
#include "fparameters.h"
#include "ferror_code.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct
{
    u32 channel;/* data */
    u32 width;
    u32 height;
    u32 multi_mode;
    u32 color_depth;
    u32 refresh_rate;
} InputParm;

/*hpd event detect*/
void lv_hpd_detect(void);

u8 FMediaChannelIsSelected(u32 channel_index);

/*init the media*/
FError FMediaDispInit(void);
/*init the irq*/
void FMediaInterruptInit(void);

/*disable the irq*/
void FMediaInterruptDeinit(void);

/*deinit the dc*/
FError FMediaChannelDeinit(u32 id);

/*dump the register*/
void FMediaDebug(u32 id);

/*init the media control*/
FError FMediaCtrlProbe(void);

void FMediaLvInit(void);

FError FMediaLvConfig(void);

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif 
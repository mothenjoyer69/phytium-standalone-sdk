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
 * FilePath: media_test_example.h
 * Date: 2023-08-10 14:53:41
 * LastEditTime: 2023-08-10 17:36:39
 * Description:  This file is for defining the function
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 *  1.0  Wangzq     2023/08/10   Modify the format and establish the version
 */

#ifndef MEDIA_TEST_EXAMPLE_H
#define MEDIA_TEST_EXAMPLE_H

/***************************** Include Files *********************************/

#include "ftypes.h"
#include "ferror_code.h"

#ifdef __cplusplus
extern "C"
{
#endif
/**************************** Type Definitions *******************************/
typedef struct
{
    u8 Blue;
    u8 Green;
    u8 Red;
    u8 reserve;
} GraphicsTest;

/************************** Function Prototypes ******************************/
/*detect the hpd status*/
void FMediaHpdDetect(void);

u8 FMediaChannelIsSelected(u32 channel_index);

/*init the media control*/
FError FMediaCtrlProbe(void);

/*init the irq*/
void FMediaInterruptInit(void);

/*disable the irq*/
void FMediaInterruptDeinit(void);

/*deinit the dc*/
void FMediaDeInit(u32 index);

/*the demo for testing the media*/
void FMediaDisplayDemo(u32 index);

/*dump the register*/
void FMediaDebug(u32 id);

/*test the demo for light the screen*/
FError FMediaExample(void);

#ifdef __cplusplus
}
#endif

#endif
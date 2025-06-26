/*
 * Copyright (C) 2022, Phytium Technology Co., Ltd.   All Rights Reserved.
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
 * FilePath: tacho_pulse_capture_count_example.h
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:46:03
 * Description:  This file is for tacho pulse capture count example definition
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhangyan   2023/5/22   first release
 */

/***************************** Include Files *********************************/
#include <stdio.h>
#include <string.h>

#include "ftypes.h"
#include "ferror_code.h"
#include "ftimer_tacho.h"
#include "fsleep.h"

#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#include "tacho_common.h"
#include "tacho_pulse_capture_count_example.h"

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/************************** Function *****************************************/
/* function of tacho pulse capture count example */

int FTachoPulseCaptureCountExample()
{
    FError ret = FT_SUCCESS;

    /*init capture mode*/
    ret = FTachoFunctionInit(TIMER_TACHO_ID, FTIMER_WORK_MODE_CAPTURE);
    if (FTIMER_TACHO_SUCCESS != ret)
    {
        goto exit;
    }
    for (size_t i = 0; i < 5; i++)
    {
        FTachoPrintCaptureCnt();
        fsleep_millisec(20 * (i+1));
    }
    fsleep_millisec(800);

exit:
    /*interrupt deinit and tacho control deinit*/
    FTachoDeinitTest();
    if (FT_SUCCESS == ret)
    {
        printf("%s@%d: tacho pulse capture count example [success]. \r\n", __func__, __LINE__);
    }
    else
    {
        printf("%s@%d: tacho pulse capture count example [failure], ret = %d \r\n", __func__, __LINE__, ret);
    }
    
    return ret;
}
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
 * FilePath: tacho_get_rpm_example.h
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:46:03
 * Description:  This file is for tacho get fun rpm example definition
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhangyan   2023/5/22   first release
 */

/***************************** Include Files *********************************/
#include <stdio.h>
#include <string.h>
#include "ftimer_tacho.h"
#include "ferror_code.h"
#include "fsleep.h"
#include "ftypes.h"

#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#include "tacho_common.h"
#include "tacho_get_fun_rpm_example.h"
/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/************************** Function *****************************************/

int FTachoGetFunRpmExample()
{
    FError ret = FT_SUCCESS;
    
    /*init tacho mode*/
    ret = FTachoFunctionInit(TIMER_TACHO_ID, 1);
    if (FTIMER_TACHO_SUCCESS != ret)
    {
        goto exit;
    }

    fsleep_millisec(10);

    /*get the fun rpm*/
    ret = FTachoGetRPM();
    if (FTIMER_TACHO_SUCCESS != ret)
    {
        goto exit;
    }
exit:
    /*interrupt deinit and tacho control deinit*/
    FTachoDeinitTest();
    if (FT_SUCCESS == ret)
    {
        printf("%s@%d: tacho get fun rpm example [success].\r\n", __func__, __LINE__);
    }
    else
    {
        printf("%s@%d: tacho get fun rpm example [failure], ret = %d \r\n", __func__, __LINE__, ret);
    }

    return ret;
}
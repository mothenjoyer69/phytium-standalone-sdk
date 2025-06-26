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
 * FilePath: main.c
 * Created Date: 2023-06-16 13:26:03
 * Last Modified: 2024-07-05 10:09:50
 * Description:  This file is for
 * 
 * Modify History:
 *  Ver      Who        Date               Changes
 * -----  ----------  --------  ---------------------------------
 * 1.0     huanghe     2023-06-16          init code
 */



#include <stdio.h>
#include "sdkconfig.h"
#include "ftypes.h"
#if defined(CONFIG_USE_LETTER_SHELL)
#include "shell_port.h"
#endif
#include "fsleep.h"
#include "psci_test.h"


int main(void)
{
    fsleep_seconds(6) ;/*wait slave core shutdown*/
#if defined(CONFIG_USE_LETTER_SHELL)
    LSUserShellLoop();
#else
    int ret;
    FPsciFeatureTest() ;
    fsleep_seconds(6) ;
    ret = FPsciHotplugTest() ;
    fsleep_millisec(10) ;/*等待从核启动打印完成*/
    if (ret < 0)
    {
        printf("\n%s@%d: FPsciHotplugTest example [failure] !!!, err = %d \r\n", __func__, __LINE__, ret);
    }
    else
    {
        printf("\n%s@%d: FPsciHotplugTest example [success].\r\n", __func__, __LINE__);
    }
#endif

    return 0;
}




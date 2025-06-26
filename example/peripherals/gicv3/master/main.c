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
 * Date: 2023-04-26 08:37:22
 * LastEditTime: 2022-04-27 11:00:53
 * Description:  This file is for the gic main functions.
 * Modify History:
 *  Ver      Who        Date         Changes
 * -----    ------     --------     --------------------------------------
 * 1.0   liqiaozhong   2023/4/27    first commit and add sppi, sgi, spi functions
 */

#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#ifdef CONFIG_USE_LETTER_SHELL
#include "shell_port.h"
#endif

#include <stdio.h>
#include <string.h>

#include "fsleep.h"
#include "felf.h"
#include "fpsci.h"

#include "gic_common.h"
#include "ppi_example.h"
#include "sgi_example.h"
#include "lpi_example.h"
#include "spi_example.h"
#include "fsleep.h"

/************************** Function *****************************************/

int main()
{
#ifdef CONFIG_USE_LETTER_SHELL
    /* if shell command is enabled, register example entry as shell command */
    LSUserShellLoop();  
#else
    FGicV3TestInit() ;
    /* if shell command is not enabled, run example one by one */
    FPpiExample();
    fsleep_millisec(50);
    FLpiExample() ;
    fsleep_millisec(50);
#ifdef SLAVE_CORE_ID
    FSgiExample();
    fsleep_millisec(50);
    FSpiExample();
#endif
#endif
    return 0;
}

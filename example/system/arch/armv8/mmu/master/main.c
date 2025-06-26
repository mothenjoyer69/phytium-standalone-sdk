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
 * Date: 2023-09-25 14:53:41
 * LastEditTime: 2023-09-27 17:36:39
 * Description:  This file is for the template example functions
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   wangxiaodong  2023/9/27  first release
 */

#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#ifdef CONFIG_USE_LETTER_SHELL
#include "shell_port.h"
#else
#include <stdio.h>
extern void FMmuPageManagerTest(void) ;
extern void FMmuVaGetPaSmallPageTest(void) ;
extern void FMmuVaGetPaSectionBlockTest(void) ;
extern void FMmuPaGetVaSmallPageTest(void) ;
extern void FMmuPaGetVaSectionBlockTest(void) ;

#endif

int main()
{
    
#ifdef CONFIG_USE_LETTER_SHELL
    /* if shell command is enabled, register example entry as shell command */
    LSUserShellLoop();    
#else
    FMmuPageManagerTest() ;
    FMmuVaGetPaSmallPageTest() ;
    FMmuVaGetPaSectionBlockTest() ;
    FMmuPaGetVaSmallPageTest() ;
    FMmuPaGetVaSectionBlockTest() ;
#endif

    return 0;
}
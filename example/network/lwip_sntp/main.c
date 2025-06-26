/*
 * Copyright (C) 2024, Phytium Technology Co., Ltd.   All Rights Reserved.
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
 * Created Date: 2024-07-30 15:16:18
 * Last Modified: 2024-07-30 14:05:38
 * Description:  This file is for lwip sntp example main functions.
 * 
 * Modify History:
 *  Ver      Who         Date                  Changes
 * -----  ----------   --------     ---------------------------------
 *  1.0   huangjin     2024/07/30          first release
 */



#include <string.h>
#include <stdio.h>
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#include "lwip_sntp_example.h"
#include "lwip_timer.h"

int main()
{

#ifdef CONFIG_USE_LETTER_SHELL
    /* if shell command is enabled, register example entry as shell command */
   TimerLoop();    
#else
    TimerStaticInit();
    
    LwipSntpCreate();
    TimerStaticLoop(15);
    LwipSntpDeinit();
    
#endif
    return 0;
}


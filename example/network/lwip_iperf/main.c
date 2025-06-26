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
 * Created Date: 2023-10-16 15:16:18
 * Last Modified: 2023-10-24 14:05:38
 * Description:  This file is for lwip iperf example main functions.
 * 
 * Modify History:
 *  Ver      Who         Date               Changes
 * -----  ----------   --------  ---------------------------------
 *  1.0   liuzhihong   2023/10/16          first release
 */



#include <string.h>
#include <stdio.h>
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#include "lwip_iperf_client_example.h"
#include "lwip_iperf_server_example.h"
#include "lwip_timer.h"

int main()
{

#ifdef CONFIG_USE_LETTER_SHELL
    /* if shell command is enabled, register example entry as shell command */
   TimerLoop();    
#else
    TimerStaticInit();
    
    LwipIperfClientCreate();
    TimerStaticLoop(15);
    LwipIperfClientDeinit();
    
    LwipIperfServerCreate();
    TimerStaticLoop(15);
    LwipIperfServerDeinit();
#endif
    return 0;
}


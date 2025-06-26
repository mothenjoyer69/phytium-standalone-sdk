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
 * Created Date: 2023-09-20 11:29:05
 * Last Modified: 2024-06-13 16:15:01
 * Description:  This file is for lwip startup example main functions.
 * 
 * Modify History:
 *  Ver      Who         Date               Changes
 * -----  ----------   --------  ---------------------------------
 *  1.0   liuzhihong   2023/10/8          first release
 *  1.1   liuzhihong   2024/5/30 add no letter-shell to adapt to auto test
 */



#include <string.h>
#include <stdio.h>
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#include "lwip_dhcp_example.h"
#include "lwip_ipv4_example.h"
#include "lwip_ipv6_example.h"
#include "lwip_timer.h"
int main()
{

#ifdef CONFIG_USE_LETTER_SHELL
    /* if shell command is enabled, register example entry as shell command */
    TimerLoop();    
#else
    TimerStaticInit();
    
    LwipIpv4TestCreate();
    LwipIpv4TestDeinit();

    LwipIpv6TestCreate();
    LwipIpv6TestDeinit();

    LwipDhcpTestCreate();
    TimerStaticLoop(5);
    LwipDhcpTestCheck();
    LwipDhcpTestDeinit();

#endif
    return 0;
}


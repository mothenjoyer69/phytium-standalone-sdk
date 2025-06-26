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
 * Last Modified: 2024-03-20 19:12:46
 * Description:  This file shows us the main source code of rc
 * 
 * Modify History:
 *  Ver      Who        Date               Changes
 * -----  ----------  --------  ---------------------------------
 * 1.0     huanghe     2023-06-16          init code
 */



#include <stdio.h>
#include "sdkconfig.h"
#include "ftypes.h"

#ifdef CONFIG_USE_LETTER_SHELL
#include "shell_port.h"
#endif

#include "pcie_enumerate_example.h"

int main(void)
{
#ifdef CONFIG_USE_LETTER_SHELL
    /* if shell command is enabled, register example entry as shell command */
    LSUserShellLoop();    
#else
    /* if shell command is not enabled, run example one by one */
    (void )FPcieConfigReadExample();
#endif
    return 0;
}




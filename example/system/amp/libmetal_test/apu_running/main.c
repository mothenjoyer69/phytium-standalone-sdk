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
 * FilePath: main.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:56:24
 * Description:  This file is for running shell loop 
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */


#include <stdio.h>
#include "sdkconfig.h"
#include "ftypes.h"
#include "fsleep.h"
#include "fdebug.h"
#ifdef CONFIG_USE_LETTER_SHELL
#include "shell_port.h"
#endif

extern int FLibmetalExample(void);

int main(void)
{
#ifdef CONFIG_USE_LETTER_SHELL
    /* if shell command is enabled, register example entry as shell command */
    printf("start letter shell test...\r\n");
    LSUserShellLoop();  
#else
    /*run the atomic example*/
    FLibmetalExample();
#endif
    return 0;
}




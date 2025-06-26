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
 * FilePath: cmd_timer.c
 * Date: 2022-04-11 16:05:49
 * LastEditTime: 2022-04-11 16:05:49
 * Description:  This file is for the generic timer test command functions
 *
 * Modify History:
 *  Ver   Who        Date        Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   wangxiaodong  2023/5/26  first release
 */

#include <string.h>
#include <stdio.h>
#include "strto.h"
#include "funwind_example.h"
#include "sdkconfig.h"

#ifdef CONFIG_USE_LETTER_SHELL
#include "../src/shell.h"

static void FUnwindCmdUsage(void)
{
    printf("Usage:\r\n");
    printf("    unwind irq \r\n");
    printf("        -- Use irq exceptions to display unwind properties  \r\n");
    printf("    unwind loop \r\n");
    printf("        -- Use loop functions to display unwind properties \r\n");
    printf("    unwind undef \r\n");
    printf("        -- Use undef instruct to display unwind properties \r\n");
}

static int FUnwindCmdEntry(int argc, char *argv[])
{
    if (argc < 2)
    {
        FUnwindCmdUsage();
        return -1;
    }

    if (!strcmp(argv[1], "irq"))
    {
        FUnwindIrqTest() ;
    }
    else if (!strcmp(argv[1], "loop"))
    {
        FUnwindtestA() ;
    }
    else if (!strcmp(argv[1], "undef"))
    {
        FUnwindUndefTest() ;
    }
    else
    {
        FUnwindCmdUsage();
        return -1;
    }
  
    return 0;
}


SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), unwind, FUnwindCmdEntry, test unwind example);

#endif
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
 * FilePath: cmd_fsema.c
 * Date: 2023-05-25 16:03:21
 * LastEditTime: 2023-05-31 15:57:42
 * Description:  This file is for semaphore example cmd catalogue.
 * 
 * Modify History:
 *  Ver    Who         Date            Changes
 * -----  ------      --------    --------------------------------------
 *  1.0  liuzhihong   2023/5/26      first release
 */

/***************************** Include Files *********************************/
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#ifdef CONFIG_USE_LETTER_SHELL
#include "shell.h"
#include "fsema_lock_example.h"

/* usage info function for xxx example */
static void FSemaExampleUsage(void)
{
    printf("Usage:\r\n");
    printf("sema lock\r\n");
    printf("-- run semaphore overall test\r\n");
}

/* entry function for ipc example */
static int FSemaExampleEntry(int argc, char *argv[])
{
    int ret = 0;

    /* check input args of example, exit if invaild */
    if (argc < 2)
    {
        FSemaExampleUsage();
        return -1;
    }

    /* parser example input args and run example */
    if (!strcmp(argv[1], "lock"))
    {
        ret = FSemaLockExample();
    }

    return ret;
}

/* register command for sema example */
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), sema, FSemaExampleEntry, test semaphore driver);
#endif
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
 * FilePath: cmd_tinymaix.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:46:03
 * Description:  This file is for TinyMaix example cmd catalogue
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0  zhangyan    2024/03/10     init
 */

/***************************** Include Files *********************************/
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#ifdef CONFIG_USE_LETTER_SHELL
#include <string.h>
#include <stdio.h>
#include "shell.h"
#include "strto.h"

#include "tinymaix_mnist_example.h"
#include "tinymaix_vww_example.h"
#include "tinymaix_mbnet_example.h"


/* usage info function for TinyMaix example */
static void FTinyMaixExampleUsage(void)
{
    printf("Usage:\r\n");
    printf("tinymaix mnist\r\n");
    printf("-- run TinyMaix mnist example at controller\r\n");
    printf("tinymaix vww\r\n");
    printf("-- run run TinyMaix vww example at controller\r\n");
    printf("tinymaix mbnet\r\n");
    printf("-- run run TinyMaix mbnet example at controller\r\n");
}

/* entry function for TinyMaix example */
static int FTinyMaixExampleEntry(int argc, char *argv[])
{
    int ret = 0;

    /* check input args of example, exit if invaild */
    if (argc < 2)
    {
        FTinyMaixExampleUsage();
        return -1;
    }

    /* parser example input args and run example */
    if (!strcmp(argv[1], "mnist"))
    {
        ret = FTinyMaixMnistExample();
    }
    else if (!strcmp(argv[1], "vww"))
    {
        ret = FTinyMaixVwwExample();    
    }
    else if (!strcmp(argv[1], "mbnet"))
    {
        ret = FTinyMaixMbnetExample();    
    }

    return ret;
}

/* register command for TinyMaix example */
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), tinymaix, FTinyMaixExampleEntry, tinymaix example);
#endif
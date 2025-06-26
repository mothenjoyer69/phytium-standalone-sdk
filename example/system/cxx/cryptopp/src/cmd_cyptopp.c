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
 * FilePath: cmd_cyptopp.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:46:03
 * Description:  This file is for crypto++ example function implmentation
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhugengyu  2023/6/2   first release
 */

/***************************** Include Files *********************************/
#include <stdio.h>
#include <string.h>
#include "sdkconfig.h"

#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#include "cryptopp_example.h"

#ifdef CONFIG_USE_LETTER_SHELL
#include "shell.h"
#include "strto.h"

/* usage info function for cxx example */
static void FCryptoExampleUsage(void)
{
    printf("Usage:\r\n");
    printf("crypto crc32\r\n");
    printf("-- Demonstrate crc32 algorithm from crypto++\r\n");
    printf("cxx oop\r\n");
    printf("-- Demonstrate oop related feature of c++\r\n");
    printf("cxx stl\r\n");
    printf("-- Demonstrate stl related feature of c++\n");
}

/* entry function for crypto++ example */
static int FCryptoExampleEntry(int argc, char *argv[])
{
    int ret = 0;
    /* check input args of example, exit if invaild */
    if (argc < 2)
    {
        FCryptoExampleUsage();
        return -1;
    }

    /* parser example input args and run example */
    if (!strcmp(argv[1], "crc32"))
    {
        ret = FCryptoPPCrc32Example();
    }
    else if (!strcmp(argv[1], "md5"))
    {
        ret = FCryptoPPMd5Example();
    }
    else if (!strcmp(argv[1], "md4"))
    {
        ret = FCryptoPPMd4Example();
    }
    else if (!strcmp(argv[1], "adler32"))
    {
        ret = FCryptoPPAdler32Example();
    }

    if (0 == ret)
    {
        printf("\r\n%s@%d: crypto++ example [success].\r\n", __func__, __LINE__);
    }
    else
    {
        printf("\r\n%s@%d: crypto++ example [failure].\r\n", __func__, __LINE__);
    }

    return ret;
}


/* register command for cxx example */
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), crypto, FCryptoExampleEntry, crypto++ example);
#endif
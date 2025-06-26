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
 * FilePath: cmd_gic.c
 * Date: 2023-04-26 08:37:22
 * LastEditTime: 2022-04-27 11:00:53
 * Description:  This file is for the gic example cmd catalogue.
 * Modify History:
 *  Ver      Who        Date         Changes
 * -----    ------     --------     --------------------------------------
 * 1.0   liqiaozhong   2023/4/27    first commit and add spi, sgi, spi functions
 */

/***************************** Include Files *********************************/
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#ifdef CONFIG_USE_LETTER_SHELL
#include "shell.h"
#include "strto.h"
#include <stdio.h>
#include <string.h>

#include "gic_common.h"
#include "ppi_example.h"
#include "sgi_example.h"
#include "spi_example.h"
#include "lpi_example.h"
/* usage info function for gic example */
static void FGicExampleUsage(void)
{
    printf("Usage:\r\n");
    printf("gic ppi_example\r\n");
    printf("-- run ppi test example.\r\n");
#ifdef CONFIG_ENABLE_GIC_ITS
    printf("gic lpi_example\r\n");
    printf("-- run lpi test example.\r\n");
#endif
#ifdef CONFIG_SLAVE_CORE_ID
    printf("gic sgi_example\r\n");
    printf("-- run sgi test example.\r\n");
    printf("gic spi_example\r\n");
    printf("-- run spi test example.\r\n");
#endif
}

/* entry function for gic example */
static int FGicExampleEntry(int argc, char *argv[])
{
    int ret = 0;
    static int init_flg = 0 ;
    if(init_flg == 0)
    {
        FGicV3TestInit() ;
        init_flg = 1 ;
    }
    /* check input args of example, exit if invaild */
    if (argc < 2)
    {
        FGicExampleUsage();
        return -1;
    }

    /* parser example input args and run example */
    if (!strcmp(argv[1], "ppi_example"))
    {
        ret = FPpiExample();
    }
#ifdef CONFIG_ENABLE_GIC_ITS
    else if(!strcmp(argv[1], "lpi_example"))
    {
        ret = FLpiExample();
    }
#endif
#ifdef CONFIG_SLAVE_CORE_ID
    else if (!strcmp(argv[1], "sgi_example"))
    {
        ret = FSgiExample();    
    }
    else if (!strcmp(argv[1], "spi_example"))
    {
        ret = FSpiExample();    
    }
#else
    printf("Not set slave core, so cannot use sgi and spi example. \r\n");
#endif

    return ret;
}

/* register command for gic example */
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), gic, FGicExampleEntry, gic example);
#endif
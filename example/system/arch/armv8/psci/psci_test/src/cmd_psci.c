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
 * FilePath: cmd_psci.c
 * Created Date: 2023-06-16 13:35:21
 * Last Modified: 2025-08-05 10:43:51
 * Description:  This file is for
 * 
 * Modify History:
 *  Ver      Who        Date               Changes
 * -----  ----------  --------  ---------------------------------
 * 1.0    huanghe     2023-06-28        first version
 * 1.1    kangkaiping 2025-08-05    add get cpuinfo
 */
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif
#include "string.h"
#include "stdio.h"

#ifdef CONFIG_USE_LETTER_SHELL

#include "shell.h"
#include "psci_test.h"

static void FPsciCmdUsage(void)
{
    printf("Usage:\r\n") ;
    printf("psci feature\r\n") ;
    printf("-- display psci some features\r\n") ;
    printf("psci amp\r\n") ;
    printf("-- The cpu hotplug function was tested using psci protocol \r\n") ;
#if defined(FAARCH64_USE)
    printf("psci cpu_version\r\n") ;
    printf("--  get cpu version \r\n") ;
#endif
}

static int FPsciExampleEntry(int argc, char *argv[])
{
    int ret = 0;

    /* check input args of example, exit if invaild */
    if (argc < 2)
    {
        FPsciCmdUsage() ;
        return -1;
    }

    if (!strcmp(argv[1], "feature"))
    {
        FPsciFeatureTest() ;
    }

    if (!strcmp(argv[1], "amp"))
    {
        FPsciHotplugTest() ;
    }
#if defined(FAARCH64_USE)
    if(!strcmp(argv[1], "cpu_version"))
    {
        FPsciGetCpuInfo() ;
    }
#endif
    return ret ;
}

SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), psci, FPsciExampleEntry, psci example);

#endif

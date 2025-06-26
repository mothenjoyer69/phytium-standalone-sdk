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
 * FilePath: pmu_cmd.c
 * Created Date: 2023-11-01 19:48:07
 * Last Modified: 2023-11-15 09:12:24
 * Description:  This file is for command of pmu
 * 
 * Modify History:
 *  Ver      Who        Date               Changes
 * -----  ----------  --------  ---------------------------------
 * 1.0    huanghe     2023-11-10        first version
 */
#include <stdio.h>
#include <string.h>
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#ifdef CONFIG_USE_LETTER_SHELL
#include "shell.h"
#include "strto.h"

extern void FPmuEventIdExample(void)  ;
extern void FPmuCycleCntExample(void)  ;

/* usage info function for pmu example */
static void FPmuExampleUsage(void)
{
    printf("Usage:\r\n");
    printf("pmu event\r\n");
    printf("-- run pmu event example \r\n");
    printf("pmu cycle\r\n");
    printf("-- run pmu cycle example \r\n");
    
}


/* entry function for example */
static int FPmuExampleEntry(int argc, char *argv[])
{
    int ret = 0;

    if (argc < 2)
    {
        FPmuExampleUsage();
        return -1;
    }
    
    if (!strcmp(argv[1], "event"))
    {
        FPmuEventIdExample();
    }
    else if(!strcmp(argv[1], "cycle"))
    {
        FPmuCycleCntExample() ;
    }

    return ret;
}

/* register command for pmu example */
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), pmu, FPmuExampleEntry, pmu example);
#endif
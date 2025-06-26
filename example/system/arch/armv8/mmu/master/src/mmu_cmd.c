/*
 * Copyright (C) 2024, Phytium Technology Co., Ltd.   All Rights Reserved.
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
 * FilePath: mmu_cmd.c
 * Created Date: 2024-05-23 16:37:21
 * Last Modified: 2024-06-03 14:58:52
 * Description:  This file is for
 * 
 * Modify History:
 *  Ver      Who        Date               Changes
 * -----  ----------  --------  ---------------------------------
 *  1.0    huanghe    2024/06/03        first release 
 */
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "strto.h"
#ifdef CONFIG_USE_LETTER_SHELL
#include "shell.h"

extern void FMmuPageManagerTest(void) ;
extern void FMmuVaGetPaSmallPageTest(void) ;
extern void FMmuVaGetPaSectionBlockTest(void) ;
extern void FMmuPaGetVaSectionBlockTest(void) ;
extern void FMmuPaGetVaSmallPageTest(void) ;


/******************************* Functions ***********************************/

/* entry function for nested interrupt test example */
static int MmuTestCmdEntry(int argc, char *argv[])
{
    FMmuPageManagerTest() ;
    FMmuVaGetPaSmallPageTest() ;
    FMmuVaGetPaSectionBlockTest() ;
    FMmuPaGetVaSmallPageTest() ;
    FMmuPaGetVaSectionBlockTest() ;
    
    return 0;
}
/* register command for the example */
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), mmu_test, MmuTestCmdEntry, Test mmu feature);
#endif //CONFIG_USE_LETTER_SHELL
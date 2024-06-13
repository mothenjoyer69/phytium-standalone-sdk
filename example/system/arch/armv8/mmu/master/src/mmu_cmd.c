/*
 * Copyright : (C) 2024 Phytium Information Technology, Inc.
 * All Rights Reserved.
 * 
 * This program is OPEN SOURCE software: you can redistribute it and/or modify it
 * under the terms of the Phytium Public License as published by the Phytium Technology Co.,Ltd,
 * either version 1.0 of the License, or (at your option) any later version.
 * 
 * This program is distributed in the hope that it will be useful,but WITHOUT ANY WARRANTY;
 * without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the Phytium Public License for more details.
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
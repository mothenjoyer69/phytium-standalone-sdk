/*
 * Copyright : (C) 2022 Phytium Information Technology, Inc. 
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
 * FilePath: cmd_exception.c
 * Date: 2022-06-08 08:41:00
 * LastEditTime: 2022-06-08 08:41:01
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
/***************************** Include Files *********************************/
#include <string.h>
#include <stdio.h>
#include "strto.h"
#include "kernel.h"

#include "sdkconfig.h"
#include "ft_types.h"
#include "ft_debug.h"
#include "ft_assert.h"
#include "ft_io.h"

#include "mmu.h"

#include "../src/shell.h"

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/************************** Variable Definitions *****************************/

/*****************************************************************************/
#ifdef __aarch64__
static int FExcOpsInvalidMemAccess(void)
{
    static char buf[64] = {0};

    buf[0] = 'A';
    buf[32] = 'B';
    printf("buf @%p buf[0] = %c, buf[32] = %c\r\n", 
            buf, buf[0], buf[32]);
    FSetTlbAttributes((uintptr)buf, sizeof(buf), MT_NORMAL | MT_RO | MT_NS);
    buf[0] = 'a'; /* cause sync error */

    return 0;
}
#else

static int FExcOpsDataAbort(void)
{
    u32 *old_data = NULL;
    u32 new_data = *old_data; /* invalid data access to trap Data abort */

    return 0;
}

#endif

static void FExcCmdUsage(void)
{
    printf("usage:\r\n");
#ifdef __aarch64__
	printf("    exc sync-err\r\n");
    printf("        -- cause sync error\r\n");
#else
	printf("    exc data-abort\r\n");
    printf("        -- cause data abort\r\n");
#endif
}

static int FExcCmdEntry(int argc, char *argv[])
{
    int ret = 0;

    if (argc < 2)
	{
		FExcCmdUsage();
        return -1;
	}

#ifdef __aarch64__
    if (!strcmp(argv[1], "sync-err"))
    {
        printf("CAUTION: will lead to sync error !!! \r\n");
        ret = FExcOpsInvalidMemAccess();
    }
#else
    if (!strcmp(argv[1], "data-abort"))
    {
        printf("CAUTION: will lead to data abort !!! \r\n");
        ret = FExcOpsDataAbort();
    }
#endif

    return ret;
}

SHELL_EXPORT_EXIT_MSG(exc) =
{
    {0, "success"},
    {-1, "input args is not enough"},
    {-2, "invalid input args"}
};

SHELL_EXPORT_CMD_MSG(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), exc, FExcCmdEntry, exception debug);
/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-11-19 10:45:28
 * @LastEditTime: 2021-11-19 13:18:04
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#include <string.h>
#include <stdio.h>
#include "strto.h"
#include "ft_types.h"
#include "ft_debug.h"
#include "../src/shell.h"
#include "mem_perf.h"

/* memory_perf 200 0x100000 */
static int MemoryPerfEntry(int argc, char *argv[])
{
    memory_perf(argc, argv);
    return 0;
}
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), memperf, MemoryPerfEntry, memperf bench test);
/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-11-19 08:43:50
 * @LastEditTime: 2021-11-19 17:07:44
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
#include "coremark.h"

static int CoremarkBenchEntry(int argc, char *argv[])
{
    coremark_main(argc, argv);
    return 0;
}
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), coremark, CoremarkBenchEntry, coremark bench test);
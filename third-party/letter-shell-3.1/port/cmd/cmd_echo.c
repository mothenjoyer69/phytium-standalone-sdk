/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-09-22 15:17:42
 * @LastEditTime: 2021-09-22 15:21:09
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "../src/shell.h"
#include "ft_io.h"
#include "ft_types.h"

static void EchoCmdUsage()
{
	printf("usage:\r\n");
	printf("    echo [str] [str] \r\n");
    printf("         printf to shell\r\n");
}

static int EchoCmdEntry(int argc, char *argv[])
{
    int loop;

    if(argc < 2)
	{
		EchoCmdUsage();
        return -1;
	}

    for (loop = 1; loop < argc; loop++)
    {
        printf("%s", argv[loop]);
    }

    printf("\r\n");
    return 0;
}
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), echo, EchoCmdEntry, printf string to shell prompt);
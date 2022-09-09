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
 * FilePath: cmd_spiffs.c
 * Date: 2022-03-30 13:42:53
 * LastEditTime: 2022-03-30 13:42:54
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

#include "../src/shell.h"
#include "spiffs_ops.h"

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/************************** Variable Definitions *****************************/

/*****************************************************************************/
static void SpiffsCmdUsage()
{
    printf("usage:\r\n");
    printf("    spiffs init 0x<phy addr> 0x<phy size>\r\n");
    printf("        -- init spiffs and assign flash memory from 'phy addr' space 'phy size'\r\n");
    printf("    spiffs deinit\r\n");
    printf("        -- deinit spiffs\r\n");
    printf("    spiffs mount  <do format>\r\n");
    printf("        -- mount spiffs file system, you may format memory\r\n");
    printf("    spiffs unmount\r\n");
    printf("        -- unmount spiffs file system\r\n");
    printf("    spiffs status\r\n");
    printf("        -- get spiffs status\r\n");
    printf("    spiffs create <file name>\r\n");
    printf("        -- create file 'file name'\r\n");
    printf("    spiffs write <file name> <str>\r\n");
    printf("        -- write string 'str' to file 'file name', create if file not exist\r\n");
    printf("    spiffs read <file name>\r\n");
    printf("        -- read from file 'file name'\r\n");
    printf("    spiffs ls <path name>\r\n");
    printf("        -- list all files in 'path name'\r\n");
    printf("    spiffs remove <file name prefix>\r\n");
    printf("        -- remove all files match 'file name prefix'\r\n");
    printf("    spiffs auto\r\n");
    printf("        -- auto test spiffs in qspi flash\r\n");
}

static int SpiffsCmdEntry(int argc, char *argv[])
{
    int ret = 0;

    if (argc < 2)
	{
		SpiffsCmdUsage();
        return -1;
	} 

    if (!strcmp(argv[1], "init"))
    {
        u32 phy_addr = 7 * SZ_1M;
        u32 phy_size = SZ_1M;
        if (argc >= 3)
        {
            phy_addr = (u32)simple_strtoul(argv[2], NULL, 16);
        }

        if (argc >= 4)
        {
            phy_size = (u32)simple_strtoul(argv[3], NULL, 16);
        }

        ret = FSpiffsOpsInit(phy_addr, phy_size);
    }
    else if (!strcmp(argv[1], "deinit"))
    {
        FSpiffsOpsDeInit();
    }
    else if (!strcmp(argv[1], "mount"))
    {
        boolean do_format = FALSE;
        if (argc >= 3)
        {
            do_format = TRUE;
            printf("flash will be formated if medium not okay for spiffs !!! \r\n");
        }

        ret = FSpiffsOpsMount(do_format);
    }
    else if (!strcmp(argv[1], "unmount"))
    {
        FSpiffsOpsUnmount();
    }
    else if (!strcmp(argv[1], "status"))
    {
        ret = FSpiffsOpsStatus();
    }
    else if (!strcmp(argv[1], "create"))
    {
        const char *file_name = "test.txt";
        if (argc >= 3)
        {
            file_name = argv[2];
        }

        ret = FSpiffsOpsCreateFile(file_name);
    }
    else if (!strcmp(argv[1], "write"))
    {
        const char *file_name = "test.txt";
        const char *str = "hello qspi nor flash spiffs";

        if (argc >= 3)
        {
            file_name = argv[2];
        }

        if (argc >= 4)
        {
            str = argv[3];
        }

        ret = FSpiffsOpsWriteFile(file_name, str);
    }
    else if (!strcmp(argv[1], "read"))
    {
        const char *file_name = "test.txt";
        if (argc >= 3)
        {
            file_name = argv[2];
        }

        ret = FSpiffsOpsReadFile(file_name);
    }
    else if (!strcmp(argv[1], "ls"))
    {
        ret = FSpiffsOpsListAll();
    }
    else if (!strcmp(argv[1], "remove"))
    {
        if (argc < 3)
        {
            SpiffsCmdUsage();
            return -1;
        }

        const char *file_prefix = argv[2];
        ret = FSpiffsOpsRemoveFile(file_prefix);
    }
    else if (!strcmp(argv[1], "auto"))
    {
        FSpiffsOpsAutoTest();
    }

    return ret;
}

SHELL_EXPORT_EXIT_MSG(spiffs) = 
{
    {0, "success"},
    {-1, "input args is not enough"},
    {-2, "invalid input args"},
    {FSPIFFS_OPS_INIT_FAILED, "init spiffs failed"},
    {FSPIFFS_OPS_ALREADY_INITED, "already inited"},
    {FSPIFFS_OPS_NOT_YET_MOUNT, "spiffs not yet mount"},
    {FSPIFFS_OPS_OPEN_FILE_FAILED, "open file failed"},
    {FSPIFFS_OPS_WRITE_FILE_FAILED, "write file failed"},
    {FSPIFFS_OPS_READ_FILE_FAILED, "read file failed"},
    {FSPIFFS_OPS_MOUNT_FAILED, "mount spiffs failed"},
    {FSPIFFS_OPS_FORMAT_FAILED, "format spiffs failed"},
    {FSPIFFS_OPS_REMOVE_FILE_FAILED, "remove file failed"},
    {FSPIFFS_OPS_CLOSE_FILE_FAILED, "close file failed"}
};

SHELL_EXPORT_CMD_MSG(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), spiffs, SpiffsCmdEntry, test file system spiffs);
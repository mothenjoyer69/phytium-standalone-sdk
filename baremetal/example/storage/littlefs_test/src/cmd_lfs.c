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
 * FilePath: cmd_lfs.c
 * Date: 2022-04-06 17:43:22
 * LastEditTime: 2022-04-06 17:43:22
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
#include "lfs_ops.h"
/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/************************** Variable Definitions *****************************/

/*****************************************************************************/

static void LfsCmdUsage()
{
    printf("usage:\r\n");
#ifdef CONFIG_LITTLE_FS_DRY_RUN
    printf("    lfs init <dry run type>\r\n");
    printf("        -- init little-fs in dry-run mode \r\n");
    printf("            dry run type = ram | file\r\n");
#else
    printf("    lfs init\r\n");
    printf("        -- init little-fs with flash\r\n");
#endif
    printf("    lfs deinit \r\n");
    printf("        -- deinit little-fs \r\n");
    printf("    lfs mount <do format>\r\n");
    printf("        -- mount little-fs file system\r\n");
    printf("    lfs unmount\r\n");
    printf("        -- unmount little-fs file system\r\n");
    printf("    lfs create <file name>\r\n");
    printf("        -- create file 'file name'\r\n");
    printf("    lfs write <file name> <str>\r\n");
    printf("        -- write string 'str' to file 'file name'\r\n");
    printf("    lfs read <file name>\r\n");
    printf("        -- read from file 'file name'\r\n");
    printf("    lfs remove <file name>\r\n");
    printf("        -- remove file 'file name'\r\n");
    printf("    lfs ls\r\n");
    printf("        -- list all files and dirs on mount point\r\n");
    printf("    lfs status\r\n");
    printf("        -- print status info of file system\r\n");
#ifdef CONFIG_LITTLE_FS_DRY_RUN
    printf("    lfs dry-run <run> <cycle> <details>\r\n");
    printf("        -- dry-run test of little-fs, test for 'run' times, each time 'cycle' file ops\r\n");
#endif
}

static int LfsCmdEntry(int argc, char *argv[])
{
    int ret = 0;

    if (argc < 2)
	{
		LfsCmdUsage();
        return -1;
	}

    if (!strcmp(argv[1], "init"))
    {
#ifdef CONFIG_LITTLE_FS_DRY_RUN
        FLfsPortType type = FLFS_PORT_TO_DRY_RUN_IN_RAM;
        if ((argc >= 3) && (!strcmp(argv[2], "file")))
        {
            type = FLFS_PORT_TO_DRY_RUN_IN_FILE;
        }

        ret = FLfsOpsInit(type);
#else
        ret = FLfsOpsInit(FLFS_PORT_TO_FSPIM);
#endif
    }
    else if (!strcmp(argv[1], "deinit"))
    {
        FLfsOpsDeInit();
    }
    else if (!strcmp(argv[1], "mount"))
    {
        boolean format = FALSE;
        if (argc >= 3)
        {
            format = TRUE;
            printf("flash will be formated if file system is not okay !!! \r\n");
        }

        ret = FLfsOpsMount(format);
    }
    else if (!strcmp(argv[1], "unmount"))
    {
        ret = FLfsOpsUnmount();
    }
    else if (!strcmp(argv[1], "create"))
    {
        const char *file_name = "bootcount.txt";

        if (argc >= 3)
        {
            file_name = argv[2];
        }

        ret = FLfsOpsCreateFile(file_name);
    }
    else if (!strcmp(argv[1], "write"))
    {
        const char *file_name = "bootcount.txt";
        const char *str = "record boot count num";

        if (argc >= 3)
        {
            file_name = argv[2];
        }

        if (argc >= 4)
        {
            str = argv[3];
        }

        ret = FLfsOpsWriteFile(file_name, str);
    }
    else if (!strcmp(argv[1], "read"))
    {
        const char *file_name = "bootcount.txt";

        if (argc >= 3)
        {
            file_name = argv[2];
        }

        ret = FLfsOpsReadFile(file_name);
    }
    else if (!strcmp(argv[1], "remove"))
    {
        const char *file_name = "bootcount.txt";

        if (argc >= 3)
        {
            file_name = argv[2];
        }

        ret = FLfsOpsRemoveFile(file_name);   
    }
    else if (!strcmp(argv[1], "ls"))
    {
        ret = FLfsOpsListAllFiles();
    }
    else if (!strcmp(argv[1], "status"))
    {
        ret = FLfsOpsStatus();
    }
#ifdef CONFIG_LITTLE_FS_DRY_RUN
    else if (!strcmp(argv[1], "dry-run"))
    {
        fsize_t run_num = 10;
        fsize_t cycle_num = 150;
        boolean details = FALSE;
        if (argc >= 3)
        {
            run_num = (fsize_t)simple_strtoul(argv[2], NULL, 10);
        }

        if (argc >= 4)
        {
            cycle_num = (fsize_t)simple_strtoul(argv[3], NULL, 10);
        }

        if (argc >= 5)
        {
            details = TRUE;
        }

        ret = FLfsOpsDryRun(run_num, cycle_num, details);
    }
#endif

    return ret;
}

SHELL_EXPORT_EXIT_MSG(lfs) =
{
    {0, "success"},
    {-1, "input args is not enough"},
    {-2, "invalid input args"},

    {FLFS_OPS_ALREADY_MOUNTED, "little-fs already mounted"},
    {FLFS_OPS_INIT_FAILED, "little-fs init failed"},
    {FLFS_OPS_FORMAT_FAILED, "little-fs format failed"},
    {FLFS_OPS_NOT_YET_MOUNT, "little-fs not yet mounted"},
    {FLFS_OPS_OPEN_FILE_FAILED, "open file failed"},
    {FLFS_OPS_MOUNT_FAILED, "little-fs mount failed"},
    {FLFS_OPS_SEEK_FILE_FAILED, "seek file position failed"},
    {FLFS_OPS_WRITE_FILE_FAILED, "write file failed"},
    {FLFS_OPS_READ_FILE_FAILED, "read file failed"},
    {FLFS_OPS_REMOVE_FILE_FAILED, "remove file failed"}
};

SHELL_EXPORT_CMD_MSG(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), lfs, LfsCmdEntry, test file system little-fs);
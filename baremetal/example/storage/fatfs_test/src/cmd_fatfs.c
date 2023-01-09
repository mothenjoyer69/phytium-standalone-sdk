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
 * FilePath: cmd_fatfs.c
 * Date: 2022-02-11 13:33:10
 * LastEditTime: 2022-02-17 17:53:55
 * Description:  This files is for implmentation of USB-FATFS shell commands
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhugengyu  2022/11/7   init commit
 */


#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "strto.h"

#include "fassert.h"
#include "fdebug.h"
#include "fparameters.h"

#include "shell.h"
#include "ff_utils.h"

static ff_fatfs ram_fatfs;
static ff_fatfs tf_fatfs;
static ff_fatfs emmc_fatfs;
static ff_fatfs usb_fatfs;
static ff_fatfs sata_fatfs;
static ff_fatfs sata_pcie_fatfs;
static TCHAR path_buff[256];

static void FatfsUsage()
{
    printf("usage:\r\n");
    printf("    fatfs <storage> init <format>\r\n");
    printf("        -- mount fatfs, storage will be formmatted if file system nok\r\n");
    printf("    fatfs <storage> format\r\n");
    printf("        -- force to format fatfs of storage\r\n");
    printf("    fatfs <storage> info\r\n");
    printf("        -- print fatfs info of storage\r\n");
    printf("    fatfs <storage> write <filename>\r\n");
    printf("        -- write file to fatfs of storage\r\n");
    printf("    fatfs <storage> read <filename>\r\n");
    printf("        -- read file in fatfs of storage\r\n");
    printf("    fatfs <storage> delete <filename>\r\n");
    printf("        -- delete file in fatfs of storage\r\n");
    printf("    fatfs <storage> list <filename>\r\n");
    printf("        -- list all files in fatfs of storage\r\n");
    printf("    fatfs <storage> mege <filename> <sz_mb>\r\n");
    printf("        -- create large file in fatfs of storage\r\n");
    printf("    fatfs <storage> cycle\r\n");
    printf("        -- run cycle test in storage\r\n");
    printf("    fatfs <storage> bench\r\n");
    printf("        -- run speed bench in storage\r\n");
    printf("    fatfs <storage> auto\r\n");
    printf("        -- run auto test in fatfs of storage\r\n");
}

static const char *FatfsGetMountPoint(const char *storage, ff_fatfs **fs_p)
{
    FASSERT(fs_p);
    const char *mount_point = FF_RAM_DISK_MOUNT_POINT;

    if (!strcmp(storage, "ram"))
    {
        mount_point = FF_RAM_DISK_MOUNT_POINT;
        *fs_p = &ram_fatfs;
    }
    else if (!strcmp(storage, "tf"))
    {
#if defined(CONFIG_FATFS_SDMMC_FSDMMC_TF)
        mount_point = FF_FSDMMC_TF_DISK_MOUNT_POINT;
#elif defined(CONFIG_FATFS_SDMMC_FSDIO_TF)
        mount_point = FF_FSDIO_TF_DISK_MOUNT_POINT;
#endif
        *fs_p = &tf_fatfs;
    }
    else if (!strcmp(storage, "emmc"))
    {
        mount_point = FF_FSDIO_EMMC_DISK_MOUNT_POINT;
        *fs_p = &emmc_fatfs;
    }
    else if (!strcmp(storage, "usb"))
    {
        mount_point = FF_USB_DISK_MOUNT_POINT;
        *fs_p = &usb_fatfs;
    }
    else if (!strcmp(storage, "fsata"))
    {
        mount_point = FF_SATA_DISK_MOUNT_POINT;
        *fs_p = &sata_fatfs;
    }
    else if (!strcmp(storage, "psata"))
    {
        mount_point = FF_SATA_PCIE_DISK_MOUNT_POINT;
        *fs_p = &sata_pcie_fatfs;
    }

    return mount_point;
}

static void FatfsGetFormat(const char *format, MKFS_PARM *opt)
{
    FASSERT(opt);
    memset(opt, 0, sizeof(*opt));

    if (!strcmp(format, "fat"))
    {
        opt->fmt = FM_FAT;
    }
    else if (!strcmp(format, "fat32"))
    {
        opt->fmt = FM_FAT32;
    }
    else if (!strcmp(format, "exfat"))
    {
        opt->fmt = FM_EXFAT;
    }
}

static int FatfsCmdEntry(int argc, char *argv[])
{
    int ret = 0;
    const char *mount_point = FF_RAM_DISK_MOUNT_POINT;
    const char *file_path = "logfile.txt";
    ff_fatfs *cur_fs = NULL;

    if (argc < 2)
    {
        FatfsUsage();
        return -1;
    }

    if (argc > 1)
    {
        mount_point = FatfsGetMountPoint(argv[1], &cur_fs);
        if ((NULL == mount_point) || (NULL == cur_fs))
        {
            return -2;
        }

        printf("mount point = %s\r\n", mount_point);
    }

    if (!strcmp(argv[2], "init"))
    {
        MKFS_PARM opt = {0};
        opt.fmt = FM_EXFAT;

        if (argc > 3)
        {
            FatfsGetFormat(argv[3], &opt);
        }

        sprintf(path_buff, "%s", mount_point);
        ret = ff_setup(cur_fs, path_buff, &opt, FALSE);
    }
    else if (!strcmp(argv[2], "format"))
    {
        MKFS_PARM opt = {0};
        opt.fmt = FM_EXFAT;

        if (argc > 3)
        {
            FatfsGetFormat(argv[3], &opt);
        }

        sprintf(path_buff, "%s", mount_point);
        ret = ff_setup(cur_fs, path_buff, &opt, TRUE);
    }
    else if (!strcmp(argv[2], "info"))
    {
        sprintf(path_buff, "%s", mount_point);
        ff_dump_info(path_buff);
    }
    else if (!strcmp(argv[2], "write"))
    {
        if (argc > 3)
        {
            file_path = argv[3];
        }

        sprintf(path_buff, "%s/%s", mount_point, file_path);
        printf("modify file %s\r\n", path_buff);
        ret = ff_append_test(path_buff);
    }
    else if (!strcmp(argv[2], "read"))
    {
        if (argc > 3)
        {
            file_path = argv[3];
        }

        sprintf(path_buff, "%s/%s", mount_point, file_path);
        ret = ff_read_test(path_buff);
    }
    else if (!strcmp(argv[2], "delete"))
    {
        if (argc > 3)
        {
            file_path = argv[3];
        }

        sprintf(path_buff, "%s/%s", mount_point, file_path);
        ret = ff_delete_test(path_buff);
    }
    else if (!strcmp(argv[2], "list"))
    {
        sprintf(path_buff, "%s", mount_point);
        printf("list path %s\r\n", path_buff);
        ret = ff_list_test(path_buff);
    }
    else if (!strcmp(argv[2], "cycle"))
    {
        u32 cyc = 3;

        if (argc > 3)
        {
            cyc = (u32)simple_strtoul(argv[3], NULL, 10);
        }

        sprintf(path_buff, "%s", mount_point);
        ret = ff_cycle_test(path_buff, cyc);
    }
    else if (!strcmp(argv[2], "mega"))
    {
        u32 mb_sz = 256;

        if (argc > 3)
        {
            file_path = argv[3];
        }

        if (argc > 4)
        {
            mb_sz = (u32)simple_strtoul(argv[4], NULL, 10);
        }

        sprintf(path_buff, "%s/%s", mount_point, file_path);
        ret = ff_big_file_test(path_buff, mb_sz);
        if (0 == ret)
        {
            sprintf(path_buff, "%s", mount_point);
            ret = ff_list_test(path_buff);
        }
    }
    else if (!strcmp(argv[2], "bench"))
    {
        u32 sectors = 30000;

        if (argc > 3)
        {
            sectors = (u32)simple_strtoul(argv[3], NULL, 10);
        }

        sprintf(path_buff, "%s", mount_point);
        ret = ff_speed_bench(path_buff, sectors);
    }
    else if (!strcmp(argv[2], "auto"))
    {
        MKFS_PARM opt = {0};
        opt.fmt = FM_EXFAT;

        sprintf(path_buff, "%s", mount_point);
        ret = ff_setup(cur_fs, path_buff, &opt, FALSE);

        if (0 == ret)
        {
            ret = ff_basic_test(mount_point, file_path);
        }
    }

    return ret;
}

SHELL_EXPORT_EXIT_MSG(fatfs) =
{
    {-1, "input arg invalid"},
    {0, "success"}
};

SHELL_EXPORT_CMD_MSG(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), fatfs, FatfsCmdEntry, test fatfs);
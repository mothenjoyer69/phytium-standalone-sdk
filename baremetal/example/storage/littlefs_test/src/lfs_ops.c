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
 * FilePath: lfs_ops.c
 * Date: 2022-04-06 17:43:59
 * LastEditTime: 2022-04-06 17:43:59
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
/***************************** Include Files *********************************/
#include <string.h>

#include "kernel.h"
#include "ft_debug.h"
#include "ft_assert.h"

#include "sdkconfig.h"

#include "lfs_ops.h"

#ifdef CONFIG_LITTLE_FS_DRY_RUN
#include "lfs_testbd.h"
#endif
/**************************** Type Definitions *******************************/
#define FLFS_IO_BUF_LEN         128
#define FLFS_FILE_NAME_MAX      128
#define FLFS_MOUNT_POINT        "/"

/************************** Variable Definitions *****************************/

/***************** Macros (Inline Functions) Definitions *********************/
#define FLFS_DEBUG_TAG "LFS-OPS"
#define FLFS_ERROR(format, ...)   FT_DEBUG_PRINT_E(FLFS_DEBUG_TAG, format, ##__VA_ARGS__)
#define FLFS_WARN(format, ...)    FT_DEBUG_PRINT_W(FLFS_DEBUG_TAG, format, ##__VA_ARGS__)
#define FLFS_INFO(format, ...)    FT_DEBUG_PRINT_I(FLFS_DEBUG_TAG, format, ##__VA_ARGS__)
#define FLFS_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FLFS_DEBUG_TAG, format, ##__VA_ARGS__)

#define FTESTDB_CHECK(express, err, msg, ...)  \
    do                                         \
    {                                          \
        err = express;                         \
        if (0 != err)                          \
        {                                      \
            FLFS_ERROR(msg, ##__VA_ARGS__);    \
            goto err_exit;                     \
        }                                      \
    } while (0)
/************************** Function Prototypes ******************************/

/************************** Variable Definitions *****************************/
static boolean lfs_inited = FALSE;
static boolean lfs_mounted = FALSE;
static FLfs instance;
static u8 lfs_rw_buf[FLFS_IO_BUF_LEN] = {0};

/*****************************************************************************/
int FLfsOpsInit(FLfsPortType type)
{
    if (TRUE == lfs_inited)
    {
        FLFS_ERROR("already inited !!!");
        return FLFS_OPS_INIT_FAILED;
    }

    memset(&instance, 0 , sizeof(instance));
    int ret = FLfsInitialize(&instance, type);

    if (FLFS_PORT_OK == ret)
    {
        printf("little-fs init success !!! \r\n");
        lfs_inited = TRUE;
    }

    return (FLFS_PORT_OK != ret) ? FLFS_OPS_INIT_FAILED: FLFS_OPS_OK;
}

void FLfsOpsDeInit(void)
{
    if (FALSE == lfs_inited)
    {
        FLFS_ERROR("not yet init !!!");
        return;
    }

    FLfsDeInitialize(&instance);
    lfs_inited = FALSE;
    printf("little-fs deinited !!! \r\n");
    return;
}

int FLfsOpsMount(boolean do_format)
{
    if (TRUE == lfs_mounted)
    {
        FLFS_ERROR("little-fs already mounted !!!");
        return FLFS_OPS_ALREADY_MOUNTED;
    }

    lfs_t *lfs = &instance.lfs;
    int ret = FLFS_OPS_OK;
    static struct lfs_config config;

    memset(&config, 0, sizeof(config));
    config = *FLfsGetDefaultConfig();
    int err = lfs_mount(lfs, &config);

    if (do_format)
    {
        err = lfs_format(lfs, &config);
        if (LFS_ERR_OK != err)
        {
            FLFS_ERROR("format failed: %d", err);
            ret = FLFS_OPS_FORMAT_FAILED;
            goto err_exit;
        }
        else
        {
            err = lfs_mount(lfs, &config);
        }        
    }

    if (LFS_ERR_OK != err)
    {
        FLFS_ERROR("mount little-fs failed: %d", err);
        ret = FLFS_OPS_MOUNT_FAILED;
        goto err_exit;
    }

    lfs_mounted = TRUE;
    printf("mount little-fs success !!!\r\n");
err_exit:
    return ret;
}

int FLfsOpsUnmount(void)
{
    if (FALSE == lfs_mounted)
    {
        FLFS_ERROR("little-fs not yet mounted !!!");
        return FLFS_OPS_ALREADY_MOUNTED;
    }

    lfs_t *lfs = &instance.lfs;
    lfs_unmount(lfs);
    lfs_mounted = FALSE;
    printf("little-fs unmounted !!! \r\n");
    return FLFS_OPS_OK;
}

int FLfsOpsCreateFile(const char *file_name)
{
    FASSERT_MSG(((file_name) && (strlen(file_name) > 0)), "invalid file name");
    if (FALSE == lfs_mounted)
    {
        FLFS_ERROR("little-fs not yet mounted !!!");
        return FLFS_OPS_ALREADY_MOUNTED;
    }

    lfs_t *lfs = &instance.lfs;
    static lfs_file_t file;
    int ret = FLFS_OPS_OK;

    memset(&file, 0, sizeof(file));
    int err = lfs_file_open(lfs, &file, file_name, LFS_O_RDWR | LFS_O_CREAT);
    if (LFS_ERR_OK > err)
    {
        FLFS_ERROR("open file %s failed: %d", file_name, err);
        ret = FLFS_OPS_OPEN_FILE_FAILED;
        goto err_exit;
    }

    printf("create file %s success !!!\r\n", file_name);

err_exit:
    (void)lfs_file_close(lfs, &file);
    return ret;    
}

int FLfsOpsWriteFile(const char *file_name, const char *str)
{
    FASSERT_MSG(((file_name) && (strlen(file_name) > 0)), "invalid file name");
    if (FALSE == lfs_mounted)
    {
        FLFS_ERROR("little-fs not yet mounted !!!");
        return FLFS_OPS_ALREADY_MOUNTED;
    }

    lfs_t *lfs = &instance.lfs;
    static lfs_file_t file;
    int ret = FLFS_OPS_OK;

    memset(&file, 0, sizeof(file));
    int err = lfs_file_open(lfs, &file, file_name, LFS_O_RDWR | LFS_O_CREAT);
    if (LFS_ERR_OK != err)
    {
        FLFS_ERROR("open file %s failed: %d", file_name, err);
        return FLFS_OPS_OPEN_FILE_FAILED;
    }

    /* seek to the beg of file */
    err = lfs_file_rewind(lfs, &file);
    if (LFS_ERR_OK != err)
    {
        FLFS_ERROR("adjust file %s pos failed: %d", file_name, err);
        ret = FLFS_OPS_SEEK_FILE_FAILED;
        goto err_exit;
    }

    err = lfs_file_write(lfs, &file, (const void *)str, strlen(str) + 1);
    if (err != (int)(strlen(str) + 1))
    {
        FLFS_ERROR("write file %s failed: %d", file_name, err);
        ret = FLFS_OPS_WRITE_FILE_FAILED;
        goto err_exit;
    }

    printf("write %s with %d bytes success !!!\r\n", 
           file_name, strlen(str) + 1);

err_exit:
    (void)lfs_file_close(lfs, &file);
    return ret;    
}

int FLfsOpsReadFile(const char *file_name)
{
    FASSERT_MSG(((file_name) && (strlen(file_name) > 0)), "invalid file name");
    if (FALSE == lfs_mounted)
    {
        FLFS_ERROR("little-fs not yet mounted !!!");
        return FLFS_OPS_ALREADY_MOUNTED;
    }

    lfs_t *lfs = &instance.lfs;
    static lfs_file_t file;
    int ret = FLFS_OPS_OK;

    memset(&file, 0, sizeof(file));
    int err = lfs_file_open(lfs, &file, file_name, LFS_O_RDWR | LFS_O_CREAT);
    if (LFS_ERR_OK != err)
    {
        FLFS_ERROR("open file %s failed: %d", file_name, err);
        return FLFS_OPS_OPEN_FILE_FAILED;
    }

    /* seek to the beg of file */
    err = lfs_file_rewind(lfs, &file);
    if (LFS_ERR_OK != err)
    {
        FLFS_ERROR("adjust file %s pos failed: %d", file_name, err);
        ret = FLFS_OPS_SEEK_FILE_FAILED;
        goto err_exit;
    }

    err = lfs_file_read(lfs, &file, lfs_rw_buf, FLFS_IO_BUF_LEN);
    if (err < LFS_ERR_OK)
    {
        FLFS_ERROR("read file %s failed: %d", file_name, err);
        ret = FLFS_OPS_READ_FILE_FAILED;
        goto err_exit;
    }

    fsize_t rd_len = (fsize_t)err;
    printf("read %s with %d bytes success \r\n", 
            file_name, rd_len);
    FtDumpHexByte(lfs_rw_buf, rd_len);

err_exit:
    (void)lfs_file_close(lfs, &file);
    return ret;     
}

int FLfsOpsRemoveFile(const char *file_name)
{
    FASSERT_MSG(((file_name) && (strlen(file_name) > 0)), "invalid file name");
    if (FALSE == lfs_mounted)
    {
        FLFS_ERROR("little-fs not yet mounted !!!");
        return FLFS_OPS_NOT_YET_MOUNT;
    }

    lfs_t *lfs = &instance.lfs;
    int err = lfs_remove(lfs, file_name);
    if (LFS_ERR_OK != err)
    {
        FLFS_ERROR("remove file %s failed !!!", file_name);
        return FLFS_OPS_REMOVE_FILE_FAILED;
    }

    printf("remove file %s success !!!\r\n", file_name);
    return FLFS_OPS_OK;
}

int FLfsOpsListAllFiles(void)
{
    if (FALSE == lfs_mounted)
    {
        FLFS_ERROR("little-fs not yet mounted !!!");
        return FLFS_OPS_NOT_YET_MOUNT;
    }

    lfs_t *lfs = &instance.lfs;
    static lfs_dir_t dir;
    static struct lfs_info info;

    memset(&dir, 0, sizeof(dir));
    memset(&info, 0, sizeof(info));

    int err = lfs_dir_open(lfs, &dir, FLFS_MOUNT_POINT);
    while (0 < lfs_dir_read(lfs, &dir, &info))
    {
        if (info.type == LFS_TYPE_REG)
        {
            printf("-- file %s, size 0x%x\r\n", info.name, info.size);
        }
        else if (info.type == LFS_TYPE_DIR)
        {
            printf("-- directory %s\r\n", info.name);
        }

        memset(&info, 0, sizeof(info));
    }

    lfs_dir_close(lfs, &dir);
    return FLFS_OPS_OK;
}

int FLfsOpsStatus(void)
{
    if (FALSE == lfs_mounted)
    {
        FLFS_ERROR("little-fs not yet mounted !!!");
        return FLFS_OPS_NOT_YET_MOUNT;
    }

    lfs_t *lfs = &instance.lfs;

    printf("%d blocks allocated, %d blocks free, totally %d blocks\r\n", 
            lfs_fs_size(lfs), 
            lfs->cfg->block_count - lfs_fs_size(lfs),
            lfs->cfg->block_count);
    return FLFS_OPS_OK;    
}

int FLfsOpsDryRun(fsize_t run_num, fsize_t cycle_num, boolean details)
{
    int ret = FLFS_OPS_OK;
    int err = 0;

#ifdef CONFIG_LITTLE_FS_DRY_RUN
    static const char *file_contents[] =
    {
        "[A little fail-safe filesystem designed for microcontrollers.]",
        "[**Power-loss resilience** - littlefs is designed to handle random power]",
        "[failures. All file operations have strong copy-on-write guarantees and if]",
        "[power is lost the filesystem will fall back to the last known good state.]",

        "[**Dynamic wear leveling** - littlefs is designed with flash in mind, and]",
        "[provides wear leveling over dynamic blocks. Additionally, littlefs can]",
        "[detect bad blocks and work around them.]",

        "[**Bounded RAM/ROM** - littlefs is designed to work with a small amount of]",
        "[memory. RAM usage is strictly bounded, which means RAM consumption does not]",
        "[change as the filesystem grows. The filesystem contains no unbounded]",
        "[recursion and dynamic memory is limited to configurable buffers that can be]",
        "[provided statically.]"
    };
    static char file_name_buf[FLFS_FILE_NAME_MAX + 1] = {0};
    static lfs_file_t file;
    static struct lfs_config config;
    static struct lfs_info info;

    lfs_t *lfs = &instance.lfs;
    const char *file_str = NULL;
    fsize_t file_str_len = 0;
    fsize_t run;
    lfs_ssize_t wr_size = 0;
    lfs_ssize_t rd_size = 0;
    int cycle;
    const fsize_t content_num = ARRAY_SIZE(file_contents);

    memset(&config, 0, sizeof(config));
    config = *FLfsGetDefaultConfig();

    printf("dry-run test run %d cycle %d in progress ...\r\n", run_num, cycle_num);
    FTESTDB_CHECK(lfs_format(lfs, &config), err, "format lfs failed: %d", err);
    for (run = 0; run < run_num; run++)
    {
        printf("  run %d beg...\r\n", run);
        FTESTDB_CHECK(lfs_mount(lfs, &config), err, "mount lfs failed: %d", err);
        for (cycle = 0; cycle < (int)cycle_num; cycle++)
        {
            file_str = file_contents[cycle % content_num];
            file_str_len = strlen(file_str) + 1;
            (void)snprintf(file_name_buf, FLFS_FILE_NAME_MAX, "file%d.txt", cycle); 

            memset(&file, 0, sizeof(file));
            FTESTDB_CHECK(lfs_file_open(lfs, &file, (const char *)file_name_buf, LFS_O_WRONLY | LFS_O_CREAT), err,
                          "failed to create file: %d", err);  
        
            wr_size = lfs_file_write(lfs, &file, file_str, file_str_len);
            if ((wr_size < 0) || (wr_size != (lfs_ssize_t)file_str_len))
            {
                FLFS_ERROR("failed to write: %d", wr_size);
                goto err_exit;
            }

            FTESTDB_CHECK(lfs_file_close(lfs, &file), err, "failed to close: %d", err);        
        }

        for (cycle = (int)cycle_num - 1; cycle >= 0; cycle--)
        {
            file_str = file_contents[cycle % content_num];
            file_str_len = strlen(file_str) + 1;
            (void)snprintf(file_name_buf, FLFS_FILE_NAME_MAX, "file%d.txt", cycle);

            memset(&file, 0, sizeof(file));
            memset(&info, 0, sizeof(info));
            FTESTDB_CHECK(lfs_file_open(lfs, &file, (const char *)file_name_buf, LFS_O_RDONLY), err, "faile to open file: %d", err);
            FTESTDB_CHECK(lfs_stat(lfs, (const char*)file_name_buf, &info), err, "failed to get file status: %d", err);

            rd_size = lfs_file_read(lfs, &file, lfs_rw_buf, file_str_len);
            if ((rd_size < 0) || (rd_size != (lfs_ssize_t)file_str_len) || 
                (0 != strncmp((const char*)lfs_rw_buf, file_str, file_str_len)))
            {
                FLFS_ERROR("failed to read: %d", rd_size);
                FtDumpHexByte(file_str, file_str_len);
                FtDumpHexByte(lfs_rw_buf, FLFS_IO_BUF_LEN);
                goto err_exit;
            }

            FTESTDB_CHECK(lfs_file_close(lfs, &file), err, "failed to close: %d", err);
        }

        for (cycle = 0; cycle < (int)cycle_num; cycle++)
        {
            file_str = file_contents[cycle % content_num];
            file_str_len = strlen(file_str) + 1;
            (void)snprintf(file_name_buf, FLFS_FILE_NAME_MAX, "file%d.txt", cycle);

            FTESTDB_CHECK(lfs_remove(lfs, file_name_buf), err, "failed to remove file: %d", err);           
        }

        printf("  cycle %d end...\r\n", cycle);
        FTESTDB_CHECK(lfs_unmount(lfs), err, "unmount lfs failed: %d", err);
    }

    lfs_testbd_dump_result(&config, details);
#endif

#ifdef CONFIG_LITTLE_FS_ON_FSPIM_SFUD
    FLFS_WARN("dry run could damage spi nor flash and time-consuming !!!");
#endif

err_exit:
    return err;
}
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
 * FilePath: spiffs_ops.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 08:24:47
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

/***************************** Include Files *********************************/
#include <string.h>

#include "kernel.h"
#include "sdkconfig.h"
#include "ft_assert.h"
#include "ft_debug.h"

#include "spiffs_port.h"
#include "spiffs_ops.h"
#ifdef CONFIG_SPIFFS_ON_FSPIM_SFUD
#include "fspim_spiffs_port.h"
#endif

#ifdef CONFIG_SPIFFS_ON_FQSPI_SFUD
#include "fqspi_spiffs_port.h"
#endif
/************************** Constant Definitions *****************************/
#define FSPIFFS_RW_BUF_SIZE             64

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/
/* 一个页大小两倍的一个RAM缓冲区, 用来加载和维护SPIFFS的逻辑页 */
static volatile u8 fspiffs_work_buf[FSPIFFS_LOG_PAGE_SIZE * 2] = {0};
static volatile u8 fspiffs_fds_buf[32 * 4] = {0};
static volatile u8 fspiffs_cache_buf[(FSPIFFS_LOG_PAGE_SIZE + 32) * 4] = {0};
static u8 fspiffs_rw_buf[FSPIFFS_RW_BUF_SIZE] = {0};
static FSpiffs instance;
static spiffs_config config;
static boolean spiffs_inited = FALSE;
/***************** Macros (Inline Functions) Definitions *********************/
#define FSPIFFS_DEBUG_TAG "SPIFFS-OPS"
#define FSPIFFS_ERROR(format, ...)   FT_DEBUG_PRINT_E(FSPIFFS_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSPIFFS_WARN(format, ...)    FT_DEBUG_PRINT_W(FSPIFFS_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSPIFFS_INFO(format, ...)    FT_DEBUG_PRINT_I(FSPIFFS_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSPIFFS_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FSPIFFS_DEBUG_TAG, format, ##__VA_ARGS__)

/************************** Function Prototypes ******************************/
int FSpiffsOpsInit(u32 addr_in_flash, u32 size_of_flash)
{
    int result = 0;

    if (TRUE == spiffs_inited)
    {
        return FSPIFFS_OPS_ALREADY_INITED;
    }

    memset(&config, 0, sizeof(config));
    config = *FSpiffsGetDefaultConfig();
    config.phys_addr = addr_in_flash; /* may use part of flash */
    config.phys_size = size_of_flash;

    memset(&instance, 0, sizeof(instance));
    instance.fs_addr = addr_in_flash;
    instance.fs_size = size_of_flash;

    result = FSpiffsInitialize(&instance, FSPIFFS_PORT_TO_FQSPI);
    if (FSPIFFS_PORT_OK != result)
    {
        FSPIFFS_ERROR("initialize spiffs failed");
        return FSPIFFS_OPS_INIT_FAILED;
    }

    spiffs_inited = TRUE;
    printf("spiffs init success !!!\r\n");
    return FSPIFFS_OPS_OK;
}

void FSpiffsOpsDeInit(void)
{
    FSpiffsDeInitialize(&instance);
    spiffs_inited = FALSE;
    printf("spiffs is deinited !!!\r\n");
}

int FSpiffsOpsMount(boolean do_format)
{
    int result = 0;

    if (do_format)
    {
        result = SPIFFS_mount(&instance.fs,
                            &config,
                            (u8_t *)fspiffs_work_buf,
                            (u8_t *)fspiffs_fds_buf,
                            sizeof(fspiffs_fds_buf),
                            (u8_t *)fspiffs_cache_buf,
                            sizeof(fspiffs_cache_buf),
                            NULL);

        /* try mount to get status of filesystem  */
        if ((SPIFFS_OK != result) && (SPIFFS_ERR_NOT_A_FS != result))
        {
            /* if not a valid filesystem, continue to format, 
                other error cannot handle, just exit */
            FSPIFFS_ERROR("mount spiffs failed: %d", result);
            return FSPIFFS_OPS_MOUNT_FAILED;            
        }

        /* must be unmounted prior to formatting */
        SPIFFS_unmount(&instance.fs);

        printf("format spiffs in progress ...\r\n");
        result = SPIFFS_format(&instance.fs);
        if (SPIFFS_OK != result)
        {
            FSPIFFS_ERROR("format spiffs failed: %d", result);
            return FSPIFFS_OPS_FORMAT_FAILED;
        }                
    }

    /* real mount */
    result = SPIFFS_mount(&instance.fs,
                        &config,
                        (u8_t *)fspiffs_work_buf,
                        (u8_t *)fspiffs_fds_buf,
                        sizeof(fspiffs_fds_buf),
                        (u8_t *)fspiffs_cache_buf,
                        sizeof(fspiffs_cache_buf),
                        NULL);
    if (SPIFFS_OK != result)
    {
        FSPIFFS_ERROR("remount spiffs failed: %d, you may format the medium first", result);
        return FSPIFFS_OPS_MOUNT_FAILED;
    }
    else
    {
        printf("mount spiffs success !!! \r\n");
        instance.fs_ready = TRUE;
    }

    return FSPIFFS_OPS_OK;
}

void FSpiffsOpsUnmount(void)
{
    SPIFFS_unmount(&instance.fs);
    instance.fs_ready = FALSE;
    printf("spiffs is unmounted\r\n");
}

int FSpiffsOpsCreateFile(const char *file_name)
{
    FASSERT((file_name) && (strlen(file_name) > 0));
    if (FALSE == instance.fs_ready)
    {
        FSPIFFS_ERROR("please mount file system first !!!");
        return FSPIFFS_OPS_NOT_YET_MOUNT;
    }

    int ret = FSPIFFS_OPS_OK;

    /* create file */
    s32_t result = SPIFFS_creat(&instance.fs, file_name, 0);
    if (result < 0)
    {
        FSPIFFS_ERROR("failed to create file %s", file_name);
        return FSPIFFS_OPS_OPEN_FILE_FAILED;
    }

    /* open file */
    spiffs_file fd = SPIFFS_open(&instance.fs, file_name, SPIFFS_RDONLY, 0);
    if (0 > fd)
    {
        FSPIFFS_ERROR("failed to open file %s errno %d", file_name, SPIFFS_errno(&instance.fs));
        return FSPIFFS_OPS_OPEN_FILE_FAILED;
    }

    /* check file status */
    static spiffs_stat status;
    memset(&status, 0, sizeof(status));
    result = SPIFFS_fstat(&instance.fs, fd, &status);
    if (result < 0)
    {
        FSPIFFS_ERROR("failed to get status of file %s errno %d", file_name, SPIFFS_errno(&instance.fs));
        ret = FSPIFFS_OPS_OPEN_FILE_FAILED;
        goto err_exit;
    }    

    if (0 != strcmp(status.name, file_name))
    {
        FSPIFFS_ERROR("created file name %s != %s", status.name, file_name);
        ret = FSPIFFS_OPS_OPEN_FILE_FAILED;
        goto err_exit;
    }

    if (0 != status.size)
    {
        FSPIFFS_ERROR("invalid file size %d", status.size);
        ret = FSPIFFS_OPS_OPEN_FILE_FAILED;
        goto err_exit;
    }

    printf("create file %s success !!!\r\n", file_name);

err_exit:
    (void)SPIFFS_close(&instance.fs, fd);
    return ret;
}

int FSpiffsOpsWriteFile(const char *file_name, const char *str)
{
    FASSERT((file_name) && (strlen(file_name) > 0));
    FASSERT(str);
    int ret = FSPIFFS_OPS_OK;
    const u32 wr_len = strlen(str) + 1;

    spiffs_file fd = SPIFFS_open(&instance.fs, file_name, SPIFFS_RDWR| SPIFFS_TRUNC, 0);
    if (0 > fd)
    {
        FSPIFFS_ERROR("failed to open file %s errno %d", file_name, SPIFFS_errno(&instance.fs));
        return FSPIFFS_OPS_OPEN_FILE_FAILED;
    }

    int result = SPIFFS_write(&instance.fs, fd, (void *)str, wr_len);
    if (result < 0)
    {
        FSPIFFS_ERROR("failed to write file %s errno %d", file_name, SPIFFS_errno(&instance.fs));
        ret = FSPIFFS_OPS_WRITE_FILE_FAILED;
        goto err_exit;
    }

    /* check file status */
    static spiffs_stat status;
    memset(&status, 0, sizeof(status));
    result = SPIFFS_fstat(&instance.fs, fd, &status);
    if (result < 0)
    {
        FSPIFFS_ERROR("failed to get status of file %s errno %d", file_name, SPIFFS_errno(&instance.fs));
        ret = FSPIFFS_OPS_WRITE_FILE_FAILED;
        goto err_exit;
    }  

    if (status.size != wr_len)
    {
        FSPIFFS_ERROR("file write size %ld != %ld", status.size, wr_len);
        ret = FSPIFFS_OPS_WRITE_FILE_FAILED;
        goto err_exit;
    }

    /* flush all pending writes from cache to flash */
    (void)SPIFFS_fflush(&instance.fs, fd);
    printf("write file %s with %d bytes success !!!\r\n", file_name, wr_len);
err_exit:
    (void)SPIFFS_close(&instance.fs, fd);
    return ret; 
}

int FSpiffsOpsReadFile(const char *file_name)
{
    FASSERT((file_name) && (strlen(file_name) > 0));
    int ret = FSPIFFS_OPS_OK;
    int result = SPIFFS_OK;

    if (FALSE == instance.fs_ready)
    {
        FSPIFFS_ERROR("please mount file system first !!!");
        return FSPIFFS_OPS_NOT_YET_MOUNT;
    }

    /* check file status */
    static spiffs_stat status;

    spiffs_flags open_flags = 0;

    /* open the file in read-only mode */
    open_flags = SPIFFS_RDWR;
    spiffs_file fd = SPIFFS_open(&instance.fs, file_name, open_flags, 0);
    if (0 > fd)
    {
        FSPIFFS_ERROR("failed to open file %s errno %d", file_name, SPIFFS_errno(&instance.fs));
        return FSPIFFS_OPS_OPEN_FILE_FAILED;
    }

    /* check file status */
    memset(&status, 0, sizeof(status));
    result = SPIFFS_fstat(&instance.fs, fd, &status);
    if (result < 0)
    {
        FSPIFFS_ERROR("failed to get status of file %s errno %d", file_name, SPIFFS_errno(&instance.fs));
        ret = FSPIFFS_OPS_OPEN_FILE_FAILED;
        goto err_exit;
    }

    s32_t offset = SPIFFS_lseek(&instance.fs, fd, 0, SPIFFS_SEEK_END);
    FSPIFFS_INFO("file size: %ld", offset);
    if ((s32_t)status.size != offset)
    {
        FSPIFFS_ERROR("file %s spiffs:%ld! = fs:%ld", file_name, status.size, offset);
        ret = FSPIFFS_OPS_OPEN_FILE_FAILED;
        goto err_exit;
    }

    memset(fspiffs_rw_buf, 0 , FSPIFFS_RW_BUF_SIZE);

    /* seek to offset and start read */
    if (0 > SPIFFS_lseek(&instance.fs, fd, 0, SPIFFS_SEEK_SET))
    {
        FSPIFFS_ERROR("seek file failed !!!");
        ret = FSPIFFS_OPS_READ_FILE_FAILED;
        goto err_exit;
    }

    FSPIFFS_INFO("read %s from position %ld", file_name, SPIFFS_tell(&instance.fs, fd));

    s32_t read_len = min((s32_t)FSPIFFS_RW_BUF_SIZE, (s32_t)status.size);
    s32_t read_bytes = SPIFFS_read(&instance.fs, fd, (void *)fspiffs_rw_buf, read_len);
    if (read_bytes < 0)
    {
        FSPIFFS_ERROR("failed to read file %s errno %d", file_name, SPIFFS_errno(&instance.fs));
        ret = FSPIFFS_OPS_READ_FILE_FAILED;
        goto err_exit;
    }

    printf("read file %s with %d bytes successfully !!!\r\n", 
            file_name, read_bytes);
    FtDumpHexByte(fspiffs_rw_buf, read_bytes);

err_exit : 
    /* close file */
    (void)SPIFFS_close(&instance.fs, fd);
    return ret;
}

int FSpiffsOpsListAll(void)
{
    int ret = FSPIFFS_OPS_OK;
    int result = SPIFFS_OK;

    if (FALSE == instance.fs_ready)
    {
        FSPIFFS_ERROR("please mount file system first !!!");
        return FSPIFFS_OPS_NOT_YET_MOUNT;
    }

    static spiffs_DIR dir;
    static struct spiffs_dirent entry;

    memset(&dir, 0, sizeof(dir));
    memset(&entry, 0, sizeof(entry));

    struct spiffs_dirent *cur_entry = &entry;
    (void)SPIFFS_opendir(&instance.fs, "/", &dir);

    while (NULL != (cur_entry = SPIFFS_readdir(&dir, cur_entry)))
    {
        printf("-- %s file-id: [0x%04x] page-id: [%d] file-size: %d\r\n", 
                cur_entry->name, 
                cur_entry->pix,
                cur_entry->obj_id, 
                cur_entry->size);
    }

    (void)SPIFFS_closedir(&dir);
    return ret;
}

int FSpiffsOpsRemoveFile(const char *file_prefix_name)
{
    FASSERT((file_prefix_name) && (strlen(file_prefix_name) > 0));
    int ret = FSPIFFS_OPS_OK;
    int result = SPIFFS_OK;

    if (FALSE == instance.fs_ready)
    {
        FSPIFFS_ERROR("please mount file system first !!!");
        return FSPIFFS_OPS_NOT_YET_MOUNT;
    }

    static spiffs_DIR dir;
    static struct spiffs_dirent entry;

    memset(&dir, 0, sizeof(dir));
    memset(&entry, 0, sizeof(entry));

    struct spiffs_dirent *cur_entry = &entry;
    spiffs_file fd = -1;
    (void)SPIFFS_opendir(&instance.fs, "/", &dir);

    while (NULL != (cur_entry = SPIFFS_readdir(&dir, cur_entry)))
    {
        if (0 == strncmp(file_prefix_name, (const char *)cur_entry->name, strlen(file_prefix_name)))
        {
            /* find one file match with file_prefix_name */
            fd = SPIFFS_open_by_dirent(&instance.fs, cur_entry, SPIFFS_RDWR, 0);
            if (fd < 0)
            {
                FSPIFFS_ERROR("failed to open file %s errno %d", cur_entry->name, SPIFFS_errno(&instance.fs));
                ret = FSPIFFS_OPS_OPEN_FILE_FAILED;
                break;
            }

            result = SPIFFS_fremove(&instance.fs, fd);
            if (result < SPIFFS_OK)
            {
                FSPIFFS_ERROR("failed to remove file %s errno %d", cur_entry->name, SPIFFS_errno(&instance.fs));
                ret = FSPIFFS_OPS_REMOVE_FILE_FAILED;
                break;
            }
        }
    }

    (void)SPIFFS_closedir(&dir);
    if (FSPIFFS_OPS_OK == ret)
    {
        printf("remove dir/file with prefix %s success !!!\r\n", file_prefix_name);
    }

    return ret;
}

int FSpiffsOpsStatus(void)
{
    int ret = FSPIFFS_OPS_OK;
    int result = SPIFFS_OK;

    if (FALSE == instance.fs_ready)
    {
        FSPIFFS_ERROR("please mount file system first !!!");
        return FSPIFFS_OPS_NOT_YET_MOUNT;
    }

    u32_t total, used;
    result = SPIFFS_info(&instance.fs, &total, &used);
    if (result < SPIFFS_OK)
    {
        FSPIFFS_ERROR("errno: %d",  SPIFFS_errno(&instance.fs));
        ret = FSPIFFS_OPS_READ_FILE_FAILED;
    }

    printf("space --> free: %d Bytes, used: %d Bytes, total: %d Bytes\r\n", (total - used), used, total);
    return ret;
}

int FSpiffsOpsAutoTest(void)
{
    int ret = FSPIFFS_OPS_OK;

    const char *file_name = "test.txt";
    const char write_buf[FSPIFFS_RW_BUF_SIZE] = "hello qspi nor flash spiffs";

    u32 phy_addr = 7 * SZ_1M;
    u32 phy_size = SZ_1M;
   
    ret = FSpiffsOpsInit(phy_addr, phy_size);
    if (FSPIFFS_PORT_OK != ret)
    {
        FSPIFFS_ERROR("initialize spiffs failed");
        return FSPIFFS_OPS_INIT_FAILED;
    }

    ret = FSpiffsOpsMount(TRUE);
    if (FSPIFFS_PORT_OK != ret)
    {
        FSPIFFS_ERROR("mount and format spiffs failed");
        return FSPIFFS_OPS_MOUNT_FAILED;
    }

    ret = FSpiffsOpsCreateFile(file_name);
    if (FSPIFFS_PORT_OK != ret)
    {
        FSPIFFS_ERROR("spiffs create file failed");
        return FSPIFFS_OPS_OPEN_FILE_FAILED;
    }

    ret = FSpiffsOpsWriteFile(file_name, write_buf);
    if (FSPIFFS_PORT_OK != ret)
    {
        FSPIFFS_ERROR("spiffs write file failed");
        return FSPIFFS_OPS_WRITE_FILE_FAILED;
    }

    ret = FSpiffsOpsReadFile(file_name);
    if (FSPIFFS_PORT_OK != ret)
    {
        FSPIFFS_ERROR("spiffs read file failed");
        return FSPIFFS_OPS_READ_FILE_FAILED;
    }

    ret = strcmp(write_buf, fspiffs_rw_buf);
    if(ret !=0)
    {
        FSPIFFS_ERROR("spiffs Write and Read buf compare failed, ret: 0x%x\r\n", ret);
        FSPIFFS_ERROR("write string =%s\n", write_buf);
        FSPIFFS_ERROR("read string =%s\n", fspiffs_rw_buf);
        return FSPIFFS_OPS_WRITE_FILE_FAILED|FSPIFFS_OPS_READ_FILE_FAILED;
    }
    else
    {
        printf("\n\nspiffs Write and Read data success!!!!\n\n");
    }

    ret = FSpiffsOpsRemoveFile(file_name);
    if (FSPIFFS_PORT_OK != ret)
    {
        FSPIFFS_ERROR("spiffs remove file failed");
        return FSPIFFS_OPS_REMOVE_FILE_FAILED;
    }

    FSpiffsDeInitialize(&instance);
    spiffs_inited = FALSE;

    return ret;
}
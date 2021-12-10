/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-11-12 15:18:20
 * @LastEditTime: 2021-11-12 17:02:29
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#include <string.h>

#include "ft_assert.h"

#include "fcunit_fatfs.h"


static FATFS fatfs;
static BYTE work[FF_MAX_SS];
static BYTE buff[FCUNIT_FATFS_FILE_SIZE];
static boolean fatfs_ok = FALSE;
int FCunitFatfsSetup(const char *mount_point)
{
    FT_ASSERTZERONUM(mount_point);
    FRESULT res;
    UINT fnum;
    FIL file_handler;

	res = f_mount(&fatfs, mount_point, 1);
    FCUNIT_INFO("mount fatfs at %s, ret = %d", mount_point, res);
    if (res == FR_NO_FILESYSTEM)
    {
        FCUNIT_WARN("no file system, formatting ...");

        res = f_mkfs(mount_point, FM_FAT, 0, work, sizeof(work));
		if (res == FR_OK)
		{
			FCUNIT_INFO("format ok");
			res = f_mount(NULL, mount_point, 1);
			res = f_mount(&fatfs, mount_point, 1);
			FCUNIT_INFO("mount again ret = %d", res);
		}
		else
		{
			FCUNIT_ERROR("format fail");
            return -1;
        }
    }
    else if (res != FR_OK)
    {
        FCUNIT_ERROR("file system mount fail");
        return -2;
    }
    else
	{
		FCUNIT_INFO("file system mount ok");
	}

    fatfs_ok = TRUE;
    return 0;
}

int FCunitFatfsCreateFile(const char *file_name)
{
    FT_ASSERTZERONUM(file_name);
	FRESULT res;
	UINT fnum;
    FIL file_handler;
    BYTE temp;
    int ret = 0;

    if (FALSE == fatfs_ok)
    {
        FCUNIT_ERROR("please setup fatfs first !!!");
        return -1;
    }

    res = f_open(&file_handler, file_name, FA_CREATE_ALWAYS | FA_WRITE | FA_READ);
    if (res == FR_OK)
    {
        FCUNIT_INFO("f_open ok, now truncate");
        f_lseek(&file_handler, 0);
        memset(buff, 0x0, sizeof(buff));
        res = f_write(&file_handler, buff, sizeof(buff), &fnum); 
        if (res == FR_OK)
        {
            FCUNIT_INFO("write ok, real write len=%d, read...", fnum);

            temp = f_eof(&file_handler);
            FCUNIT_INFO("reach file end = %d", temp);

            FCUNIT_INFO("file pointer back to 0");
            f_lseek(&file_handler, 0);

            memset(buff, 0, sizeof(buff));
            res = f_read(&file_handler, buff, sizeof(buff), &fnum);
            if (res == FR_OK)
            {
                FCUNIT_INFO("read ok, real read len=%d", fnum);
            }
            else
            {
                FCUNIT_ERROR("read fail, res=%d", res);
                ret = -2;
                goto err_handle;
            }            
        }
        else
        {
            FCUNIT_ERROR("write %s fail", file_name);
            ret = -3;
            goto err_handle;            
        }             
    }
    else
    {
        FCUNIT_ERROR("f_open %s fail %d", file_name, res);
        return -4; /* no file handler, directly return */
    }

err_handle:
    getchar();
    FCUNIT_INFO("close file");
    res = f_close(&file_handler);
    if (FR_OK != res)
    {
        FCUNIT_ERROR("close file %s failed !!!", file_name);
        ret = -6;
    }

    return ret;
}

int FCunitFatfsReadFile(const char *file_name, size_t len, u8 *data_buf)
{
    FT_ASSERTZERONUM(file_name);
    FRESULT res = 0;
    UINT fnum;
    FIL file_handler;

    if (FALSE == fatfs_ok)
    {
        FCUNIT_ERROR("please setup fatfs first !!!");
        return -1;
    }

    if (len > sizeof(buff))
    {
        FCUNIT_ERROR("length %d is not support\r\n", len);
        return -3;
    }

    res = f_open(&file_handler, file_name, FA_READ);
    if (res != FR_OK)
    {
        FCUNIT_ERROR("open file %s failed !!!", file_name);
        return -1;
    }

    res = f_lseek(&file_handler, 0);
    if (res != FR_OK)
    {
        FCUNIT_ERROR("seek to file begin failed !!!");
        return -2;
    }    

    memset(buff, 0, sizeof(buff));
    res = f_read(&file_handler, data_buf, len, &fnum);
    if (res != FR_OK)
    {
        FCUNIT_ERROR("read file %s failed !!!", file_name);
        return -3;
    }
    else
    {
        /* others */
    }

    return 0;    
}


int FCunitFatfsReadFileSize(const char *file_name)
{
    FT_ASSERTZERONUM(file_name);
    FRESULT res;
    UINT fnum;
    FIL file_handler;
     
    if (FALSE == fatfs_ok)
    {
        FCUNIT_ERROR("please setup fatfs first !!!");
        return -1;
    }

    res = f_open(&file_handler, file_name, FA_OPEN_ALWAYS | FA_WRITE | FA_READ);
    if (res != FR_OK)
    {
        FCUNIT_ERROR("open file %s failed !!!", file_name);
        return -1;
    }

    int file_byte = f_size(&file_handler);
    
    FCUNIT_INFO("%s file_byte=%d !!!", file_name, file_byte);

    f_close(&file_handler);

    return file_byte;
}

 /* Start node to be scanned (***also used as work area***) */
FRESULT FCunitFatfsScanFile(char* path)
{
    FRESULT res = FR_OK;
    DIR dir;
    UINT i;
    static FILINFO fno;

    res = f_opendir(&dir, path);   /* Open the directory */
    if (res == FR_OK) 
    {
        for (;;) 
        {
            res = f_readdir(&dir, &fno);  /* Read a directory item */
            if (res != FR_OK || fno.fname[0] == 0) 
                break;  /* Break on error or end of dir */
            if (fno.fattrib & AM_DIR) 
            {                    /* It is a directory */
                i = strlen(path);
                sprintf(&path[i], "/%s", fno.fname);
                res = FCunitFatfsScanFile(path);  /* Enter the directory */
                if (res != FR_OK)
                    break;
                path[i] = 0;
            } 
            else 
            {         
                /* It is a file. */                              
                printf("%s/%s\r\n", path, fno.fname);
            }
        }
        f_closedir(&dir);
    }

    return res;
}
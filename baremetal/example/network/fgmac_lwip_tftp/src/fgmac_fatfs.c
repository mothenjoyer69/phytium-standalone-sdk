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
 * FilePath: fgmac_fatfs.c
 * Date: 2022-02-10 14:53:41
 * LastEditTime: 2022-02-17 17:38:53
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include <string.h>

#include "ft_assert.h"
#include "ft_debug.h"

/* file system */
#include "ff.h"

#include "fgmac_fatfs.h"

#define FGMAC_DEBUG_TAG "FGMAC-FATFS"
#define FGMAC_ERROR(format, ...)   FT_DEBUG_PRINT_E(FGMAC_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGMAC_INFO(format, ...)    FT_DEBUG_PRINT_I(FGMAC_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGMAC_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FGMAC_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGMAC_WARN(format, ...)    FT_DEBUG_PRINT_W(FGMAC_DEBUG_TAG, format, ##__VA_ARGS__)

static FATFS fatfs;
static BYTE work[FF_MAX_SS];
static BYTE buff[FGMAC_FATFS_FILE_SIZE];
static boolean fatfs_ok = FALSE;
int FGmacFatfsSetup(const char *mount_point)
{
    FASSERT(mount_point);
    FRESULT res;
    UINT fnum;
    FIL file_handler;

	res = f_mount(&fatfs, mount_point, 1);
    FGMAC_INFO("mount fatfs at %s, ret = %d", mount_point, res);
    if (res == FR_NO_FILESYSTEM)
    {
        FGMAC_WARN("no file system, formatting ...");

        res = f_mkfs(mount_point, FM_FAT, 0, work, sizeof(work));
		if (res == FR_OK)
		{
			FGMAC_INFO("format ok");
			res = f_mount(NULL, mount_point, 1);
			res = f_mount(&fatfs, mount_point, 1);
			FGMAC_INFO("mount again ret = %d", res);
		}
		else
		{
			FGMAC_ERROR("format fail");
            return -1;
        }
    }
    else if (res != FR_OK)
    {
        FGMAC_ERROR("file system mount fail");
        return -2;
    }
    else
	{
		FGMAC_INFO("file system mount ok");
	}

    fatfs_ok = TRUE;
    return 0;
}

int FGmacFatfsCreateFile(const char *file_name)
{
    FASSERT(file_name);
	FRESULT res;
	UINT fnum;
    FIL file_handler;
    BYTE temp;
    int ret = 0;

    if (FALSE == fatfs_ok)
    {
        FGMAC_ERROR("please setup fatfs first !!!");
        return -1;
    }

    res = f_open(&file_handler, file_name, FA_CREATE_ALWAYS | FA_WRITE | FA_READ);
    if (res == FR_OK)
    {
        FGMAC_INFO("f_open ok, now truncate");
        f_lseek(&file_handler, 0);
        memset(buff, 0x0, sizeof(buff));
        res = f_write(&file_handler, buff, sizeof(buff), &fnum); 
        if (res == FR_OK)
        {
            FGMAC_INFO("write ok, real write len=%d, read...", fnum);

            temp = f_eof(&file_handler);
            FGMAC_INFO("reach file end = %d", temp);

            FGMAC_INFO("file pointer back to 0");
            f_lseek(&file_handler, 0);

            memset(buff, 0, sizeof(buff));
            res = f_read(&file_handler, buff, sizeof(buff), &fnum);
            if (res == FR_OK)
            {
                FGMAC_INFO("read ok, real read len=%d", fnum);
            }
            else
            {
                FGMAC_ERROR("read fail, res=%d", res);
                ret = -2;
                goto err_handle;
            }            
        }
        else
        {
            FGMAC_ERROR("write %s fail", file_name);
            ret = -3;
            goto err_handle;            
        }             
    }
    else
    {
        FGMAC_ERROR("f_open %s fail %d", file_name, res);
        return -4; /* no file handler, directly return */
    }

err_handle:
    getchar();
    FGMAC_INFO("close file");
    res = f_close(&file_handler);
    if (FR_OK != res)
    {
        FGMAC_ERROR("close file %s failed !!!", file_name);
        ret = -6;
    }

    return ret;
}

int FGmacFatfsReadFile(const char *file_name, size_t len)
{
    FASSERT(file_name);
    FRESULT res;
    UINT fnum;
    FIL file_handler;

    if (FALSE == fatfs_ok)
    {
        FGMAC_ERROR("please setup fatfs first !!!");
        return -1;
    }

    if (len > sizeof(buff))
    {
        FGMAC_ERROR("length %d is not support\r\n", len);
        return -3;
    }

    res = f_open(&file_handler, file_name, FA_READ);
    if (res != FR_OK)
    {
        FGMAC_ERROR("open file %s failed !!!", file_name);
        return -1;
    }

    res = f_lseek(&file_handler, 0);
    if (res != FR_OK)
    {
        FGMAC_ERROR("seek to file begin failed !!!");
        return -2;
    }    

    memset(buff, 0, sizeof(buff));
    res = f_read(&file_handler, buff, len, &fnum);
    if (res != FR_OK)
    {
        FGMAC_ERROR("read file %s failed !!!", file_name);
        return -3;
    }
    else
    {
        FGMAC_INFO("read file %p success", &file_handler);
        FtDumpHexByte(buff, fnum);
    }

    return 0;    
}
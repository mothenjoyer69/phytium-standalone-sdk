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
 * FilePath: cmd_fatfs_sata.c
 * Date: 2022-02-10 14:55:11
 * LastEditTime: 2022-02-17 17:54:30
 * Description:  This files is for implmentation of PCIE-SATA-FATFS shell commands
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   Wangxiaodong  2022/2/7	init commit
 */

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "strto.h"
#include "ft_assert.h"
#include "ft_debug.h"
#include "parameters.h"
#include "../src/shell.h"

/* file system */
#include "ff.h"

#define FSATA_FATFS_FILE_SIZE       128

static FATFS fatfs;
static boolean fatfs_ok = FALSE;
static BYTE work[FF_MAX_SS] __attribute__((aligned(32))) = {0};
static BYTE buff[FSATA_FATFS_FILE_SIZE] __attribute__((aligned(32))) = {0};
static char mount_path[256] = "";

#define FSATA_DEBUG_TAG "FATFS-SATA"
#define FSATA_ERROR(format, ...)   FT_DEBUG_PRINT_E(FSATA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSATA_WARN(format, ...)    FT_DEBUG_PRINT_W(FSATA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSATA_INFO(format, ...)    FT_DEBUG_PRINT_I(FSATA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSATA_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FSATA_DEBUG_TAG, format, ##__VA_ARGS__)

int FatfsSataFormat(const char *mount_point)
{
    FRESULT res;

    printf("no file system, formatting ...\r\n");

    res = f_mkfs(mount_point, FM_EXFAT, 0, work, sizeof(work));
    if (res == FR_OK)
    {
        printf("format ok\r\n");
        res = f_mount(NULL, mount_point, 1);
        res = f_mount(&fatfs, mount_point, 1);
        if (FR_OK != res)
        {
            FSATA_ERROR("mount failed %d", res);
        }
    }
    else
    {
        FSATA_ERROR("format fail %d", res);
        return -1;
    }

    return 0;
}

FRESULT FatfsSataListFile(char *path)
{
	FRESULT res; 
	DIR dir;
	UINT i;
	static FILINFO fno;
	res = f_opendir(&dir,path); /* open dir */

	if(res == FR_OK) 
	{
		for(;;) /* traversal dir */
		{
			res = f_readdir(&dir, &fno); /* read dir */
			if(res != FR_OK || fno.fname[0] == 0) 
                break;
			if(fno.fattrib & AM_DIR) /* if it is dir */
			{
				i = strlen(path); /* get length of dir */
				sprintf(&path[i],"/%s",fno.fname); /* append dir */
				printf("is dir::%s\r\n",path);
				res = FatfsSataListFile(path);
				if(res != FR_OK) break;
				path[i] = 0; 
			}
            else
			{
				printf("is file:%s/%s\r\n",path,fno.fname); /* if it is file */
			}
		}
	}
	else
	{
		printf("failed - %s\r\n",&res);
	}

	f_closedir(&dir);
	return res;    
}

int FatfsSataSetup(const char *mount_point)
{
    FASSERT(mount_point);
    FRESULT res;
    UINT fnum;
    FIL file_handler;

    if (TRUE == fatfs_ok)
    {
        FSATA_WARN("fatfs initialization already done !!!");
        return 0;
    }

    fatfs.pdrv = DEV_MMC;

    res = f_mount(&fatfs, mount_point, 1);
    printf("mount fatfs at %s, ret = %d\r\n", mount_point, res);
    if (res == FR_NO_FILESYSTEM)
    {
        if (0 != FatfsSataFormat(mount_point))
        {
            return -1;
        }
    }
    else if (res != FR_OK)
    {
        FSATA_ERROR("file system mount fail %d", res);
        return -2;
    }
    else
	{
		printf("file system mount ok\r\n");
	}

    if (FR_OK == res)
    {
        fatfs_ok = TRUE;
        (void)FatfsSataListFile(mount_path);
    }
    
    return 0;
}

int FatfsSataWriteFile(const char *file_name, const char *input_str, boolean create, size_t off)
{
    FASSERT(file_name);
	FRESULT res;
	UINT fnum;
    FIL file_handler;
    BYTE temp;
    int ret = 0;

    if (FALSE == fatfs_ok)
    {
        FSATA_ERROR("please setup fatfs first !!!");
        return -1;
    }

    if (create)
        res = f_open(&file_handler, file_name, FA_CREATE_ALWAYS | FA_WRITE | FA_READ);
    else
        res = f_open(&file_handler, file_name, FA_WRITE | FA_READ);

    if (res == FR_OK)
    {
        FSATA_INFO("f_open ok, now truncate");
        
        f_lseek(&file_handler, off);

        if (NULL == input_str)
        {
            memset(buff, 0x0, sizeof(buff));
            res = f_write(&file_handler, buff, sizeof(buff), &fnum); 
        }
        else
        {
            res = f_write(&file_handler, input_str, strlen(input_str) + 1, &fnum);
        }

        if (res == FR_OK)
        {
            FSATA_INFO("write ok, real write len=%d, read...", fnum);           
        }
        else
        {
            FSATA_ERROR("write %s fail", file_name);
            ret = -3;
            goto err_handle;            
        }             
    }
    else
    {
        FSATA_ERROR("f_open %s fail %d", file_name, res);
        return -4; /* no file handler, directly return */
    }

err_handle:
    getchar();
    FSATA_INFO("close file");
    res = f_close(&file_handler);
    if (FR_OK != res)
    {
        FSATA_ERROR("close file %s failed !!!", file_name);
        ret = -6;
    }

    return ret;
}

int FatfsSataReadFile(const char *file_name, size_t len, char *read_str)
{
    FASSERT(file_name);
    FRESULT res;
    UINT fnum;
    FIL file_handler;

    if (FALSE == fatfs_ok)
    {
        FSATA_ERROR("please setup fatfs first !!!");
        return -1;
    }

    if (len > sizeof(buff))
    {
        FSATA_ERROR("length %d is not support", len);
        return -2;
    }

    res = f_open(&file_handler, file_name, FA_READ);
    if (res != FR_OK)
    {
        FSATA_ERROR("open file %s failed !!!", file_name);
        return -3;
    }

    res = f_lseek(&file_handler, 0);
    if (res != FR_OK)
    {
        FSATA_ERROR("seek to file begin failed !!!");
        return -4;
    }    

    memset(read_str, 0, sizeof(read_str));
    res = f_read(&file_handler, read_str, len, &fnum);
    if (res != FR_OK)
    {
        FSATA_ERROR("read file %s failed !!!", file_name);
        return -5;
    }
    else
    {
        FSATA_INFO("read file %p success", &file_handler);
        FtDumpHexByte(read_str, fnum);
    }

    return 0;    
}

static int FatfsSataAutoTest(void)
{
#define WRITE_READ_LEN 32
    int ret = 0;
    const char file_name[32] = "hello.txt";
    const char write_buf[WRITE_READ_LEN] = "write string to hello.txt.";
    char read_buf[WRITE_READ_LEN] = {0};
    const char *mount_point = "0:/";
    u32 offset = 0;

    /* fatfs mount and format */
    printf("fatfs mount and format.\n");
    ret = FatfsSataSetup(mount_point);
    if (ret != 0)
    {
        FSATA_ERROR("FatfsSataSetup fail %d", ret);
        return -1;
    }

    /* fatfs create and write file */
    printf("create file %s \r\n", file_name);
    ret = FatfsSataWriteFile(file_name, write_buf, TRUE, offset);
    if (ret != 0)
    {
        FSATA_ERROR("Fatfs create and write fail %d", ret);
        return -2;
    }
    printf("write %s at 0x%x with '%s'\r\n", file_name, offset, write_buf);

    /* fatfs read file */
    printf("read %s by %d bytes\r\n", file_name, WRITE_READ_LEN);
    ret = FatfsSataReadFile(file_name, WRITE_READ_LEN, read_buf);
    if (ret != 0)
    {
        FSATA_ERROR("Fatfs read fail %d", ret);
        return -3;
    }

    ret = strcmp(write_buf, read_buf);
    if(ret !=0)
    {
        FSATA_ERROR("Fatfs Write and Read failed, ret: 0x%x\r\n", ret);
        FSATA_ERROR("write string =%s\n", write_buf);
        FSATA_ERROR("read string =%s\n", read_buf);
        return -4;
    }
    else
    {
        printf("FSata Write and Read file %s success!!!!\n", file_name);
    }

    return ret;
}

static void FatfsSataUsage()
{
	printf("usage:\r\n");
    printf("    fatfs_sata format\r\n");
    printf("        -- force to format fatfs in sata\r\n"); 
	printf("    fatfs_sata mount\r\n");
    printf("        -- print mount fatfs in sata\r\n"); 
    printf("    fatfs_sata create <file_name>\r\n"); 
    printf("        -- create 'file_name' under mount point of fatfs\r\n"); 
    printf("    fatfs_sata read <file_name> <read_len>\r\n"); 
    printf("        -- read 'file_name' by 'read_len' bytes\r\n"); 
    printf("    fatfs_sata write <file_name> <string> <offset>\r\n"); 
    printf("        -- write 'file_name' with 'string' begin at 'offset'\r\n"); 
    printf("    fatfs_sata list\r\n");
    printf("        -- list all files of fatfs in sata\r\n"); 
    printf("    fatfs_sata auto\r\n");
    printf("        -- auto test read and write of fatfs in sata\r\n"); 
}

static int FatfsSataCmdEntry(int argc, char *argv[])
{
    int ret = 0;
    const char *file_name = NULL;
    const char *string = NULL;
    const char *mount_point = "0:/";
    u32 read_len;
    u32 offset;

    if (argc < 2)
	{
		FatfsSataUsage();
        return -1;
	}

    if (!strcmp(argv[1], "mount"))
    {
        ret = FatfsSataSetup(mount_point);
    }
    else if (!strcmp(argv[1], "format"))
    {
        ret = FatfsSataFormat(mount_point);
    }
    else if (!strcmp(argv[1], "list"))
    {
        memset(mount_path, 0, sizeof(mount_path));
        mount_path[0] = '\0';
        ret = FatfsSataListFile(mount_path);
    }
    else if (!strcmp(argv[1], "create")) 
    {
        if (argc >= 3)
        {
            file_name = argv[2];
        }
        else
        {
            file_name = "test.txt";
        }

        printf("create file %s \r\n", file_name);
        ret = FatfsSataWriteFile(file_name, NULL, TRUE, 0);
    }
    else if (!strcmp(argv[1], "read")) 
    {
        if (argc >= 4)
        {
            file_name = argv[2];
            read_len = (u32)simple_strtoul(argv[3], NULL, 10);
        }
        else
        {
            file_name = "test.txt";
            read_len = 32;
        }
        printf("read %s by %d bytes\r\n", file_name, read_len);
        ret = FatfsSataReadFile(file_name, read_len, buff);
    }
    else if (!strcmp(argv[1], "write")) 
    {
        if (argc >= 5)
        {
            file_name = argv[2];
            string = argv[3];
            offset = (u32)simple_strtoul(argv[4], NULL, 10);       
        }
        else
        {
            file_name = "test.txt";
            string = "'test.txt' @ 2021-12-06 09:02";
            offset = 0;
        }

        printf("write %s at 0x%x with '%s'\r\n", file_name, offset, string);
        ret = FatfsSataWriteFile(file_name, string, FALSE, offset);
    }
    else if (!strcmp(argv[1], "auto"))
    {
        ret = FatfsSataAutoTest();
    }

    return ret;
}
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), fatfs_sata, FatfsSataCmdEntry, test sata fatfs);
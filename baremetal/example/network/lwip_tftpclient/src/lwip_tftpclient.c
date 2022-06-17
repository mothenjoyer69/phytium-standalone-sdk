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
 * FilePath: lwip_tftpclient.c
 * Date: 2022-02-10 14:53:41
 * LastEditTime: 2022-02-17 17:38:58
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include <stdio.h>
#include <string.h>

#include "ft_assert.h"
#include "ft_debug.h"

/* file system */
#include "ff.h"

/* lwip tftp client app */
#include "tftp_client.h"

#include "fgmac_lwip.h"
#include "fgmac_fatfs.h"
#include "fgmac_lwip_tftp_client.h"

#define FGMAC_DEBUG_TAG "TFTP"
#define FGMAC_ERROR(format, ...)   FT_DEBUG_PRINT_E(FGMAC_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGMAC_INFO(format, ...)    FT_DEBUG_PRINT_I(FGMAC_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGMAC_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FGMAC_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGMAC_WARN(format, ...)    FT_DEBUG_PRINT_W(FGMAC_DEBUG_TAG, format, ##__VA_ARGS__)

static boolean tftp_ok = FALSE;
static ip_addr_t srv;

static void *FGmacTftpOpenFile(const char *fname, u8_t is_write)
{
	FRESULT res = FR_NOT_READY;
	static FIL tftp_file_handler;

	FGMAC_INFO("try to fetch file %s", fname);

	memset(&tftp_file_handler, 0, sizeof(tftp_file_handler));

	if (is_write)
	{
		res = f_open(&tftp_file_handler, fname, FA_CREATE_NEW | FA_WRITE | FA_READ);
	}
	else
	{
		res = f_open(&tftp_file_handler, fname, FA_WRITE | FA_READ);
	}

	FGMAC_INFO("open result: %d", res);

	if ((res == FR_EXIST) || (res == FR_OK))
	{
		return (void *)&tftp_file_handler;
	}

	FGMAC_ERROR("open failed");

	return NULL;	
}

static void *FGmacTftpOpen(const char *fname, const char *mode, u8_t is_write)
{
	LWIP_UNUSED_ARG(mode);
	return FGmacTftpOpenFile(fname, is_write);
}

static void FGmacTftpClose(void *handle)
{
	FRESULT res = FR_NOT_READY;

	res = f_close((FIL *)handle);
	if (FR_OK != res)
	{
		FGMAC_ERROR("close file %p failed %d", handle, res);
	}
	else
	{
		FGMAC_INFO("close file %p success ", handle);
	}
}

static int FGmacTftpRead(void *handle, void *buf, int bytes)
{
	FRESULT res = FR_NOT_READY;
	UINT read_bytes = 0;

	res = f_read((FIL *)handle, buf, (UINT)bytes, &read_bytes);
	if ((res != FR_OK) || (read_bytes == 0))
	{
		FGMAC_ERROR("read file %p failed !!!", handle);
		return -1;
	}

	FGMAC_INFO("read %d bytes success !!!", read_bytes);
	return (int)read_bytes;
}

static int FGmacTftpWrite(void *handle, struct pbuf *p)
{
	FRESULT res = FR_NOT_READY;
	UINT write_bytes;
	UINT read_bytes;

	/* always write to the begin of the file */
	f_lseek((FIL *)handle, 0);

	while (p != NULL)
	{
		write_bytes = 0;
		FGMAC_INFO("write to %p len %d", handle,  p->len);
		res = f_write((FIL *)handle, p->payload, p->len, &write_bytes);

		if ((res != FR_OK) || (write_bytes == 0))
		{
			FGMAC_ERROR("write failed %d", res);
			return -1;
		}
		else
		{
			FGMAC_INFO("write ok, real write len = %d, reading...", write_bytes);
		}

		p = p->next;
	}

	return 0;
}

/* For TFTP client only */
static void FGmacTftpError(void *handle, int err, const char *msg, int size)
{
	char message[100];

	LWIP_UNUSED_ARG(handle);

	memset(message, 0, sizeof(message));
	MEMCPY(message, msg, LWIP_MIN(sizeof(message) - 1, (size_t)size));

	FGMAC_ERROR("TFTP error: %d (%s)", err, message);
}

static const struct tftp_context tftp = 
{
	FGmacTftpOpen,
	FGmacTftpClose,
	FGmacTftpRead,
	FGmacTftpWrite,
	FGmacTftpError
};

static int FGmacTftpClientInit(const char *srv_ip)
{
    err_t err;

    if (1 != ipaddr_aton(srv_ip, &srv))
    {
		FGMAC_ERROR("ipaddr_aton failed");
		return ERR_ARG;
    }

    err = tftp_init_client(&tftp);
    if (ERR_OK != err)
    {
		FGMAC_ERROR("tftp_init_client failed %d", err);
		return ERR_CONN;
    }

    return ERR_OK;
}

int FGmacTftpClientSetup(const char *ip, const char *srv_ip, const char *netmask, const char *gateway, 
                         const char* mount_point,
                         int exit_time)
{
    int ret = 0;

	TimerInit();
	
	if (TRUE == tftp_ok)
	{
		FGMAC_ERROR("already setup");
		return -1;
	}

	ret = FGmacFatfsSetup(mount_point);
    if (0 != ret)
        return ret;

    ret = FGmacLwipSetup(ip, netmask, gateway, exit_time);
    if (0 != ret)
        return ret;

    ret = FGmacTftpClientInit(srv_ip);

    if (0 == ret)
	{
		tftp_ok = TRUE;
		printf("setup tftp success, local ip: [%s], remote ip: [%s]\r\n", ip, srv_ip);
	}

	/* now enable interrupts */
	TimerEnable();

	return ret;
}

int FGmacTftpClientGet(const char *file_name)
{
    FASSERT(file_name);
    void *f;
    err_t err;

    if (FALSE == tftp_ok)
    {
        FGMAC_ERROR("please setup tftp first");
        return -1;
    }

    if (0 != FGmacFatfsCreateFile(file_name))
    {
        FGMAC_ERROR("create file failed");
        return -4;
    }

	FGmacLwipNetifEnable();

	f = FGmacTftpOpenFile(file_name, 0);
	if (f == NULL)
	{
		FGMAC_ERROR("failed to create file %s", file_name);
		return -2;
	}

    FGMAC_INFO("file pointer: %p", f);

	err = tftp_get(f, &srv, TFTP_PORT, file_name, TFTP_MODE_OCTET);
	if (err != ERR_OK)
	{
		FGMAC_ERROR("tftp_get failed %d", err);
		return -3;
	}

    FGmacLwipWaitPoll(10000);
    FGmacFatfsReadFile(file_name, FGMAC_FATFS_FILE_SIZE);

	FGmacLwipNetifDisable();

	return 0;
}
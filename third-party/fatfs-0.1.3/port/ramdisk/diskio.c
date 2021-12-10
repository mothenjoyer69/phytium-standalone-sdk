/*-----------------------------------------------------------------------*/
/* Low level disk I/O module skeleton for FatFs     (C)ChaN, 2016        */
/*-----------------------------------------------------------------------*/
/* If a working storage control module is available, it should be        */
/* attached to the FatFs via a glue function rather than modifying it.   */
/* This is an example of glue functions to attach various exsisting      */
/* storage control modules to the FatFs module with a defined API.       */
/*-----------------------------------------------------------------------*/

#include <string.h>
#include "ft_debug.h"
#include "diskio.h"		/* FatFs lower layer API */

/* Definitions of physical drive number for each drive */
#define DEV_RAM		0	/* Example: Map Ramdisk to physical drive 0 */
#define DEV_MMC		1	/* Example: Map MMC/SD card to physical drive 1 */
#define DEV_USB		2	/* Example: Map USB MSD to physical drive 2 */


/*-----------------------------------------------------------------------*/
/* Get Drive Status                                                      */
/*-----------------------------------------------------------------------*/

DSTATUS disk_status (
	BYTE pdrv		/* Physical drive nmuber to identify the drive */
)
{
	if (pdrv == DEV_RAM)
	{
		return RES_OK;
	}

	return STA_NOINIT;
}



/*-----------------------------------------------------------------------*/
/* Inidialize a Drive                                                    */
/*-----------------------------------------------------------------------*/

DSTATUS disk_initialize (
	BYTE pdrv				/* Physical drive nmuber to identify the drive */
)
{
	if (pdrv == DEV_RAM)
	{
		return RES_OK;
	}

	return STA_NOINIT;
}



/*-----------------------------------------------------------------------*/
/* Read Sector(s)                                                        */
/*-----------------------------------------------------------------------*/

#define SECTOR_SIZE 512
#define SECTOR_CNT  1000

static unsigned char ramdisk_memory[SECTOR_SIZE * SECTOR_CNT];

DRESULT disk_read (
	BYTE pdrv,		/* Physical drive nmuber to identify the drive */
	BYTE *buff,		/* Data buffer to store read data */
	DWORD sector,	/* Start sector in LBA */
	UINT count		/* Number of sectors to read */
)
{
	if (pdrv == DEV_RAM)
	{
		if (sector <= SECTOR_CNT)
		{
			memcpy(buff, ramdisk_memory + sector*SECTOR_SIZE, count*SECTOR_SIZE);
			return RES_OK;
		}
		else
		{
			return RES_ERROR;
		}
	}

	return RES_PARERR;
}



/*-----------------------------------------------------------------------*/
/* Write Sector(s)                                                       */
/*-----------------------------------------------------------------------*/

DRESULT disk_write (
	BYTE pdrv,			/* Physical drive nmuber to identify the drive */
	const BYTE *buff,	/* Data to be written */
	DWORD sector,		/* Start sector in LBA */
	UINT count			/* Number of sectors to write */
)
{
	if (pdrv == DEV_RAM)
	{
		if (sector <= SECTOR_CNT)
		{
			//printf("disk write\r\n");
			//FtDumpHexByte(buff, 32);
			memcpy(ramdisk_memory + sector*SECTOR_SIZE, buff, count*SECTOR_SIZE);
			return RES_OK;
		}
		else
		{
			return RES_ERROR;
		}
	}

	return RES_PARERR;
}



/*-----------------------------------------------------------------------*/
/* Miscellaneous Functions                                               */
/*-----------------------------------------------------------------------*/

DRESULT disk_ioctl (
	BYTE pdrv,		/* Physical drive nmuber (0..) */
	BYTE cmd,		/* Control code */
	void *buff		/* Buffer to send/receive control data */
)
{
	DRESULT res;

	res = RES_ERROR;

	if (pdrv == DEV_RAM)
	{
		switch (cmd)
		{
			case CTRL_SYNC:			/* Nothing to do */
				res = RES_OK;
			break;

			case GET_SECTOR_COUNT:	/* Get number of sectors on the drive */
				*(DWORD*)buff = SECTOR_CNT;
				res = RES_OK;
			break;

			case GET_SECTOR_SIZE:	/* Get size of sector for generic read/write */
				*(WORD*)buff = SECTOR_SIZE;
				res = RES_OK;
			break;

			case GET_BLOCK_SIZE:	/* Get internal block size in unit of sector */
				*(DWORD*)buff = SECTOR_CNT;
				res = RES_OK;
			break;
		}

		return res;
	}

	return RES_PARERR;
}












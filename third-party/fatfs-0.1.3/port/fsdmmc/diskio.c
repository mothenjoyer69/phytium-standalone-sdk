/*-----------------------------------------------------------------------*/
/* Low level disk I/O module skeleton for FatFs     (C)ChaN, 2016        */
/*-----------------------------------------------------------------------*/
/* If a working storage control module is available, it should be        */
/* attached to the FatFs via a glue function rather than modifying it.   */
/* This is an example of glue functions to attach various exsisting      */
/* storage control modules to the FatFs module with a defined API.       */
/*-----------------------------------------------------------------------*/

#include <string.h>

#include "parameters.h"

#include "ft_debug.h"
#include "fsdmmc_app.h"
#include "port_sdmmc.h"

#include "ff.h"
#include "diskio.h"		/* FatFs lower layer API */

static sdmmc_instance_t sd_instance;

#define FSDMMC_DEBUG_TAG "FSDMMC-DISKIO"
#define FSDMMC_ERROR(format, ...)   FT_DEBUG_PRINT_E(FSDMMC_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSDMMC_WARN(format, ...)    FT_DEBUG_PRINT_W(FSDMMC_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSDMMC_INFO(format, ...)    FT_DEBUG_PRINT_I(FSDMMC_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSDMMC_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FSDMMC_DEBUG_TAG, format, ##__VA_ARGS__)


/*-----------------------------------------------------------------------*/
/* Get Drive Status                                                      */
/*-----------------------------------------------------------------------*/

DSTATUS disk_status (
	BYTE pdrv		/* Physical drive nmuber to identify the drive */
)
{
	DSTATUS status = STA_NOINIT;

	if (FT_COMPONENT_IS_READY == sd_instance.is_ready)
		status &= ~STA_NOINIT; /* 假设SD卡处于插入状态 */

	return status;
}

static sdmmc_err_t FSdmmcInit()
{
	sdmmc_err_t err = SDMMC_OK;

    if (FT_COMPONENT_IS_READY == sd_instance.is_ready)
    {
        FSDMMC_WARN("sdmmc host already init");
        return err;
    }

    memset(&sd_instance, 0, sizeof(sd_instance));

    err = sdmmc_host_config(&sd_instance, FSDMMC_HOST_INSTANCE_0);
	if (SDMMC_OK != err)
	{
		FSDMMC_ERROR("sdmmc host config failed");
		return err;
	}

	err = sdmmc_host_init();
	if (SDMMC_OK != err)
	{
        FSDMMC_ERROR("sdmmc host init failed");
        return err;
    }

	printf("init ok capacity %d, sector size %d\r\n", 
			sd_instance.card.csd.capacity, 
			sd_instance.card.csd.sector_size);
	return err;
}

/*-----------------------------------------------------------------------*/
/* Inidialize a Drive                                                    */
/*-----------------------------------------------------------------------*/

DSTATUS disk_initialize (
	BYTE pdrv				/* Physical drive nmuber to identify the drive */
)
{
	DSTATUS status = STA_NOINIT;

	if (SDMMC_OK == FSdmmcInit())
	{
		status &= ~STA_NOINIT;
		FSDMMC_INFO("init sdmmc driver ok");
	}
	else
	{
		FSDMMC_ERROR("init sdmmc driver failed");
	}

	return status;
}



/*-----------------------------------------------------------------------*/
/* Read Sector(s)                                                        */
/*-----------------------------------------------------------------------*/

DRESULT disk_read (
	BYTE pdrv,		/* Physical drive nmuber to identify the drive */
	BYTE *buff,		/* Data buffer to store read data */
	DWORD sector,	/* Start sector in LBA */
	UINT count		/* Number of sectors to read */
)
{
	DRESULT status = RES_OK;
	BYTE *io_buf = buff;
	sdmmc_err_t err = SDMMC_OK;

	err = sdmmc_host_read_sectors(&sd_instance, 
									sector, 
									count,
									io_buf);
	if (SDMMC_OK != err)
	{
		FSDMMC_ERROR("read sdmmc sector [%d-%d] failed: 0x%x", sector, sector + count, err);
		status = RES_ERROR;
	}

	return status;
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
	DRESULT status = RES_OK;
	const BYTE *io_buf = buff;
	sdmmc_err_t err = SDMMC_OK;

	err = sdmmc_host_write_sectors(&sd_instance, 
									sector, 
									count,
									io_buf);
	if (SDMMC_OK != err)
	{
		FSDMMC_ERROR("write sdmmc sector [%d-%d] failed: 0x%x", sector, sector + count, err);
		status = RES_ERROR;
	}
	
	return status;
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
	DRESULT res = RES_ERROR;

	switch (cmd)
	{
		/* 确保磁盘驱动器已经完成了写处理，当磁盘I/O有一个写回缓存，
		   立即刷新原扇区，只读配置下不适用此命令 */
		case CTRL_SYNC:
			res = RES_OK;
			break;
		/* 所有可用的扇区数目（逻辑寻址即LBA寻址方式） */			
		case GET_SECTOR_COUNT:
			*((DWORD *)buff) = (sd_instance.card.csd.capacity > 1000 ) ? 1000 : sd_instance.card.csd.capacity;
			res = RES_OK; /* 最多使用1000个sector */
			break;
		/* 返回磁盘扇区大小, 只用于f_mkfs() */
		case GET_SECTOR_SIZE:
			res = RES_PARERR;
			break;
		/* 每个扇区有多少个字节 */			
		case GET_BLOCK_SIZE:
			*((DWORD *)buff) = sd_instance.card.csd.sector_size;
			res = RES_OK;
			break;
		case CTRL_TRIM:
			res = RES_PARERR;
			break;
		}

	FSDMMC_INFO("cmd %d, buff: %d", cmd, *((DWORD*) buff));
	return res;
}












/*-----------------------------------------------------------------------*/
/* Low level disk I/O module skeleton for FatFs     (C)ChaN, 2016        */
/*-----------------------------------------------------------------------*/
/* If a working storage control module is available, it should be        */
/* attached to the FatFs via a glue function rather than modifying it.   */
/* This is an example of glue functions to attach various exsisting      */
/* storage control modules to the FatFs module with a defined API.       */
/*-----------------------------------------------------------------------*/

#include <string.h>

#include "fparameters.h"

#include "fdebug.h"
#include "fsleep.h"

#include "ff.h"
#include "diskio.h"		/* FatFs lower layer API */

#include "fmemory_pool.h"

#include "fusb.h"
#include "fusb_hub.h"
#include "fusb_msc.h"

#define FUSB_MEMP_TOTAL_SIZE     SZ_1M
#define FUSB_DISK_BLOCK_SIZE     512
#define FUSB_MAX_NUM_OF_DEV      10
#define FUSB_CTRL_ID             FUSB3_ID_0

static boolean usb_started = FALSE;
static FUsb usb;
static FUsbDev *usb_disk = NULL;
static u32 blk_num_in_use = 0;

static FMemp memp;
static u8 memp_buf[FUSB_MEMP_TOTAL_SIZE] __attribute((aligned(64)));

#define FUSB_DEBUG_TAG "FUSB_DISK"
#define FUSB_ERROR(format, ...) FT_DEBUG_PRINT_E(FUSB_DEBUG_TAG, format, ##__VA_ARGS__)
#define FUSB_WARN(format, ...) FT_DEBUG_PRINT_W(FUSB_DEBUG_TAG, format, ##__VA_ARGS__)
#define FUSB_INFO(format, ...) FT_DEBUG_PRINT_I(FUSB_DEBUG_TAG, format, ##__VA_ARGS__)
#define FUSB_DEBUG(format, ...) FT_DEBUG_PRINT_D(FUSB_DEBUG_TAG, format, ##__VA_ARGS__)

/*-----------------------------------------------------------------------*/
/* Get Drive Status                                                      */
/*-----------------------------------------------------------------------*/

DSTATUS disk_status (
	BYTE pdrv		/* Physical drive nmuber to identify the drive */
)
{
	DSTATUS status = STA_NOINIT;

	if (FT_COMPONENT_IS_READY == usb.is_ready)
		status &= ~STA_NOINIT; /* 假设U盘处于插入状态 */

	return status;
}


static int UsbPool(void)
{
    if (FALSE == usb_started)
        return -1;

    FUsbPoll(&usb);
    return 0;
}

static int UsbAddHubSupport(void)
{
    FError ret = FUSB_SUCCESS;
    FUsbDevIndex index;
    FUsbDevInitHandler handler = FUsbHubInit;

    index.category = FUSB_STANDARD_INTERFACE;
    index.class = FUSB_HUB_DEVICE;
    index.sub_class = 0;
    index.protocol = 0;

    ret = FUsbAssignDevInitFunc(&usb, &index, handler);
    return (FUSB_SUCCESS == ret) ? 0 : -1;
}

static int UsbAddMassaStorageSupport(void)
{
    FError ret = FUSB_SUCCESS;
    FUsbDevIndex index;
    FUsbDevInitHandler handler = FUsbMassStorageInit;

    index.category = FUSB_STANDARD_INTERFACE;
    index.class = FUSB_MASS_STORAGE_DEVICE;
    index.sub_class = 0x6;
    index.protocol = 0x50;

    ret = FUsbAssignDevInitFunc(&usb, &index, handler);
    return (FUSB_SUCCESS == ret) ? 0 : -1;    
}

static void *UsbMallocAlign(size_t size, size_t align)
{
    void *result = NULL;

	if (FUSB_DEFAULT_ALIGN == align)
	{
		result = FMempCalloc(&memp, 1, size);
	}
	else
	{
		result = FMempMallocAlign(&memp, size, align);
		if (NULL != result)
		{
			memset(result, 0, size);
		}
	}

    return result;
}

void UsbFree(void *ptr)
{
	if (NULL != ptr)
		FMempFree(&memp, ptr);

	return;	
}

static int UsbStart(u32 id)
{
    FError ret = FUSB_SUCCESS;
    FUsbConfig input_config;
    
    if (TRUE == usb_started)
        return 0;

    if (id >= FUSB3_NUM)
        return -1;

    memset(&usb, 0, sizeof(usb));
    memset(&input_config, 0, sizeof(input_config));

    input_config = *FUsbLookupConfig(id); /* lookup config if it is soc usb */

    /* create memory pool to support dynamic memory allocation */
	if (FT_SUCCESS != FMempInit(&memp, &memp_buf[0], &memp_buf[0] + FUSB_MEMP_TOTAL_SIZE))
    {
        return -5;
    }

    input_config.allocator.malloc_align = UsbMallocAlign;
    input_config.allocator.free = UsbFree;

    ret = FUsbCfgInitialize(&usb, &input_config);
    if (FUSB_SUCCESS == ret)
    {
        if (0 != UsbAddHubSupport())
            return -3;

        if (0 != UsbAddMassaStorageSupport())
            return -4;

        usb_started = TRUE;
    }

    printf("Usb stated, ret = %d\r\n", ret);
    return (FUSB_SUCCESS == ret) ? 0 : -1;
}

static int UsbExit(void)
{
    FUsbExit(&usb);
    return 0;
}

static FUsbDev *UsbGetFirstDevOfClass(const FUsbDevClass class)
{
    fsize_t devs_num;
    fsize_t loop;
    FUsbDev *target_dev = NULL;
    FUsbHc *hc = usb.hc;
	if (NULL == hc)
		return target_dev;

    FUsbDev **devs = FUSB_ALLOCATE(&usb, sizeof(FUsbDev *) * FUSB_MAX_NUM_OF_DEV, FUSB_DEFAULT_ALIGN);
	if (NULL == devs)
        return target_dev;

    devs_num = FUsbGetAllDevEntries(hc, devs, FUSB_MAX_NUM_OF_DEV);
    FUSB_INFO("Total %d devices", devs_num);
    for (loop = 0; loop < devs_num; loop++)
    {
        FUSB_INFO("    dev@%p", devs[loop]);
        FUSB_INFO("        ep num %d", devs[loop]->num_endp);
        FUSB_INFO("        dev address 0x%x", devs[loop]->address);
        FUSB_INFO("        hub attached %d", devs[loop]->hub);
        FUSB_INFO("        port attached %d", devs[loop]->port);
        FUSB_INFO("        speed type %d", devs[loop]->speed);
        FUSB_INFO("        class 0x%x", devs[loop]->class);

        if (class == devs[loop]->class)
        {
			target_dev = devs[loop];
			break;
		}
	}

    FUSB_FREE(&usb, devs);
    return target_dev;
}

/*-----------------------------------------------------------------------*/
/* Inidialize a Drive                                                    */
/*-----------------------------------------------------------------------*/

DSTATUS disk_initialize (
	BYTE pdrv				/* Physical drive nmuber to identify the drive */
)
{
	DSTATUS status = STA_NOINIT;

	if (0 == UsbStart(FUSB_CTRL_ID))
	{
        fsleep_millisec(100);

        FUsbPoll(&usb);

        /* get first mass storage device, ignore if there are more */
		usb_disk = UsbGetFirstDevOfClass(FUSB_MASS_STORAGE_DEVICE);
		
		if (NULL != usb_disk)
        {
			status &= ~STA_NOINIT;
            FUSB_INFO("init usb disk driver @%p ok", usb_disk);
            printf("    capcity(used): %ld MB \r\n", (u32)(((u64)blk_num_in_use * (u64)FUsbMscGetBlkSize(usb_disk)) / (SZ_1M)));
            printf("    capcity(total): %ld MB \r\n", FUsbMscGetCapcityMB(usb_disk));
            printf("    block num(used): %ld \r\n", blk_num_in_use);
            printf("    block num(total): %ld \r\n", FUsbMscGetBlkNum(usb_disk));
            printf("    block size: %d \r\n", FUsbMscGetBlkSize(usb_disk));
        }
        else
        {
            FUSB_ERROR("no usb disk found !!!");
        }
    }
	else
	{
		FUSB_ERROR("init usb disk driver failed");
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

	if (NULL == usb_disk)
		return RES_NOTRDY;

	if (0 != FUsbMscRwBlk512(usb_disk, sector, count, FUSB_DIR_DATA_IN, io_buf))
	{
		FUSB_ERROR("read usb sector [%d-%d] failed: 0x%x", sector, sector + count);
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

	if (NULL == usb_disk)
		return RES_NOTRDY;

	if (0 != FUsbMscRwBlk512(usb_disk, sector, count, FUSB_DIR_DATA_OUT, (u8 *)io_buf))
	{
		FUSB_ERROR("write usb sector [%d-%d] failed !!!", sector, sector + count);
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
        *((DWORD *)buff) = FUsbMscGetBlkNum(usb_disk);
        blk_num_in_use = *((DWORD *)buff);
        res = RES_OK;
        break;
    /* 返回磁盘扇区大小, 只用于f_mkfs() */
    case GET_SECTOR_SIZE:
        res = RES_PARERR;
        *((DWORD *)buff) = FUsbMscGetBlkSize(usb_disk);
        break;
    /* 每个扇区有多少个字节 */			
    case GET_BLOCK_SIZE:
        *((DWORD *)buff) = FUsbMscGetBlkSize(usb_disk);
        res = RES_OK;
        break;
    case CTRL_TRIM:
        res = RES_PARERR;
        break;
	}

	return res;
}












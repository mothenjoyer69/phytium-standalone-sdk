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
#include "interrupt.h"
#include "ff.h"
#include "diskio.h"		/* FatFs lower layer API */
#include "fpcie.h"
#include "fpcie_common.h"
#include "fsata.h"
#include "fsata_hw.h"

static FPcie pcie_obj;
static FSataCtrl sata_device;

#define PORT_NUM    1  /* sata link port 1 */
#ifdef CONFIG_TARGET_F2000_4
#define BUS_NUM 3 /* notice sata's bus number, ft2004-J7:3  */
#else
#define BUS_NUM 2 /* notice sata's bus number, d2000-J7:2  */
#endif
#define VENDOR_ID   0x1b4b
#define DEVICE_ID   0x9215

#define FSATA_DEBUG_TAG "FSATA-DISKIO"
#define FSATA_ERROR(format, ...)   FT_DEBUG_PRINT_E(FSATA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSATA_WARN(format, ...)    FT_DEBUG_PRINT_W(FSATA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSATA_INFO(format, ...)    FT_DEBUG_PRINT_I(FSATA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSATA_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FSATA_DEBUG_TAG, format, ##__VA_ARGS__)

/* 64位需要预留给内存池更大的空间 */
#if defined(__aarch64__)
static u8 mem[50000] __attribute__((aligned(128))) = {0};
#else
static u8 mem[50000] __attribute__((aligned(128))) = {0};
#endif

/*-----------------------------------------------------------------------*/
/* Get Drive Status                                                      */
/*-----------------------------------------------------------------------*/

DSTATUS disk_status (
	BYTE pdrv		/* Physical drive nmuber to identify the drive */
)
{
	DSTATUS status = STA_NOINIT;

	if (FT_COMPONENT_IS_READY == sata_device.is_ready)
		status &= ~STA_NOINIT; /* 假设Sata处于插入状态 */

	return status;
}

static uintptr_t FSataPcieInstall(void);

static uintptr FPCieFindSata(void)
{
    FPcieCfgInitialize(&pcie_obj, FPcieLookupConfig(FT_PCIE0_ID));

    FPcieFetchDeviceInBus(&pcie_obj, 0);

    uintptr base_addr = FSataPcieInstall();

    printf("BarAddress %p \r\n", base_addr);

    return base_addr;
}

static uintptr_t FSataPcieInstall(void)
{
    u32 device = 0;
    u32 function = 0;
    u32 bus = BUS_NUM;
    u32 vendor_id = VENDOR_ID;
    u32 device_id = DEVICE_ID;
    uintptr_t bar_addr ;
    FError ret = FT_SUCCESS;
    u32 bar_num = 5;

    FPcieIntxFun intx_fun =
    {
        .IntxCallBack = FSataIrqHandler,
        .args = &sata_device,
        .bdf = 0
    };

    ret = FPcieGetBusDeviceBarInfo(&pcie_obj, bus, vendor_id, device_id, \
                                    bar_num, &device, &function, &bar_addr);

    printf("FSataPcieIntrInstall BarAddress %p \r\n", bar_addr);

    if(ret != FT_SUCCESS)
    {
        return 0;
    }

    s32 pdf ;
    u16 command_value ;
    pdf = FPCIE_BDF(bus, device,function); 
    FPcieEcamReadConfig16bit(pcie_obj.config.ecam,pdf,FPCIE_COMMAND_REG,&command_value) ;
    command_value |= FPCIE_COMMAND_MASTER ;
    FPcieEcamWriteConfig16bit(pcie_obj.config.ecam,pdf,FPCIE_COMMAND_REG,command_value) ;

    ret = FPcieIntxRegiterIrqHandler(&pcie_obj, bus, device, function, &intx_fun) ;
    
    if(ret != FT_SUCCESS)
    {
        return 0;
    }

    InterruptSetPriority(FT_PCI_INTA_IRQ_NUM, 0);
    InterruptInstall(FT_PCI_INTA_IRQ_NUM, (IrqHandler)FPcieIntxIrqHandler, &pcie_obj, "pcieInta");
    InterruptUmask(FT_PCI_INTA_IRQ_NUM);
    InterruptSetPriority(FT_PCI_INTB_IRQ_NUM, 0);
    InterruptInstall(FT_PCI_INTB_IRQ_NUM, (IrqHandler)FPcieIntxIrqHandler, &pcie_obj, "pcieIntB");
    InterruptUmask(FT_PCI_INTB_IRQ_NUM);
    InterruptSetPriority(FT_PCI_INTC_IRQ_NUM, 0);
    InterruptInstall(FT_PCI_INTC_IRQ_NUM, (IrqHandler)FPcieIntxIrqHandler, &pcie_obj, "pcieIntC");
    InterruptUmask(FT_PCI_INTC_IRQ_NUM);
    InterruptSetPriority(FT_PCI_INTD_IRQ_NUM, 0);
    InterruptInstall(FT_PCI_INTD_IRQ_NUM, (IrqHandler)FPcieIntxIrqHandler, &pcie_obj, "pcieIntD");
    InterruptUmask(FT_PCI_INTD_IRQ_NUM);

    return bar_addr;
}

static void FSataIrqInit(void)
{
    FSataIrqEnable(&sata_device, FSATA_PORT_IRQ_FREEZE);
}
	
static int FSataInit(u8 port)
{
    const FSataConfig *config_p = NULL;
    FSataConfig input_cfg;
    FSataCtrl *instance_p = &sata_device;
    FError status = FSATA_SUCCESS;
#if 0
    uintptr sata_pci_addr = FPCieFindSata();
#else
    uintptr sata_pci_addr = FPCieFindSata();
#endif
    if (FT_COMPONENT_IS_READY == instance_p->is_ready)
    {
        FSATA_WARN("sata already init\r\n");
        return 0;
    }
    if (sata_pci_addr == 0)
    {
        FSATA_WARN("pcie find sata error\r\n");
        return 0;
    }

    memset(instance_p, 0, sizeof(*instance_p));

    /* Lookup default configs by instance id */
    config_p = FSataLookupConfig();
    if (NULL == config_p)
    {
        printf("config of sata instance non found\r\n");
        return -1;
    }

    /* Modify configuration */
    input_cfg = *config_p;
    input_cfg.base_addr = sata_pci_addr;

    /* Initialization */
    status = FSataCfgInitialize(instance_p, &input_cfg);
    if (FSATA_SUCCESS != status)
    {
        printf("init sata failed, ret: 0x%x\r\n", status);
        return -2;
    }

    status = FSataAhciStart(instance_p, port, (uintptr)mem);
    if (FSATA_SUCCESS != status)
    {
        printf("FSataAhciRestart sata failed, ret: 0x%x\r\n", status);
        return -3;
    }

    status = FSataAhciReadInfo(instance_p, port);
    if (FSATA_SUCCESS != status)
    {
        printf("FSataAhciReadInfo failed, ret: 0x%x\r\n", status);
        return -4;
    }

    FSataIrqInit();
    
    return 0;
}



/*-----------------------------------------------------------------------*/
/* Inidialize a Drive                                                    */
/*-----------------------------------------------------------------------*/

DSTATUS disk_initialize (
	BYTE pdrv				/* Physical drive nmuber to identify the drive */
)
{
	DSTATUS status = STA_NOINIT;

	if (FSATA_SUCCESS == FSataInit(PORT_NUM))
	{
		status &= ~STA_NOINIT;
		FSATA_INFO("init sdmmc driver ok");
	}
	else
	{
		FSATA_ERROR("init sdmmc driver failed");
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
	UINT err = FSATA_SUCCESS;

	err = FSataReadWrite(&sata_device, PORT_NUM, sector, count, io_buf, 0);

	if (FSATA_SUCCESS != err)
	{
		FSATA_ERROR("read sd sector [%d-%d] failed: 0x%x", sector, sector + count, err);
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
	UINT err = FSATA_SUCCESS;

	err = FSataReadWrite(&sata_device, PORT_NUM, sector, count, (u8 *)io_buf, 1);

	if (FSATA_SUCCESS != err)
	{
		FSATA_ERROR("write sd sector [%d-%d] failed: 0x%x", sector, sector + count, err);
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
			*((DWORD *)buff) = (sata_device.port[PORT_NUM].dev_info.lba > 1887436800 ) ? 1887436800 : sata_device.port[PORT_NUM].dev_info.lba;
			res = RES_OK; /* 最多使用1000个sector */
			break;
		/* 返回磁盘扇区大小, 只用于f_mkfs() */
		case GET_SECTOR_SIZE:
			res = RES_PARERR;
			break;
		/* 每个扇区有多少个字节 */			
		case GET_BLOCK_SIZE:
			*((DWORD *)buff) = sata_device.port[PORT_NUM].dev_info.blksz;
			res = RES_OK;
			break;
		case CTRL_TRIM:
			res = RES_PARERR;
			break;
		}

	FSATA_INFO("cmd %d, buff: %p", cmd, *((DWORD*) buff));
	return res;
}












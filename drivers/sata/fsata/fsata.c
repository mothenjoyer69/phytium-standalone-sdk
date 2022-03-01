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
 * FilePath: fsata.c
 * Date: 2022-02-10 14:55:11
 * LastEditTime: 2022-02-18 09:05:09
 * Description:  This files is for sata ctrl function implementation
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include <string.h>
#include <stdlib.h>
#include "ft_types.h"
#include "ft_assert.h"
#include "cache.h"
#include "ft_debug.h"
#include "fsleep.h"
#include "swap.h"

#include "fsata.h"
#include "fsata_hw.h"

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/************************** Variable Definitions *****************************/

#define FSATA_DEBUG_TAG "SATA"
#define FSATA_ERROR(format, ...)     FT_DEBUG_PRINT_E(FSATA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSATA_INFO(format, ...)      FT_DEBUG_PRINT_I(FSATA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSATA_DEBUG(format, ...)     FT_DEBUG_PRINT_D(FSATA_DEBUG_TAG, format, ##__VA_ARGS__)

#ifndef MAX_SATA_BLOCKS_READ_WRITE
#define MAX_SATA_BLOCKS_READ_WRITE	0x80
#endif

/* Maximum timeouts for each event */
#define WAIT_MS_SPINUP	10000
#define WAIT_MS_DATAIO	10000
#define WAIT_MS_FLUSH	5000
#define WAIT_MS_LINKUP	200

static FError FSataAhciDataIO(FSataCtrl *instance_p, u8 port, u8 *fis,
							  int fis_len, u8 *buf, int buf_len, u8 is_write);

/**
 * @name: FSataAhciPortBase
 * @msg: get port x base address
 * @param {uintptr} base_address FSata base address
 * @param {u32} port sata port number
 * @return {uintptr} port x base address
 */
static uintptr FSataAhciPortBase(uintptr base_address, u32 port)
{
	return (base_address + 0x100 + (port * 0x80));
}

/**
 * @name: FSataWaitCmdCompleted
 * @msg: read register status and wait command execution is completed
 * @param {uintptr} reg FSata register
 * @param {int} timeout_msec wait timeout value
 * @param {u32} sign register status flag bit
 * @return {int} return 0 if command execute success, return -1 if command execute timeout 
 */
static int FSataWaitCmdCompleted(uintptr reg, int timeout_msec, u32 sign)
{
	int i;
	u32 status = 0;

	for (i = 0; ((status = FtIn32(reg)) & sign) && (i < timeout_msec); i++)
    {
        fsleep_millisec(1);
    }

    return (i < timeout_msec) ? 0 : -1;
}

/**
 * @name: FSataAhciLinkUp
 * @msg:  确认sata的ahci连接状态
 * @param {FSataCtrl} *instance_p is a pointer to the FSataCtrl instance.
 * @param {u8} port 端口号
 * @return {int} return FSATA_SUCCESS if is link ready, return FSATA_ERR_TIMEOUT if link timeout 
 */
static FError FSataAhciLinkUp(FSataCtrl *instance_p, u8 port)
{
	u32 tmp;
	int i = 0;
	uintptr port_mmio = instance_p->port[port].port_mmio;

	/*
	 * Bring up SATA link.
	 * SATA link bringup time is usually less than 1 ms; only very
	 * rarely has it taken between 1-2 ms. Never seen it above 2 ms.
	 */
	while(i < WAIT_MS_LINKUP)
	{
		tmp = FSATA_READ_REG32(port_mmio, FSATA_PORT_SCR_STAT);
		tmp &= FSATA_PORT_SCR_STAT_DET_MASK;
		if (tmp == FSATA_PORT_SCR_STAT_DET_PHYRDY)
			return FSATA_SUCCESS;
		fsleep_microsec(1000);
		i++;
	}
	return FSATA_ERR_TIMEOUT;

}

/**
 * @name: FSataAhciInquiry
 * @msg:  查询sata的信息
 * @param {FSataCtrl} *instance_p is a pointer to the FSataCtrl instance.
 * @param {u8} port 端口号
 * @return {int} return FSATA_SUCCESS if is link ready, return FSATA_ERR_TIMEOUT if link timeout 
 */
static FError FSataAhciInquiry(FSataCtrl *instance_p, u8 port)
{
    FT_ASSERTNONVOID(instance_p != NULL);
    FT_ASSERTNONVOID(instance_p->is_ready == FT_COMPONENT_IS_READY);
	uintptr base_addr = instance_p->config.base_addr;
	FError ret = FSATA_SUCCESS;
	u16 *idbuf;
	
	/* 64位需要预留给内存池更大的空间 */
	#if defined(__aarch64__)
	static u16 tmpid[FSATA_ID_WORDS] __attribute__((aligned(128))) = {0};
	#else
	static u16 tmpid[FSATA_ID_WORDS] __attribute__((aligned(128))) = {0};
	#endif

	u32 transfer_size; /* number of bytes per iteration */

	u8 fis[20];
	/* Preset the FIS */
	memset(fis, 0, sizeof(fis));
	
	fis[0] = 0x27;		 /* Register Host to Device FIS */
	fis[1] = (1 << 7);	 /* Command FIS. */
	fis[2] = FSATA_CMD_ID_ATA; /* Command byte. */

	FSATA_DEBUG("FSataAhciInquiry. port = %d, tmpid = %p", port, tmpid);

	ret = FSataAhciDataIO(instance_p, port, (u8 *)&fis, sizeof(fis),
							(u8 *)tmpid, FSATA_ID_WORDS * 2, 0);
	if (ret != FSATA_SUCCESS)
	{
		FSATA_ERROR("FSataAhciInquiry: command failure. ret = %#x", ret);
		return FSATA_ERR_OPERATION;
	}

	if (!instance_p->ataid[port]) 
	{
		instance_p->ataid[port] = tmpid;
	}

    return FSATA_SUCCESS;
}

static void FSataIdentityCopy(unsigned char *dest, unsigned char *src,
			   unsigned int len)
{
	FT_ASSERTVOID(dest != NULL);
	FT_ASSERTVOID(src != NULL);
	FT_ASSERTVOID(len != 0);

	unsigned int start, end;

	start = 0;
	while (start < len) 
	{
		if (src[start] != 0x20)/* character is not sapce */
			break;
		start++;
	}
	end = len-1;
	while (end > start) 
	{
		if (src[end] != 0x20)/* character is not sapce */
			break;
		end--;
	}
	for (; start <= end; start++)
		*dest ++= src[start];
	*dest = '\0';
}

static u64 FSataIdToSectors(u16 *id)
{
	if (FSataIdHasLba(id)) 
	{
		if (FSataIdHasLba48(id))
			return FSATA_ID_U64(id, FSATA_ID_LBA48_SECTORS);
		else
			return FSATA_ID_U32(id, FSATA_ID_LBA_SECTORS);
	} 
	else 
	{
		return 0;
	}
}

static char *FSataIdStrCopy(u16 *target, u16 *src, int len)
{
	int i;
	for (i = 0; i < len / 2; i++)
		target[i] = __swab16(src[i]);
	return (char *)target;
}

/*
 * Overflowless variant of (block_count * mul_by / 2**div_by)
 * when div_by > mul_by
 * 
 * Converts the number of blocks in 512 byte to 0.1MB
 */
static unsigned long FSataBlockToMB(unsigned long block_count, unsigned long mul_by, int div_by)
{
	unsigned long bc_quot, bc_rem;

	/* x * m / d == x / d * m + (x % d) * m / d */
	bc_quot = (block_count >> div_by);	 /* upper > div_by bit */
	bc_rem  = block_count - (bc_quot << div_by); /* low div_by bit */
	return (bc_quot * mul_by + ((bc_rem * mul_by) >> div_by));
}

/**
 * @name: FSataInfoPrint
 * @msg:  输出sata的信息
 * @param {FSataInfo} *dev_desc is a pointer to the FSata information.
 * @return {void} 
 */
void FSataInfoPrint(FSataInfo *dev_desc)
{
	unsigned long lba512; /* number of blocks if 512bytes block size */

	if (dev_desc->type == FSATA_DEV_TYPE_UNKNOWN) 
	{
		FSATA_INFO ("not available");
		return;
	}

	if(dev_desc->if_type == FSATA_IF_TYPE_SCSI)
	{
		FSATA_INFO("Vendor: %s Prod: %s Rev: %s",
			dev_desc->vendor,
			dev_desc->product,
			dev_desc->revision);
	}

	if (dev_desc->removable)
		FSATA_INFO("Type: Removable ");

	if ((dev_desc->type & 0x1F) == FSATA_DEV_TYPE_HARDDISK)
	{
		FSATA_INFO("Type: Hard Disk");
	}
	
	if ((dev_desc->lba > 0L) && (dev_desc->blksz > 0L)) 
	{
		unsigned long mb, mb_quot, mb_rem, gb, gb_quot, gb_rem;
		unsigned long lba;

		lba = dev_desc->lba;

		lba512 = (lba * (dev_desc->blksz/512));
		/* round to 1 digit */
		/* 2048 = (1024 * 1024) / 512 MB */
		mb = FSataBlockToMB(lba512, 10, 11);

		FSATA_INFO("lba512=%lu, mb=%lu", lba512, mb);

		mb_quot	= mb / 10;
		mb_rem	= mb - (10 * mb_quot);

		gb = mb / 1024;
		gb_quot	= gb / 10;
		gb_rem	= gb - (10 * gb_quot);

		FSATA_INFO ("Capacity: %lu.%lu MB = %lu.%lu GB (%lu x %lu)",
			mb_quot, mb_rem,
			gb_quot, gb_rem,
			(unsigned long)lba,
			dev_desc->blksz);
	} 
	else 
	{
		FSATA_INFO ("Capacity: not available");
	}
}


static FError FSataAhciReadCapacity(FSataCtrl *instance_p, u8 port, 
									unsigned long *capacity, unsigned long *blksz)
{
    FT_ASSERTNONVOID(instance_p != NULL);
    FT_ASSERTNONVOID(instance_p->is_ready == FT_COMPONENT_IS_READY);
	uintptr base_addr = instance_p->config.base_addr;
	FError ret = FSATA_SUCCESS;

	u32 transfer_size; /* number of bytes per iteration */

	if (!instance_p->ataid[port]) 
	{
		FSATA_ERROR("READ CAPACITY10 command failure. "
		       "\tNo ATA info!\n"
		       "\tPlease run command INQUIRY first!");
		return FSATA_ERR_OPERATION;
	}

	FSATA_DEBUG("instance_p->ataid[port]=%d, port=%d", \
				*instance_p->ataid[port], port);

	u64 cap64 = FSataIdToSectors(instance_p->ataid[port]);
	if (cap64 > 0x100000000ULL)
		cap64 = 0xffffffff;

	*capacity = (unsigned long)(cap64);
	if (*capacity != 0xffffffff) {
		/* Read capacity (10) was sufficient for this drive. */
		*blksz = 512;
		return FSATA_SUCCESS;
	}
	else
	{
		FSATA_DEBUG("should read capacity 16?");
	}

    return FSATA_SUCCESS;
}

/**
 * @name: FSataAhciReadInfo
 * @msg:  get sata information
 * @param {FSataCtrl} *instance_p is a pointer to the FSataCtrl instance.
 * @param {u8} port number
 * @return {FError} return FSATA_SUCCESS if read successful, return others if read failed 
 */
FError FSataAhciReadInfo(FSataCtrl *instance_p, u8 port)
{
    FT_ASSERTNONVOID(instance_p != NULL);
    FT_ASSERTNONVOID(instance_p->is_ready == FT_COMPONENT_IS_READY);
	uintptr base_addr = instance_p->config.base_addr;
	FError ret = FSATA_SUCCESS;

	u16 *idbuf;
	unsigned char perq, modi;

	unsigned long capacity, blksz;

	unsigned char info_data[50];

	ret = FSataAhciInquiry(instance_p, port);
	if(ret != FSATA_SUCCESS)
	{
		FSATA_ERROR("FSataAhciInquiry!");
		return FSATA_ERR_OPERATION;
	}
	
	/* Clean ccb data buffer */
	memset(info_data, 0, sizeof(info_data));

	idbuf = instance_p->ataid[port];

	memcpy(&info_data[8], "ATA     ", 8); /* copy 8 bytes */
	FSataIdStrCopy((u16 *)&info_data[16], &idbuf[FSATA_ID_PROD], 16);
	FSataIdStrCopy((u16 *)&info_data[32], &idbuf[FSATA_ID_FW_REV], 4);

	perq = info_data[0];
	modi = info_data[1];
	if ((perq & 0x1f) == 0x1f)
		return FSATA_UNKNOWN_DEVICE; /* skip unknown devices */
	if ((modi & 0x80) == 0x80) /* drive is removable */
		instance_p->port[port].dev_info.removable = TRUE;

	/* get info for this device */
	FSataIdentityCopy((unsigned char *)instance_p->port[port].dev_info.vendor, &info_data[8], 8);
	FSataIdentityCopy((unsigned char *)instance_p->port[port].dev_info.product, &info_data[16], 16);
	FSataIdentityCopy((unsigned char *)instance_p->port[port].dev_info.revision, &info_data[32], 4);
	if (instance_p->port[port].dev_info.removable) 
	{
			instance_p->port[port].dev_info.type = perq;
			return ret;
	}

	ret = FSataAhciReadCapacity(instance_p, port, &capacity, &blksz);
	if(ret != FSATA_SUCCESS)
	{
		FSATA_ERROR("FSataAhciReadCapacity error!");
		return FSATA_ERR_OPERATION;
	}

	instance_p->port[port].dev_info.lba = capacity;
	instance_p->port[port].dev_info.blksz = blksz;
	instance_p->port[port].dev_info.if_type = FSATA_IF_TYPE_SCSI;
	instance_p->port[port].dev_info.type = perq;

	FSataInfoPrint(&(instance_p->port[port].dev_info));

	return ret;
}

/**
 * @name: FSataAhciReset
 * @msg: reset ahci / hba(host bus adapter)
 * @param {FSataCtrl} *instance_p is a pointer to the FSataCtrl instance
 * @return {FError} return FSATA_SUCCESS if successful, return others if failed  
 */
static FError FSataAhciReset(FSataCtrl *instance_p)
{
	FT_ASSERTNONVOID(instance_p != NULL);
    FT_ASSERTNONVOID(instance_p->is_ready == FT_COMPONENT_IS_READY);
	int i = 1000;
	uintptr base_addr = instance_p->config.base_addr;

	u32 reg_val = 0;
	/* read host control register and reset */
	reg_val = FSATA_READ_REG32(base_addr, FSATA_HOST_CTL);

	if ((reg_val & FSATA_HOST_RESET) == 0)
		FSATA_WRITE_REG32(base_addr, FSATA_HOST_CTL, reg_val | FSATA_HOST_RESET);

	/* reset must complete within 1 millisecond, or the hardware should be considered fried.*/
	do 
	{
		fsleep_microsec(1000);
		reg_val = FSATA_READ_REG32(base_addr, FSATA_HOST_CTL);
		i--;
	} while ((i > 0) && (reg_val & FSATA_HOST_RESET));

	if (i == 0) {
		FSATA_ERROR("controller reset failed (0x%x)", reg_val);
		return FSATA_ERR_TIMEOUT;
	}

	return FSATA_SUCCESS;

}

/**
 * @name: FSataAhciInit
 * @msg: init ahci / hba(host bus adapter)
 * @param {FSataCtrl} *instance_p is a pointer to the FSataCtrl instance
 * @return {FError} return FSATA_SUCCESS if successful, return others if failed  
 */
static FError FSataAhciInit(FSataCtrl *instance_p)
{
	FT_ASSERTNONVOID(instance_p != NULL);
    FT_ASSERTNONVOID(instance_p->is_ready == FT_COMPONENT_IS_READY);
	uintptr base_addr = instance_p->config.base_addr;
	u32 cap_val = 0;
	FError ret = FSATA_SUCCESS;
	u32 i, j;
	uintptr port_mmio = 0; /* ahci port x address */
	u32 tmp = 0;
	u32 cmd = 0;

	/* read host control register and reset */
	cap_val = FSATA_READ_REG32(base_addr, FSATA_HOST_CAP);

	/* Staggered Spin-up. Not needed. uboot is done */
	cap_val &= (FSATA_HOST_CAP_SSS | FSATA_HOST_CAP_SPM);
	cap_val |= FSATA_HOST_CAP_SSS;  

	ret = FSataAhciReset(instance_p);
	if(ret != FSATA_SUCCESS)
		return ret;

	/* ahci enable */
	FSATA_WRITE_REG32(base_addr, FSATA_HOST_CTL, FSATA_HOST_AHCI_EN);

	/* write cap enable Staggered Spin-up */
	FSATA_WRITE_REG32(base_addr, FSATA_HOST_CAP, cap_val);

	/* ahci enable */
	FSATA_WRITE_REG32(base_addr, FSATA_HOST_PORTS_IMPL, 0xf);
	
	instance_p->cap = FSATA_READ_REG32(base_addr, FSATA_HOST_CAP);
	instance_p->port_map = FSATA_READ_REG32(base_addr, FSATA_HOST_PORTS_IMPL);
	u32 port_map = instance_p->port_map;
	instance_p->n_ports = (instance_p->cap & 0x1f) + 1;

	FSATA_DEBUG("cap 0x%x  port_map 0x%x  n_ports %d",
				instance_p->cap, instance_p->port_map, instance_p->n_ports);
	
	for (i = 0; i < instance_p->n_ports; i++) 
	{
		if (!(port_map & (1 << i)))
			continue;
		instance_p->port[i].port_mmio = FSataAhciPortBase(base_addr, i);
		port_mmio = instance_p->port[i].port_mmio;

		/* make sure port is not active */
		tmp = FSATA_READ_REG32(port_mmio, FSATA_PORT_CMD);
		if (tmp & (FSATA_PORT_CMD_LIST_ON | FSATA_PORT_CMD_FIS_ON |
			   FSATA_PORT_CMD_FIS_RX | FSATA_PORT_CMD_START)) 
		{
			FSATA_DEBUG("Port %d is active. Deactivating.", i);
			tmp &= ~(FSATA_PORT_CMD_LIST_ON | FSATA_PORT_CMD_FIS_ON |
				 FSATA_PORT_CMD_FIS_RX | FSATA_PORT_CMD_START);
			FSATA_WRITE_REG32(port_mmio, FSATA_PORT_CMD, tmp);

			/* spec says 500 msecs for each bit, so this is slightly incorrect.*/
			fsleep_millisec(500);
		}

		/* Add the spinup command to whatever mode bits may
		 * already be on in the command register.*/
		cmd = FSATA_READ_REG32(port_mmio, FSATA_PORT_CMD);
		cmd |= FSATA_PORT_CMD_SPIN_UP;
		FSATA_WRITE_REG32(port_mmio, FSATA_PORT_CMD, cmd);

		/* Bring up SATA link. */
		ret = FSataAhciLinkUp(instance_p, i);
		if (ret) 
		{
			FSATA_DEBUG("port_mmio %p, SATA link %d timeout", port_mmio, i) ;
			continue;
		} 
		else 
		{
			FSATA_DEBUG("port_mmio %p , %d SATA link ok.",port_mmio, i) ;
		}

		/* Clear error status */
		tmp = FSATA_READ_REG32(port_mmio, FSATA_PORT_SCR_ERR);
		if (tmp)
			FSATA_WRITE_REG32(port_mmio, FSATA_PORT_SCR_ERR, tmp);

		j = 0;
		while (j < WAIT_MS_SPINUP) 
		{
			tmp = FSATA_READ_REG32(port_mmio, FSATA_PORT_TFDATA);
			if(!(tmp & (FSATA_PORT_TFDATA_ATA_BUSY | FSATA_PORT_TFDATA_ATA_DRQ)))
				break;
			fsleep_microsec(1000);
			tmp = FSATA_READ_REG32(port_mmio, FSATA_PORT_SCR_STAT);
			tmp &= FSATA_PORT_SCR_STAT_DET_MASK;
			if (tmp == FSATA_PORT_SCR_STAT_DET_PHYRDY)
				break;
			j++;
		}

		tmp = FSATA_READ_REG32(port_mmio, FSATA_PORT_SCR_STAT) & FSATA_PORT_SCR_STAT_DET_MASK;
		if (tmp == FSATA_PORT_SCR_STAT_DET_COMINIT)
		{
			FSATA_DEBUG("SATA link %d down (COMINIT received), retrying...", i);
			i--;
			continue;
		}

		if (j == WAIT_MS_SPINUP)
			FSATA_DEBUG("spinup timeout.");

		tmp = FSATA_READ_REG32(port_mmio, FSATA_PORT_SCR_ERR);
		FSATA_WRITE_REG32(port_mmio, FSATA_PORT_SCR_ERR, tmp);

		/* ack any pending irq events for this port */
		tmp = FSATA_READ_REG32(port_mmio, FSATA_PORT_IRQ_STAT);
		if (tmp)
			FSATA_WRITE_REG32(port_mmio, FSATA_PORT_IRQ_STAT, tmp);

		FSATA_WRITE_REG32(base_addr, FSATA_HOST_IRQ_STAT, (1 << i));

		/* register linkup ports */
		tmp = FSATA_READ_REG32(port_mmio, FSATA_PORT_SCR_STAT);
		if ((tmp & FSATA_PORT_SCR_STAT_DET_MASK) == FSATA_PORT_SCR_STAT_DET_PHYRDY)
			instance_p->link_port_map |= (0x01 << i);
	}

	tmp = FSATA_READ_REG32(base_addr, FSATA_HOST_CTL);
	FSATA_WRITE_REG32(base_addr, FSATA_HOST_CTL, tmp | FSATA_HOST_IRQ_EN);
	tmp = FSATA_READ_REG32(base_addr, FSATA_HOST_CTL);

	return FSATA_SUCCESS;
}

/**
 * @name: FSataAhciPortStart
 * @msg: init ahci port, allocate Port Memory Usage
 * @param {FSataCtrl} *instance_p is a pointer to the FSataCtrl instance
 * @param {u8} port number
 * @param {uintptr} memory allocated to port
 * @return {FError} return FSATA_SUCCESS if successful, return others if failed  
 */
static FError FSataAhciPortStart(FSataCtrl *instance_p, u8 port, uintptr mem)
{
	FT_ASSERTNONVOID(instance_p != NULL);
    FT_ASSERTNONVOID(instance_p->is_ready == FT_COMPONENT_IS_READY);
	uintptr base_addr = instance_p->config.base_addr;
	
	FError ret = FSATA_SUCCESS;
	FSataAhciIoPorts *port_info = &(instance_p->port[port]);
	uintptr port_mmio = port_info->port_mmio;
	u32 port_status = 0;

	instance_p->private_data |= (1 << port);

	port_status = FSATA_READ_REG32(port_mmio, FSATA_PORT_SCR_STAT);
	
	if ((port_status & 0xf) != FSATA_PORT_SCR_STAT_DET_PHYRDY) {
		FSATA_ERROR("No Link on this port!");
		return FSATA_ERR_OPERATION;
	}

	FSATA_DEBUG("mem = %p, cmd_list = %p, port_info->rx_fis=%p, cmd_tbl_base_addr = %p\n", \
				mem, port_info->cmd_list, port_info->rx_fis, port_info->cmd_tbl_base_addr);

	if (!mem)
	{
		free(port_info);
		FSATA_ERROR("No mem for table!");
		return FSATA_ERR_OPERATION;
	}

	memset((void *)mem, 0, FSATA_AHCI_PORT_PRIV_DMA_SZ);

	/*
	 * First item in chunk of DMA memory: 32-slot command table,
	 * 32 bytes each in size
	 */
	port_info->cmd_list =(FSataAhciCommandList *)(mem);
	mem += FSATA_AHCI_COMMAND_LIST_SIZE;

	/*
	 * Second item: Received-FIS area
	 */
	port_info->rx_fis = (FSataAhciRecvFis *)(mem);
	mem += FSATA_AHCI_RX_FIS_SZ;

	/*
	 * Third item: data area for storing a single command
	 * and its scatter-gather table
	 */
	port_info->cmd_tbl_base_addr = (unsigned long)mem;
	FSATA_DEBUG("cmd_list = %p, port_info->rx_fis=%p, cmd_tbl_dma = %p\n", \
				port_info->cmd_list, port_info->rx_fis, port_info->cmd_tbl_base_addr);

	mem += FSATA_AHCI_CMD_TBL_HDR;
	port_info->cmd_tbl_prdt =(FSataAhciCommandTablePrdt *)mem;
	FSATA_DEBUG("cmd_tbl_prdt = %lx", port_info->cmd_tbl_prdt);

	FSATA_WRITE_REG32(port_mmio, FSATA_PORT_LST_ADDR, (unsigned long)port_info->cmd_list);

	FSATA_WRITE_REG32(port_mmio, FSATA_PORT_FIS_ADDR, (unsigned long)port_info->rx_fis);

	FSATA_WRITE_REG32(port_mmio, FSATA_PORT_CMD, FSATA_PORT_CMD_ICC_ACTIVE | FSATA_PORT_CMD_FIS_RX |
			  FSATA_PORT_CMD_POWER_ON | FSATA_PORT_CMD_SPIN_UP | FSATA_PORT_CMD_START);

	/*
	 * Make sure interface is not busy based on error and status
	 * information from task file data register before proceeding
	 */
	if (FSataWaitCmdCompleted(port_mmio + FSATA_PORT_TFDATA, WAIT_MS_SPINUP, FSATA_BUSY))
    {
		FSATA_DEBUG("timeout exit!");
		return FSATA_ERR_TIMEOUT;
	}

	return ret;
}

/**
 * @name: FSataAhciStart
 * @msg: sata ahci start, include ahci init and port start function
 * @param {FSataCtrl} *instance_p is a pointer to the FSataCtrl instance
 * @param {u8} port number
 * @param {uintptr} memory allocated to port
 * @return {FError} return FSATA_SUCCESS if successful, return others if failed  
 */
FError FSataAhciStart(FSataCtrl *instance_p, u8 port, uintptr mem)
{

	FT_ASSERTNONVOID(instance_p != NULL);
    FT_ASSERTNONVOID(instance_p->is_ready == FT_COMPONENT_IS_READY);

	FError ret = FSATA_SUCCESS;
	ret = FSataAhciInit(instance_p);
	if (FSATA_SUCCESS != ret)
    {
        FSATA_ERROR("FSataAhciInit sata failed, ret: 0x%x", ret);
        return ret;
    }

    ret = FSataAhciPortStart(instance_p, port, mem);
    if (FSATA_SUCCESS != ret)
    {
        FSATA_ERROR("FSataAhciPortStart failed, ret: 0x%x", ret);
        return ret;
    }

	return ret;
}

/**
 * @name: FSataAhciFillCmdTablePrdt
 * @msg: allocate ahci command table prdt information
 * @param {FSataCtrl} *instance_p is a pointer to the FSataCtrl instance
 * @param {u8} port number
 * @param {unsigned char} *buffer, data buffer address
 * @param {int} buf_len, data length
 * @return {int} return item_count if successful, return -1 if failed  
 */
static int FSataAhciFillCmdTablePrdt(FSataCtrl *instance_p, u8 port,
			unsigned char *buf, int buf_len)
{
	FT_ASSERTNONVOID(instance_p != NULL);
    FT_ASSERTNONVOID(instance_p->is_ready == FT_COMPONENT_IS_READY);

	FSataAhciIoPorts *port_info = &(instance_p->port[port]);
	FSataAhciCommandTablePrdt *command_table_prdt = port_info->cmd_tbl_prdt;
	int item_count;
	int i;

	item_count = ((buf_len - 1) / MAX_DATA_BYTE_COUNT) + 1;
	if (item_count > FSATA_AHCI_MAX_SG) {
		FSATA_DEBUG("Error:Too much sg!");
		return -1;
	}

	for (i = 0; i < item_count; i++) {
		command_table_prdt->addr_low = ((unsigned long) buf + i * MAX_DATA_BYTE_COUNT);
		command_table_prdt->addr_high = 0;
		command_table_prdt->data_byte = (0x3fffff &
					  (buf_len < MAX_DATA_BYTE_COUNT
					   ? (buf_len - 1)
					   : (MAX_DATA_BYTE_COUNT - 1)));
		command_table_prdt++;
		buf_len -= MAX_DATA_BYTE_COUNT;
	}

	return item_count;
}

/**
 * @name: FSataAhciFillCmdList
 * @msg: allocate ahci command list information
 * @param {FSataAhciIoPorts} *port_info is a pointer to the FSataAhciIoPorts instance
 * @param {u32} prdtl_flags_cfl, prdtl+flag+cfl
 * @return {void} 
 */
static void FSataAhciFillCmdList(FSataAhciIoPorts *port_info, u32 prdtl_flags_cfl)
{
	FT_ASSERTVOID(port_info != NULL);

	port_info->cmd_list->prdtl_flags_cfl = prdtl_flags_cfl;
	port_info->cmd_list->status = 0;
	port_info->cmd_list->tbl_addr = ((u32)port_info->cmd_tbl_base_addr & 0xffffffff);
}

/**
 * @name: FSataAhciDataIO
 * @msg: transfer ahci command fis and data buffer
 * @param {FSataCtrl} *instance_p is a pointer to the FSataCtrl instance
 * @param {u8} port number
 * @param {u8} *fis, command fis buffer
 * @param {int} fis_len, command fis length
 * @param {u8} *buf, data read/write buffer
 * @param {int} buf_len, data length
 * @param {u8} is_write, 0-read, 1-write
 * @return {FError} return FSATA_SUCCESS if successful, return others if failed
 */
static FError FSataAhciDataIO(FSataCtrl *instance_p, u8 port, u8 *fis,
			       int fis_len, u8 *buf, int buf_len, u8 is_write)
{
	FT_ASSERTNONVOID(instance_p != NULL);
    FT_ASSERTNONVOID(instance_p->is_ready == FT_COMPONENT_IS_READY);
	FT_ASSERTNONVOID(fis != NULL);

	FSataAhciIoPorts *port_info = &(instance_p->port[port]);

	uintptr base_addr = instance_p->config.base_addr;
	uintptr port_mmio = instance_p->port[port].port_mmio;

	if (port > instance_p->n_ports)
	{
		FSATA_DEBUG("Invalid port number %d", port);
		return FSATA_ERR_INVAILD_PARAMETER;
	}

	u32 port_status = FSATA_READ_REG32(port_mmio, FSATA_PORT_SCR_STAT);
	if ((port_status & 0xf) != 0x03)
	{
		FSATA_DEBUG("No Link on port %d!", port);
		return FSATA_ERR_OPERATION;
	}
	FSATA_DEBUG("port_info command table=%#x, fis=%#x, fislen=%d, buf=%#x!", (unsigned char *)port_info->cmd_tbl_base_addr, fis, fis_len, buf);
	
	memcpy((unsigned char *)port_info->cmd_tbl_base_addr, fis, fis_len);
	FSATA_DEBUG("..........fis=%p, port_info->cmd_tbl_base_addr=%p\r\n", fis, port_info->cmd_tbl_base_addr);

	/* buf len, command list DW0-PRDTL */
	int sg_count = FSataAhciFillCmdTablePrdt(instance_p, port, buf, buf_len);
	
	/* command list DW0: PRDTL(buf len) + W/R + CFL(fis len, 4 Byte(Dword) aligned) */
	u32 prdtl_flags_cfl = (sg_count << 16) | (is_write << 6) | (fis_len >> 2);
	FSATA_DEBUG("buf_len %d, sg_count %d, fis_len %d, prdtl_flags_cfl %#x!", buf_len, sg_count, fis_len, prdtl_flags_cfl);
	FSataAhciFillCmdList(port_info, prdtl_flags_cfl);

	FSATA_WRITE_REG32(port_mmio, FSATA_PORT_CMD_ISSUE, 1);

	if (FSataWaitCmdCompleted(port_mmio + FSATA_PORT_CMD_ISSUE, WAIT_MS_DATAIO, 0x1)) 
	{
		FSATA_ERROR("timeout exit!");
		return FSATA_ERR_TIMEOUT;
	}

	return FSATA_SUCCESS;
}


/**
 * @name: FSataReadWrite
 * @msg: read or write sata block data by pio
 * @param {FSataCtrl} *instance_p FSata驱动控制数据
 * @param {u32} start FSata read start block
 * @param {u32} blk_cnt FSata read blk count
 * @param {u8} *buffer FSata read data buffer
 * @param {u8} is_write FSata read or write, 0-read, others-write
 * @return {FError} return FSATA_SUCCESS if successful, return others if failed
 */
FError FSataReadWrite(FSataCtrl *instance_p, u8 port, u32 start, 
								u16 blk_cnt, u8 *buffer, u8 is_write)
{
	FT_ASSERTNONVOID(instance_p != NULL);
    FT_ASSERTNONVOID(instance_p->is_ready == FT_COMPONENT_IS_READY);
	uintptr base_addr = instance_p->config.base_addr;
	FError ret = FSATA_SUCCESS;

	u16 blocks = blk_cnt;
	u16 now_blocks; /* number of blocks per iteration */
	u32 transfer_size; /* number of bytes per iteration */

	u8 fis[20];
	/* Preset the FIS */
	memset(fis, 0, sizeof(fis));
	
	fis[0] = 0x27;		 /* Host to device FIS. */
	fis[1] = (1 << 7);	 /* Command FIS. */
	fis[2] = is_write ? FSATA_CMD_WRITE_EXT : FSATA_CMD_READ_EXT; /* Command byte (read). */

	FSATA_DEBUG("FSataReadWrite. port = %d, buffer=%p", port, buffer);

	while(blocks)
	{
		now_blocks = min((u16)MAX_SATA_BLOCKS_READ_WRITE, blocks);

		transfer_size = FSATA_SECT_SIZE * now_blocks;

		fis[4] = ((start >> 0)  & 0xff); /* lba */
		fis[5] = ((start >> 8)  & 0xff);
		fis[6] = ((start >> 16) & 0xff);
		fis[7] = (1 << 6); /* device reg: set LBA mode */
		fis[8] = ((start >> 24) & 0xff);

		fis[3] = 0xe0; /* features */

		/* Block (sector) count */
		fis[12] = (now_blocks >> 0) & 0xff;
		fis[13] = (now_blocks >> 8) & 0xff;

		ret = FSataAhciDataIO(instance_p, port, (u8 *)&fis, sizeof(fis),
							buffer, transfer_size, is_write);
		if (ret)
		{
			FSATA_ERROR("scsi_ahci: SCSI  command failure. ret = %#x", ret);
			return FSATA_ERR_OPERATION;
		}

		buffer += transfer_size;
		blocks -= now_blocks;
		start += now_blocks;
	}
	return ret;
}

/**
 * @name: FSataAhciFPDmaDataIO
 * @msg: transfer ahci command fis and data buffer for fpdma command
 * @param {FSataCtrl} *instance_p is a pointer to the FSataCtrl instance
 * @param {u8} port number
 * @param {u8} *fis, command fis buffer
 * @param {int} fis_len, command fis length
 * @param {u8} *buf, data read/write buffer
 * @param {int} buf_len, data length
 * @param {u8} is_write, 0-read, 1-write
 * @return {FError} return FSATA_SUCCESS if successful, return others if failed
 */
static FError FSataAhciFPDmaDataIO(FSataCtrl *instance_p, u8 port, u8 *fis,
			       int fis_len, u8 *buf, int buf_len, u8 is_write)
{
	FT_ASSERTNONVOID(instance_p != NULL);
    FT_ASSERTNONVOID(instance_p->is_ready == FT_COMPONENT_IS_READY);
	FT_ASSERTNONVOID(fis != NULL);

	FSataAhciIoPorts *port_info = &(instance_p->port[port]);

	uintptr base_addr = instance_p->config.base_addr;
	uintptr port_mmio = instance_p->port[port].port_mmio;

	if (port > instance_p->n_ports)
	{
		FSATA_DEBUG("Invalid port number %d", port);
		return FSATA_ERR_INVAILD_PARAMETER;
	}

	u32 port_status = FSATA_READ_REG32(port_mmio, FSATA_PORT_SCR_STAT);
	if ((port_status & 0xf) != 0x03)
	{
		FSATA_DEBUG("No Link on port %d!", port);
		return FSATA_ERR_OPERATION;
	}
	FSATA_DEBUG("dma port_info command table=%#x, fis=%#x, fislen=%d, buf=%#x!", (unsigned char *)port_info->cmd_tbl_base_addr, fis, fis_len, buf);
	
	memcpy((unsigned char *)port_info->cmd_tbl_base_addr, fis, fis_len);

	int sg_count = FSataAhciFillCmdTablePrdt(instance_p, port, buf, buf_len);

	/* command fis length 4 Byte(Dword) aligned */
	u32 prdtl_flags_cfl = (fis_len >> 2) | (sg_count << 16) | (is_write << 6);
	FSATA_DEBUG("dma buf_len %#x, sg_count %#x, fis_len %#x prdtl_flags_cfl %#x!", buf_len, sg_count, fis_len, prdtl_flags_cfl);
	FSataAhciFillCmdList(port_info, prdtl_flags_cfl);
	
	/* set tag bit in SACT register before write CI register */
	FSATA_WRITE_REG32(port_mmio, FSATA_PORT_SCR_ACT, 1);

	FSATA_WRITE_REG32(port_mmio, FSATA_PORT_CMD_ISSUE, 1);

	if (FSataWaitCmdCompleted(port_mmio + FSATA_PORT_CMD_ISSUE, WAIT_MS_DATAIO, 0x1)) 
	{
		FSATA_ERROR("dma timeout exit!");
		return FSATA_ERR_TIMEOUT;
	}

	return FSATA_SUCCESS;
}

/**
 * @name: FSataFPDmaReadWrite
 * @msg: read/write data by fpdma command
 * @param {FSataCtrl} *instance_p is a pointer to the FSataCtrl instance
 * @param {u8} port number
 * @param {u32} start, start block
 * @param {u16} blk_cnt, block number read/write
 * @param {u8} *buf, data read/write buffer
 * @param {u8} is_write, 0-read, 1-write
 * @return {FError} return FSATA_SUCCESS if successful, return others if failed
 */
FError FSataFPDmaReadWrite(FSataCtrl *instance_p, u8 port, u32 start, u16 blk_cnt, u8 *buffer, u8 is_write)
{
	FT_ASSERTNONVOID(instance_p != NULL);
    FT_ASSERTNONVOID(instance_p->is_ready == FT_COMPONENT_IS_READY);
	uintptr base_addr = instance_p->config.base_addr;
	FError ret = FSATA_SUCCESS;
	
	u8 fis[20] = {0};
	/* Preset the FIS */
	memset(fis, 0, sizeof(fis));
	u32 lba = start;
	u16 now_blocks = blk_cnt; /* number of blocks per iteration */

	now_blocks = min((u16)MAX_SATA_BLOCKS_READ_WRITE, blk_cnt);
	u32 transfer_size = FSATA_SECT_SIZE * now_blocks; /* number of bytes per iteration */

	fis[0] = 0x27;		 /* Host to device FIS. */
	fis[1] = (1 << 7);	 /* Command FIS. */
	fis[2] = is_write ? FSATA_CMD_FPDMA_WRITE : FSATA_CMD_FPDMA_READ; /* Command byte (read). */

	fis[3] = /*0x01*/(now_blocks >> 0) & 0xff; /* features */
	fis[11] = (now_blocks >> 8) & 0xff; /* features */

	fis[4] = ((lba >> 0)  & 0xff); /* lba */
	fis[5] = ((lba >> 8)  & 0xff);
	fis[6] = ((lba >> 16) & 0xff);
	fis[7] = (1 << 6); /* device reg: set LBA mode */
	fis[8] = ((lba >> 24) & 0xff);

	/* Block (sector) count */
	fis[12] = 0x00;

	/* control */
	fis[15] = 0x08;

	FCacheDCacheInvalidate();
	ret = FSataAhciFPDmaDataIO(instance_p, port, (u8 *)&fis, sizeof(fis),
						buffer, transfer_size, is_write);
	if (ret)
	{
		FSATA_ERROR("scsi_ahci: SCSI command failure. ret = %#x", ret);
		return FSATA_ERR_OPERATION;
	}

	return ret;
}

/**
 * @name: FSataCfgInitialize
 * @msg: Initialize Sata ctrl
 * @return {*}
 * @param {FSataCtrl} *instance_p
 * @param {FSataConfig} *input_config_p
 */
FError FSataCfgInitialize(FSataCtrl *instance_p, const FSataConfig *input_config_p)
{
    FT_ASSERTZERONUM(instance_p && input_config_p);
    uintptr base_addr = instance_p->config.base_addr;

    instance_p->config = *input_config_p;
    instance_p->is_ready = FT_COMPONENT_IS_READY;

    return FSATA_SUCCESS;
}

/**
 * @name: FSataCfgDeInitialize
 * @msg: DeInitialization function for the device instance
 * @param {FSataCtrl} *instance_p FSata驱动控制数据
 * @return {*}
 */
void FSataCfgDeInitialize(FSataCtrl *pctrl)
{
	FT_ASSERTNONERETURN(pctrl);

	pctrl->is_ready = 0;
	memset(pctrl, 0, sizeof(*pctrl));

	return;
}
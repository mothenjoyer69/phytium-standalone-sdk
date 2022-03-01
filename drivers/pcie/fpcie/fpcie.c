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
 * FilePath: fpcie.c
 * Date: 2022-02-10 14:55:11
 * LastEditTime: 2022-02-18 08:59:28
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

/***************************** Include Files *********************************/
#include "fpcie.h"
#include "fpcie_hw.h"
#include "fpcie_common.h"
#include "parameters.h"
#include "kernel.h"
#include <stdio.h>
#include <string.h>
#include "ft_debug.h"



/***************** Macros (Inline Functions) Definitions *********************/

#define FPCIE_DEBUG_TAG "FPCIE"
#define FPCIE_ERROR(format, ...) FT_DEBUG_PRINT_E(FPCIE_DEBUG_TAG, format, ##__VA_ARGS__)
#define FPCIE_DEBUG_I(format, ...) FT_DEBUG_PRINT_I(FPCIE_DEBUG_TAG, format, ##__VA_ARGS__)
#define FPCIE_DEBUG_W(format, ...) FT_DEBUG_PRINT_W(FPCIE_DEBUG_TAG, format, ##__VA_ARGS__)
#define FPCIE_DEBUG_E(format, ...) FT_DEBUG_PRINT_E(FPCIE_DEBUG_TAG, format, ##__VA_ARGS__)



/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/




struct FPcieNode
{
	s32 bdf;
	u8 parent_bus;
} ;

/************************** Function Prototypes ******************************/
extern int FPcieEpCleanBar(FPcie *instance_p, u32 peu_num, u32 bar_num) ;

static void FPciePrintNode(FPcie *instance_p,s32 bdf)  ;
/**
 * @name: FPcieRegionAlign
 * @msg:  PEU 中地址空间对齐操作
 * @param {FPcieRegion} *res 地址空间对应的指针
 * @param {FPcieSize} size  需要对其的长度
 */
static void FPcieRegionAlign(struct FPcieRegion *res,FPcieSize size)
{
	res->bus_lower = ((res->bus_lower - 1) | (size - 1)) + 1;
}


/**
 * @name: FPcieRegionAllocte
 * @msg:  This function Composes configuration space location
 * @param {FPcieRegion} *res 地址空间对应的指针
 * @param {FPcieSize} size  需要分配的长度
 * @param {FPcieAddr} *bar  存放目标地址的指针
 * @param {int} supports_64bit 是否需要分配64 bit 的地址
 * @return FError
 */
static FError FPcieRegionAllocte(struct FPcieRegion *res,FPcieSize size,FPcieAddr *bar,int supports_64bit)
{
	FPcieAddr addr;
	if (!res) {
		FPCIE_DEBUG_E("No resource\n");
		goto error;
	}

	addr = ((res->bus_lower - 1) | (size - 1)) + 1;

	if (addr - res->bus_start + size > res->size) {
		FPCIE_DEBUG_E("No room in resource");
		FPCIE_DEBUG_E("addr is %p , res->bus_start is %p ,size 0x%x, res->size 0x%x",addr,res->bus_start,size,res->size) ;
		goto error;
	}

	if (UPPER_32_BITS(addr) && (!supports_64bit)) {
		FPCIE_DEBUG_E("Cannot assign 64-bit address to 32-bit-only resource %p \n",addr);
		goto error;
	}

	res->bus_lower = addr + size;

	FPCIE_DEBUG_I("address=0x%llx bus_lower=0x%llx\n", (unsigned long long)addr,
			(unsigned long long)res->bus_lower);

	*bar = addr;
	return FT_SUCCESS;

error:
	*bar = (FPcieAddr)-1;
	return FPCIE_ERR_INVALID_PARAM;
}

static void FPcieShowRegion(const char *name, struct FPcieRegion *region)
{
	FPCIE_DEBUG_I("PCI Autoconfig: Bus %s region: [%llx-%llx],\n"
			"\t\tPhysical Memory [%llx-%llx]", name,
			(unsigned long long)region->bus_start,
			(unsigned long long)(region->bus_start + region->size - 1),
			(unsigned long long)region->phys_start,
			(unsigned long long)(region->phys_start + region->size - 1));
	FPCIE_DEBUG_I("bus_lower is %llx ",(unsigned long long)region->bus_lower) ;
}

/**
 * @name: FPcieRegionConfigInit
 * @msg:  初始化PEU 用于分配的地址空间
 * @param {FPcie} *instance_p is a pointer to the FPcie instance.
 * @param {FPcieRegion} *regs 地址空间对应的指针
 * @param {u32} regs_num 传入regs 结构体的数量
 */
static void FPcieRegionConfigInit(FPcie *instance_p,struct FPcieRegion *regs ,u32 regs_num)
{
	u32 i ;

	for ( i = 0; i < regs_num; i++)
	{
		switch(regs[i].flags)
		{
			case FPCIE_REGION_IO:
				memset(&instance_p->mem_io,0,sizeof(struct FPcieRegion)) ;
				memcpy(&instance_p->mem_io,regs,sizeof(struct FPcieRegion)) ;
				instance_p->mem_io.exist_flg = FPCIE_REGION_EXIST_FLG ;
				instance_p->mem_io.bus_lower = instance_p->mem_io.phys_start;
				FPcieShowRegion("I/O", &instance_p->mem_io);
				break;
			case FPCIE_REGION_MEM:
				memset(&instance_p->mem,0,sizeof(struct FPcieRegion)) ;
				memcpy(&instance_p->mem,regs,sizeof(struct FPcieRegion)) ;
				instance_p->mem.exist_flg = FPCIE_REGION_EXIST_FLG ;
				instance_p->mem.bus_lower = instance_p->mem.phys_start;
				FPcieShowRegion("Memory", &instance_p->mem);
				break;
			case (PCI_REGION_PREFETCH|FPCIE_REGION_MEM):
				memset(&instance_p->mem_prefetch,0,sizeof(struct FPcieRegion)) ;
				memcpy(&instance_p->mem_prefetch,regs,sizeof(struct FPcieRegion)) ;
				instance_p->mem_prefetch.exist_flg = FPCIE_REGION_EXIST_FLG ;
				instance_p->mem_prefetch.bus_lower = instance_p->mem_prefetch.phys_start;
				FPcieShowRegion("Prefetchable Mem", &instance_p->mem_prefetch);
				break;
			default:
				break;
		}
	}
}

/**
 * @name: FPciePreScanSetupBridge
 * @msg:  对于Bridge 设置相关的bus 参数，以及Memory Base , Prefetchable Base , I/O Base  
 * @param {FPcie} *instance_p is a pointer to the FPcie instance.
 * @param {s32} sub_bus 下一级总线
 * @param {FPcieNode} *node_p 
 */
static void FPciePreScanSetupBridge(FPcie *instance_p,s32 sub_bus,struct FPcieNode *node_p)
{
	u16 cmdstat, prefechable_64;
	s32 bdf = 0 ;
	u8 parent_bus = 0;
	u8 memory_base_8bit;
	u16 memory_base_16bit;
	u32 memory_base_32bit;
	bdf = node_p->bdf;
	parent_bus = node_p->parent_bus;

	FPcieEcamReadConfig16bit(instance_p->config.ecam,bdf,FPCIE_COMMAND_REG,&cmdstat) ;
	FPcieEcamReadConfig16bit(instance_p->config.ecam,bdf,FPCIE_PREF_MEMORY_BASE_REG,&prefechable_64) ;
	prefechable_64 &= FPCIE_PREF_RANGE_TYPE_MASK;

	/* Configure bus number registers */
	FPcieEcamWriteConfig8bit(instance_p->config.ecam, bdf, FPCIE_PRIMARY_BUS_REG, parent_bus);
	FPCIE_DEBUG_I("WARNING PCI_PRIMARY_BUS %d \r\n", parent_bus ) ;
	FPcieEcamWriteConfig8bit(instance_p->config.ecam, bdf, FPCIE_SECONDARY_BUS_REG, sub_bus);
	FPCIE_DEBUG_I("WARNING PCI_SECONDARY_BUS %d \r\n", sub_bus ) ;
	FPcieEcamWriteConfig8bit(instance_p->config.ecam, bdf, FPCIE_SUBORDINATE_BUS_REG, 0xff);

	if(instance_p->mem.exist_flg & FPCIE_REGION_EXIST_FLG)
	{

		/* Round memory allocator to 1MB boundary */
		FPcieRegionAlign(&instance_p->mem,0x100000) ;
		/*
		 * Set up memory and I/O filter limits, assume 32-bit
		 * I/O space
		 */
		memory_base_16bit = (u16)((instance_p->mem.bus_lower & 0xfff00000) >> 16) ;

		FPcieEcamWriteConfig16bit(instance_p->config.ecam, bdf, FPCIE_MEMORY_BASE_REG, memory_base_16bit);
	}

	if(instance_p->mem_prefetch.exist_flg & FPCIE_REGION_EXIST_FLG)
	{
		/* Round memory allocator to 1MB boundary */
		FPcieRegionAlign(&instance_p->mem_prefetch,0x100000) ;
		/*
		 * Set up memory and I/O filter limits, assume 32-bit
		 * I/O space
		 */
		memory_base_16bit = (u16)((instance_p->mem_prefetch.bus_lower & 0xfff00000) >> 16);
		FPcieEcamWriteConfig16bit(instance_p->config.ecam, bdf, FPCIE_PREF_MEMORY_BASE_REG, memory_base_16bit);
		if(prefechable_64 == FPCIE_PREF_RANGE_TYPE_64)
		{
#if defined(__aarch64__)
			memory_base_32bit = (u32)((instance_p->mem_prefetch.bus_lower) >> 32)  ;
			FPcieEcamWriteConfig32bit(instance_p->config.ecam, bdf, FPCIE_PREF_BASE_UPPER32_REG, memory_base_32bit);
#else
			FPcieEcamWriteConfig32bit(instance_p->config.ecam, bdf, FPCIE_PREF_BASE_UPPER32_REG, 0);
#endif
		}
		cmdstat |= FPCIE_COMMAND_MEMORY;
	}else
	{
		FPcieEcamWriteConfig16bit(instance_p->config.ecam, bdf, FPCIE_PREF_MEMORY_BASE_REG, 0x1000 );
		FPcieEcamWriteConfig16bit(instance_p->config.ecam, bdf, FPCIE_PREF_MEMORY_LIMIT_REG, 0 );
		if(prefechable_64 == FPCIE_PREF_RANGE_TYPE_64)
		{
			FPcieEcamWriteConfig16bit(instance_p->config.ecam, bdf, FPCIE_PREF_BASE_UPPER32_REG,0);
			FPcieEcamWriteConfig32bit(instance_p->config.ecam, bdf, FPCIE_PREF_LIMIT_UPPER32_REG,0);
		}
	}

	if(instance_p->mem_io.exist_flg & FPCIE_REGION_EXIST_FLG)
	{
		/* Round memory allocator to 4KB boundary */
		FPcieRegionAlign(&instance_p->mem_io,0x1000) ;
		memory_base_8bit = (u8)((instance_p->mem_io.bus_lower & 0x0000f000) >> 8) ;
		FPcieEcamWriteConfig8bit(instance_p->config.ecam, bdf, FPCIE_IO_BASE_REG,memory_base_8bit);


		memory_base_16bit = (u16)((instance_p->mem_io.bus_lower & 0xffff0000) >> 16) ;
		FPcieEcamWriteConfig16bit(instance_p->config.ecam, bdf, FPCIE_IO_BASE_UPPER16_REG,memory_base_16bit);

		cmdstat |= FPCIE_COMMAND_IO;
	}
	FPcieEcamWriteConfig16bit(instance_p->config.ecam, bdf, FPCIE_COMMAND_REG, cmdstat|FPCIE_COMMAND_MASTER);
}

/**
 * @name: FPciePostScanSetupBridge
 * @msg:  对于Bridge 设置相关的bus 参数，以及Memory Limit , Prefetchable Limit , I/O Limit 
 * @param {FPcie} *instance_p is a pointer to the FPcie instance.
 * @param {s32} sub_bus 下一级总线
 * @param {FPcieNode} *node_p
 */
static void FPciePostScanSetupBridge(FPcie *instance_p,u8 sub_bus,struct FPcieNode *node_p)
{

	u16 prefechable_64;
	u16 pref_base;
	u8 memory_limit_8 ;
	u16 memory_limit_16 ;
	u32 memory_limit_32 ;
	u32 pref_base_up32;
	u64 limit;
	s32 bdf ;

	bdf = node_p->bdf ;

	FPCIE_DEBUG_I("start %s \r\n", __FUNCTION__) ;
	FPcieEcamWriteConfig8bit(instance_p->config.ecam, bdf, FPCIE_SUBORDINATE_BUS_REG,sub_bus);

	if(instance_p->mem.exist_flg & FPCIE_REGION_EXIST_FLG)
	{
		/* Round memory allocator to 1MB boundary */
		FPcieRegionAlign(&instance_p->mem,0x100000) ;
		/*
		 * Set up memory and I/O filter limits, assume 32-bit
		 * I/O space
		 */
		memory_limit_16 = (u16)((instance_p->mem.bus_lower -1 ) >> 16);
		FPcieEcamWriteConfig16bit(instance_p->config.ecam, bdf, FPCIE_MEMORY_LIMIT_REG, memory_limit_16);
	}

	if(instance_p->mem_prefetch.exist_flg & FPCIE_REGION_EXIST_FLG)
	{
		FPcieEcamReadConfig16bit(instance_p->config.ecam,bdf,FPCIE_PREF_MEMORY_BASE_REG,&prefechable_64) ;
		prefechable_64 &= FPCIE_PREF_RANGE_TYPE_MASK;

		FPcieEcamReadConfig16bit(instance_p->config.ecam,bdf,FPCIE_PREF_MEMORY_BASE_REG,&pref_base) ;
		FPcieEcamReadConfig32bit(instance_p->config.ecam,bdf,FPCIE_PREF_BASE_UPPER32_REG,&pref_base_up32) ;

		limit = ((u64)pref_base_up32 << 32) | ((u64)pref_base << 16) ;
		if(instance_p->mem_prefetch.bus_lower <= limit)
		{
			instance_p->mem_prefetch.bus_lower += 0x100000;
		}

		FPcieRegionAlign(&instance_p->mem_prefetch,0x100000) ;
		memory_limit_16 = (u16)((instance_p->mem_prefetch.bus_lower -1) >> 16 );
		FPcieEcamWriteConfig16bit(instance_p->config.ecam, bdf, FPCIE_PREF_MEMORY_LIMIT_REG, memory_limit_16);
		if(prefechable_64 == FPCIE_PREF_RANGE_TYPE_64)
		{
#if defined(__aarch64__)
			memory_limit_32 = (u32)((instance_p->mem_prefetch.bus_lower - 1) >> 32) ;
			FPcieEcamWriteConfig32bit(instance_p->config.ecam, bdf, FPCIE_PREF_LIMIT_UPPER32_REG,memory_limit_32);
#else
			FPcieEcamWriteConfig32bit(instance_p->config.ecam, bdf, FPCIE_PREF_LIMIT_UPPER32_REG, 0);
#endif

		}
	}

	if(instance_p->mem_io.exist_flg & FPCIE_REGION_EXIST_FLG)
	{
		/* Round memory allocator to 4KB boundary */
		FPcieRegionAlign(&instance_p->mem_io,0x1000) ;
		memory_limit_8 = (u8)((instance_p->mem_io.bus_lower & 0x0000f000) >> 8);
		FPcieEcamWriteConfig8bit(instance_p->config.ecam, bdf, FPCIE_IO_LIMIT_REG,(instance_p->mem_io.bus_lower & 0x0000f000) >> 8);
		memory_limit_16 = (u16)((instance_p->mem_io.bus_lower & 0xffff0000) >> 16);
		FPcieEcamWriteConfig16bit(instance_p->config.ecam, bdf, FPCIE_IO_LIMIT_UPPER16_REG,(instance_p->mem_io.bus_lower & 0xffff0000) >> 16);
	}
	FPCIE_DEBUG_I("end %s \r\n", __FUNCTION__) ;
} 




/**
 * @name: FPcieProbeBus
 * @msg:  探测总线
 * @param {FPcie} *instance_p is a pointer to the FPcie instance.
 * @param {FPcieNode} *node_p 
 * @return FError
 */
static FError FPcieProbeBus(FPcie *instance_p,struct FPcieNode *node_p)
{
	int sub_bus;
	FError ret;

	FPCIE_DEBUG_I("%s ", __func__);
	sub_bus = instance_p->bus_max + 1 ;
	FPCIE_DEBUG_I("%s: bus = %d\n", __func__, sub_bus);
	FPciePreScanSetupBridge(instance_p,sub_bus,node_p) ;
	instance_p->bus_max += 1;
	ret = FPcieFetchDeviceInBus(instance_p,sub_bus);
	if(ret)
	{
		FPCIE_DEBUG_E("%s: Cannot probe bus : %d\n", __func__, ret) ;
		return ret;
	}
	sub_bus = instance_p->bus_max ;

	FPciePostScanSetupBridge(instance_p,sub_bus,node_p) ;


	return FT_SUCCESS ;
}

/**
 * @name: FPcieSetupDevice
 * @msg:  用于配置对应设备上面的config寄存器中的bar 空间参数 与 扩展空间的参数
 * @param {FPcie} *instance_p is a pointer to the FPcie instance.
 * @param {s32} bars_num 需要配置bar的数量
 * @param {int} enum_only 是否只进行枚举不进行分配
 */
static void FPcieSetupDevice(FPcie *instance_p,s32 bars_num,struct FPcieNode *node_p,int enum_only)
{
	u16 class = 0;
	s32 bdf = 0 ;
	u16 cmdstat = 0;
	u16 vendor = 0; 
	FPcieSize bar_size;
	u32 bar_response;
	u8 header_type;
	int rom_addr;
	int bar, bar_nr = 0;
	int found_mem64 = 0;
	FPcieAddr bar_value = 0 ;
	struct FPcieRegion *bar_res = NULL;

	bdf = node_p->bdf ;
	FPcieEcamReadConfig16bit(instance_p->config.ecam,bdf,FPCIE_COMMAND_REG,&cmdstat) ;
	FPcieEcamReadConfig16bit(instance_p->config.ecam,bdf,FPCIE_VENDOR_REG,&vendor) ;
	cmdstat = (cmdstat& ~(FPCIE_COMMAND_IO | FPCIE_COMMAND_MEMORY)) | FPCIE_COMMAND_MASTER ; 


	for(bar = FPCIE_BASE_ADDRESS_0 ;
			bar < FPCIE_BASE_ADDRESS_0 + (bars_num * 4) ; bar += 4)
	{
		if(enum_only == 0)
		{ /* 向整个BAR都写1,进行初始化 */
			FPcieEcamWriteConfig32bit(instance_p->config.ecam,bdf,bar,0xffffffff) ;
		}

		/* 读取BAR的值 */
		FPcieEcamReadConfig32bit(instance_p->config.ecam,bdf,bar,&bar_response) ;
		FPCIE_DEBUG_I("bar num %d ,bar_response is %x \r\n",(bar - FPCIE_BASE_ADDRESS_0)/4,bar_response) ;

		/* If BAR is not implemented go to the next BAR */
		if(bar_response == 0)
		{
			continue ;
		}

		found_mem64 = 0 ;

		if(bar_response & FPCIE_BASE_ADDRESS_SPACE) /*Check the BAR type is I/O */
		{
			bar_size = ((~(bar_response & FPCIE_BASE_ADDRESS_IO_MASK)) &0XFFFF) + 1 ;

			if(enum_only == 0)
			{
				bar_res = &instance_p->mem_io;
			}
			FPCIE_DEBUG_I("PCI Autoconfig: BAR %d, I/O, size=0x%llx, ",
					bar_nr, (unsigned long long)bar_size);
		}
		else /* Check the BAR type is memory  */
		{
			if((bar_response & FPCIE_BASE_ADDRESS_MEM_TYPE_MASK) == FPCIE_BASE_ADDRESS_MEM_TYPE_64)
			{
				u32 bar_response_upper;
				u64 bar64;
				if(enum_only == 0)
				{    /* 向整个BAR都写1,进行初始化 */
					FPcieEcamWriteConfig32bit(instance_p->config.ecam,bdf,bar + 4,0xffffffff) ;
				}

				/* 读取BAR的值 */
				FPcieEcamReadConfig32bit(instance_p->config.ecam, bdf, bar + 4, &bar_response_upper) ;

				bar64 = (((u64)bar_response_upper<< 32) |  bar_response & 0xFFFFFFFF) ; 
				bar_size = ~(bar64 & FPCIE_BASE_ADDRESS_MEM_MASK) + 1;
				if (enum_only == 0)
				{
					found_mem64 = 1;
				}
			}
			else
			{
				bar_size = (u32)(~(bar_response & FPCIE_BASE_ADDRESS_MEM_MASK) + 1);
			}

			if(enum_only == 0)
			{
				if((instance_p->mem_prefetch.exist_flg & FPCIE_REGION_EXIST_FLG) && (bar_response & FPCIE_BASE_ADDRESS_MEM_PREFETCH))
				{
					if(vendor == 0x126f)
					{
						bar_res = &instance_p->mem;
					}
					else
					{
						bar_res = &instance_p->mem_prefetch;
					}
				}
				else
				{
					bar_res = &instance_p->mem;
				}
			}

			FPCIE_DEBUG_I("PCI Autoconfig: BAR %d, %s, size=0x%llx, ",
					bar_nr, (bar_res == &instance_p->mem_prefetch) ? "Prf" : "Mem",
					(unsigned long long)bar_size);

		}

		if((enum_only == 0) && FPcieRegionAllocte(bar_res,bar_size,&bar_value,found_mem64) == FT_SUCCESS)
		{
			/* Write it out and update our limit */
			FPcieEcamWriteConfig32bit(instance_p->config.ecam, bdf, bar, (u32)bar_value) ;
			if(found_mem64)
			{
				bar += 4 ;
#if defined(__aarch64__)
				FPcieEcamWriteConfig32bit(instance_p->config.ecam, bdf, bar, (u32)(bar_value>>32)) ;
#else
				FPcieEcamWriteConfig32bit(instance_p->config.ecam, bdf, bar, 0x0) ;
#endif
			}
		}

		cmdstat |= (bar_response & FPCIE_BASE_ADDRESS_SPACE) ?
			FPCIE_COMMAND_IO : FPCIE_COMMAND_MEMORY;

		FPCIE_DEBUG_I("bar_value is %p \r\n",bar_value) ;
		bar_nr++;
	}

	if(enum_only == 0)
	{
		/* Configure the expansion ROM address */
		FPcieEcamReadConfig8bit(instance_p->config.ecam,bdf,FPCIE_HEADER_TYPE_REG,&header_type) ; 
		header_type &= 0x7f;
		if (header_type != FPCIE_HEADER_TYPE_CARDBUS) 
		{
			rom_addr = (header_type == FPCIE_HEADER_TYPE_NORMAL) ?
				FPCIE_ROM_ADDRESS : FPCIE_ROM_ADDRESS1;

			FPcieEcamWriteConfig32bit(instance_p->config.ecam, bdf, rom_addr, 0xfffffffe) ;
			FPcieEcamReadConfig32bit(instance_p->config.ecam, bdf, rom_addr, &bar_response) ;

			if(bar_response)
			{
				bar_size = -(bar_response & ~1);
				FPCIE_DEBUG_I("PCI Autoconfig: ROM, size=%#x, ",
						(unsigned int)bar_size);
				FPCIE_DEBUG_I("Configure the expansion ROM address  \r\n") ;
				if(FPcieRegionAllocte(&instance_p->mem,bar_size,&bar_value,0) == FT_SUCCESS )
				{
					bar_value |= 1; /*  */
					FPcieEcamWriteConfig32bit(instance_p->config.ecam, bdf, (u32)(rom_addr&0xFFFFFFFF), 0xfffffffe) ;
				}
				cmdstat |= FPCIE_COMMAND_MEMORY;
				FPCIE_DEBUG_I("\n");
			}
		}
	}

	FPcieEcamReadConfig16bit(instance_p->config.ecam,bdf,PCI_CLASS_DEVICE_REG,&class) ;
	if(class == FPCIE_CLASS_DISPLAY_VGA)
	{
		cmdstat |= FPCIE_COMMAND_IO;
	}

	FPcieEcamWriteConfig16bit(instance_p->config.ecam , bdf, FPCIE_COMMAND_REG, cmdstat) ;
	FPcieEcamWriteConfig8bit(instance_p->config.ecam , bdf, FPCIE_CACHE_LINE_SIZE_REG, 8) ;
	FPcieEcamWriteConfig8bit(instance_p->config.ecam , bdf, FPCIE_LATENCY_TIMER_REG, 0x80) ;
} 

/**
 * @name: FPcieConfigDevices
 * @msg:  设置配置空间中的参数
 * @param {FPcie} *instance_p is a pointer to the FPcie instance.
 * @param {FPcieNode} *node_p 需要配置的节点
 * @param {int} enum_only 是否只进行枚举不进行分配
 * @return FError 
 */
static FError FPcieConfigDevices(FPcie *instance_p,struct FPcieNode *node_p,int enum_only)
{
	s32 bdf = 0 ;
	u16 class = 0;
	FError ret =  FT_SUCCESS;

	bdf = node_p->bdf ;
	FPcieEcamReadConfig16bit(instance_p->config.ecam,bdf,FPCIE_CLASS_DEVICE_REG,&class) ;
	switch(class)
	{
		case 0x0604: /* P2P Bridge */
			FPCIE_DEBUG_I("PCI Autoconfig: Found P2P bridge, device %d\n",FPCIE_DEV(bdf));
			FPcieSetupDevice(instance_p, 2, node_p, enum_only);
			ret = FPcieProbeBus(instance_p,node_p);
            FPciePrintNode(instance_p,bdf) ;
			break;
		default:
			FPcieSetupDevice(instance_p, 6, node_p, enum_only);
            FPciePrintNode(instance_p,bdf) ;
			break;
	}

	return ret ;
}


/**
 * @name: FPcieFetchDeviceInBus
 * @msg:  This function discovers the system topology and assigns bus
 * numbers and system resources.
 * @param {FPcie} *instance_p is a pointer to the FPcie instance.
 * @param {u32} bus_num to scans for connected bridges/endpoints on it.
 * @return FError
 */
FError FPcieFetchDeviceInBus(FPcie *instance_p, u32 bus_num)
{
	u16 vendor, device,class;
	u8 header_type;
	s32 bdf, end, bdf_parent;
	s32 found_multi;
	FError ret;
	struct FPcieNode node = {
		.bdf = 0 ,
		.parent_bus =  bus_num
	};

	FT_ASSERTNONVOID(instance_p != NULL);
	FT_ASSERTNONVOID(instance_p->is_ready == FT_COMPONENT_IS_READY);

	found_multi = 0;

	end = FPCIE_BDF(bus_num, FT_PCIE_CFG_MAX_NUM_OF_DEV - 1,
			FT_PCIE_CFG_MAX_NUM_OF_FUN - 1); /*  该条总线上最多function的数量 */
	FPCIE_DEBUG_I("end is %x \r\n",end) ;
	FPCIE_DEBUG_I("step is %x \r\n",FPCIE_BDF(0,0,1)) ;

	for (bdf = FPCIE_BDF(bus_num,0,0); bdf <= end; bdf += FPCIE_BDF(0,0,1))
	{
		bdf_parent = FPCIE_BDF(FPCIE_BUS(bdf), 0, 0); /* bus ， dev = 0 ,fun = 0 */

		if(instance_p->config.need_skip)
		{
			if(FPcieSkipDevice(instance_p->config.ecam,bdf_parent) == FPCIE_NEED_SKIP)
			{
				continue; 
			}
		}


		if(!(FPCIE_FUNC(bdf))) /* fun 为0 ，重置 found_multi*/
		{
			found_multi = 0;      
		}

		if(FPCIE_FUNC(bdf) && found_multi==0 ) /* fun 不为0 ，且未发现发现多个 */
		{
			continue ;
		}

		FPcieEcamReadConfig16bit(instance_p->config.ecam,bdf,FPCIE_CFG_ID_REG,&vendor) ;

		if(vendor == 0xffff ||vendor == 0x0000)
		{
			continue ;
		}

		FPcieEcamReadConfig8bit(instance_p->config.ecam,bdf,FPCIE_HEADER_TYPE_REG,&header_type) ;
		if(!(FPCIE_FUNC(bdf)))
		{
			found_multi = header_type & 0x80 ; /* 检查是否具多设备需要枚举 */
		}

		FPCIE_DEBUG_I("%s: bus %d: found device %x, function %d\n", __func__,
				bus_num, FPCIE_DEV(bdf), FPCIE_FUNC(bdf));

		FPcieEcamReadConfig16bit(instance_p->config.ecam,bdf,FPCIE_DEVICE_ID_REG,&device) ;
		FPcieEcamReadConfig16bit(instance_p->config.ecam,bdf,FPCIE_CLASS_REVISION,&class) ;

		FPCIE_DEBUG_I("%s: Searching for driver: vendor=%.4x, device=%.4x , class=%.4x\n", __func__,
				vendor, device, class);

		node.bdf = bdf;
		node.parent_bus = bus_num;
		FPcieConfigDevices(instance_p,&node,0) ;
	}

	return FT_SUCCESS;
}




/**
 * @name:  FPcieGetBusDeviceBarInfo
 * @msg:   Obtain the corresponding function ID, device ID and bar space according to Vendor ID and device ID  
 * @param: {FPcie *} instance_p is a pointer to the FPcie instance.
 * @param: {u32} bus is bus number
 * @param: {u32} vendor_id is Vendor ID
 * @param: {u32} device_id is Device ID
 * @param: {u32} bar_num is Base Address Register number
 * @param: {u32 *} device_p is a pointer to get device number
 * @param: {u32 *} function_p is a pointer to get function number
 * @param: {u32 *} bar_addr_p is a pointer to get Base Address Register value
 * @return FError
 */
FError FPcieGetBusDeviceBarInfo(FPcie *instance_p,u32 bus,u32 vendor_id,u32 device_id,
		u32 bar_num ,
		u32 *device_p,
		u32 *function_p,
		uintptr *bar_addr_p)
{
	u16 vendor, device,class;
	u8 header_type;
	s32 bdf, end, bdf_parent;
	s32 found_multi;
	FError ret;
	u32 bar_response = 0,bar_response_1 = 0;

	FT_ASSERTNONVOID(instance_p != NULL);
	FT_ASSERTNONVOID(instance_p->is_ready == FT_COMPONENT_IS_READY);
	FT_ASSERTNONVOID((device_p!= NULL) && (function_p !=NULL) && (bar_addr_p != NULL)) ;


	found_multi = 0;

	end = FPCIE_BDF(bus, FT_PCIE_CFG_MAX_NUM_OF_DEV - 1,
			FT_PCIE_CFG_MAX_NUM_OF_FUN - 1); /*  该条总线上最多function的数量 */

	for (bdf = FPCIE_BDF(bus,0,0); bdf <= end; bdf += FPCIE_BDF(0,0,1))
	{

		bdf_parent = FPCIE_BDF(FPCIE_BUS(bdf), 0, 0); /* bus ， dev = 0 ,fun = 0 */


		if(instance_p->config.need_skip)
		{
			if(FPcieSkipDevice(instance_p->config.ecam,bdf_parent) == FPCIE_NEED_SKIP)
			{
				continue; 
			}
		}


		if(!(FPCIE_FUNC(bdf))) /* fun 为0 ，重置 found_multi*/
		{
			found_multi = 0;      
		}

		if(FPCIE_FUNC(bdf) && found_multi==0 ) /* fun 不为0 ，且未发现发现多个 */
		{
			continue ;
		}
		FPcieEcamReadConfig16bit(instance_p->config.ecam,bdf,FPCIE_CFG_ID_REG,&vendor) ;


		if(vendor == 0xffff ||vendor == 0x0000)
		{
			continue ;
		}

		FPcieEcamReadConfig16bit(instance_p->config.ecam,bdf,FPCIE_DEVICE_ID_REG,&device) ;
		FPcieEcamReadConfig16bit(instance_p->config.ecam,bdf,FPCIE_CLASS_REVISION,&class) ;

		if((vendor_id == vendor) && (device_id == device))
		{
			FPcieEcamReadConfig8bit(instance_p->config.ecam,bdf,FPCIE_HEADER_TYPE_REG,&header_type) ;
			FPCIE_DEBUG_I("header_type is %x \r\n",header_type) ;
			if((header_type&0x7f) != FPCIE_CFG_HEADER_O_TYPE)
			{
				if(bar_num > 3)
				{
					FPCIE_DEBUG_E("The bar parameter is larger than the IO range \r\n") ;
					return FPCIE_NOT_FOUND ;
				}
			}

			/* 读取出内存 */
			/* 检查内存类型,如果是32位，直接读取。 如果是64位，判断 */
			FPcieEcamReadConfig32bit(instance_p->config.ecam,bdf,FPCIE_BASE_ADDRESS_0 + (bar_num&~(1))* 4,&bar_response) ; /* 读取BAR的值 */

			if(bar_response == 0 && (bar_response == (bar_num&~(1))))
			{
                return FPCIE_NOT_FOUND ;
			}

			if((bar_response &0x6ULL) == 0) /* 32-bit decodeing */
			{
				FPcieEcamReadConfig32bit(instance_p->config.ecam,bdf,FPCIE_BASE_ADDRESS_0 + bar_num * 4,&bar_response) ;
				bar_response &= ~0xf ;

				*device_p = FPCIE_DEV(bdf) ;
				*function_p = FPCIE_FUNC(bdf) ;
				*bar_addr_p = (uintptr_t)( (bar_response&0xffffffffU) + ((u64)bar_response_1<<32));

				return FT_SUCCESS;
			}
			else if((bar_response &0x6) == 0x4) /* 64-bit decodeing */
			{   
				bar_num = (bar_num & ~(1));
				bar_response = 0 ;
				FPcieEcamReadConfig32bit(instance_p->config.ecam,bdf,FPCIE_BASE_ADDRESS_0 + bar_num * 4,&bar_response) ;
				bar_response &= ~0xf ;
				FPcieEcamReadConfig32bit(instance_p->config.ecam,bdf,FPCIE_BASE_ADDRESS_0 + ((bar_num + 1) * 4),&bar_response_1) ;


				*device_p = FPCIE_DEV(bdf) ;
				*function_p = FPCIE_FUNC(bdf) ;
				*bar_addr_p = (uintptr_t)( (bar_response&0xffffffffU) + ((u64)bar_response_1<<32));

				return FT_SUCCESS;
			}
			else /* IO request */
			{
				return FPCIE_NOT_FOUND ;
			}
		}   
	}
} 


/**
 * @name: FPcieFindDeviceNum
 * @msg:  Obtain how many vendor and device features exist on PCIE  
 * @param {FPcie} *instance_p is a pointer to the FPcie instance.
 * @param {u32} bus_num  is bus number that you want to scan
 * @param {u32} vendor_id is Vendor ID
 * @param {u32} device_id is Device ID
 * @return {*} The number of devices that exist
 */
u32  FPcieFindDeviceNum(FPcie *instance_p, u32 bus_num,u32 vendor_id,u32 device_id)
{
	u16 vendor, device,class;
	u32 bus;
	s32 bdf, end, bdf_parent;
	s32 found_multi;
	FError ret;
	u32 device_num = 0;

	FT_ASSERTNONVOID(instance_p != NULL);
	FT_ASSERTNONVOID(instance_p->is_ready == FT_COMPONENT_IS_READY);

	found_multi = 0;

	for(bus = bus_num;bus <FT_PCIE_CFG_MAX_NUM_OF_BUS ;bus ++)
	{
		end = FPCIE_BDF(bus, FT_PCIE_CFG_MAX_NUM_OF_DEV - 1,
				FT_PCIE_CFG_MAX_NUM_OF_FUN - 1); /*  该条总线上最多function的数量 */

		for (bdf = FPCIE_BDF(bus,0,0); bdf <= end; bdf += FPCIE_BDF(0,0,1))
		{

			bdf_parent = FPCIE_BDF(FPCIE_BUS(bdf), 0, 0); /* bus ， dev = 0 ,fun = 0 */


			if(instance_p->config.need_skip)
			{
				if(FPcieSkipDevice(instance_p->config.ecam,bdf_parent) == FPCIE_NEED_SKIP)
				{
					continue; 
				}
			}

			if(!(FPCIE_FUNC(bdf))) /* fun 为0 ，重置 found_multi*/
			{
				found_multi = 0;      
			}

			if(FPCIE_FUNC(bdf) && found_multi==0 ) /* fun 不为0 ，且未发现发现多个 */
			{
				continue ;
			}

			FPcieEcamReadConfig16bit(instance_p->config.ecam,bdf,FPCIE_CFG_ID_REG,&vendor) ;


			if(vendor == 0xffff ||vendor == 0x0000)
			{
				continue ;
			}

			FPcieEcamReadConfig16bit(instance_p->config.ecam,bdf,FPCIE_DEVICE_ID_REG,&device) ;
			FPcieEcamReadConfig16bit(instance_p->config.ecam,bdf,FPCIE_CLASS_REVISION,&class) ;

			FPCIE_DEBUG_I("%s: Searching for driver: bus %d,dev %d,function %d,vendor=%.4x, device=%.4x , class=%.4x\n", __func__,
					bus,FPCIE_DEV(bdf),FPCIE_FUNC(bdf),vendor, device, class);

			if((vendor_id == vendor) && (device_id == device))
			{
				device_num ++ ;
			}

		}
	}

	return device_num;

}



/**
 * @name: FPcieCfgInitialize
 * @msg: This function initializes the config space and PCIe bridge.
 * @param {FPcie} *instance_p is a pointer to the FPcie instance.
 * @param {FPcieConfig} *config_p pointer to FPcieConfig instrance Pointer.
 * @return FError
 */
FError FPcieCfgInitialize(FPcie *instance_p, FPcieConfig *config_p)
{
	fsize_t i;
	struct FPcieRegion mem_region = {0} ;
	struct FPcieRegion prefetch_region = {0} ;
	struct FPcieRegion io_region = {0} ;

	/* Assert arguments */
	FT_ASSERTNONVOID(instance_p != NULL);
	FT_ASSERTNONVOID(config_p != NULL);

	/* Clear instance memory and make copy of configuration */
	memset(instance_p, 0, sizeof(FPcie));
	memcpy(&instance_p->config, config_p, sizeof(FPcieConfig));

	/* 为枚举过程中，涉及的配置空间提供地址划分 */
	/* mem32 地址 */
	mem_region.phys_start = instance_p->config.npmem_base_addr ;
	mem_region.bus_start = instance_p->config.npmem_base_addr ;
	mem_region.size = instance_p->config.npmem_size ;
	mem_region.flags = FPCIE_REGION_MEM ;

	/* mem64 地址 */
	prefetch_region.phys_start = instance_p->config.pmem_base_addr ;
	prefetch_region.bus_start = instance_p->config.pmem_base_addr ;
	prefetch_region.size  = instance_p->config.pmem_size ;
	prefetch_region.flags = (PCI_REGION_PREFETCH|FPCIE_REGION_MEM);

	/* memio 地址 */
	io_region.phys_start = instance_p->config.io_base_addr ;
	io_region.bus_start = instance_p->config.io_base_addr ;
	io_region.size  = instance_p->config.io_size ;
	io_region.flags = FPCIE_REGION_IO;

	FPcieRegionConfigInit(instance_p,&mem_region,1) ;
#if defined(__aarch64__)
	FPcieRegionConfigInit(instance_p,&prefetch_region,1) ;
#endif
	FPcieRegionConfigInit(instance_p,&io_region,1) ;

	instance_p->is_ready = FT_COMPONENT_IS_READY;

	/* 关闭当前所有misc 中断  */
	FPcieMiscIrqDisable(instance_p, FPCIE_PEU0_C0);
	FPcieMiscIrqDisable(instance_p, FPCIE_PEU0_C1);
	FPcieMiscIrqDisable(instance_p, FPCIE_PEU0_C2);
	FPcieMiscIrqDisable(instance_p, FPCIE_PEU1_C0);
	FPcieMiscIrqDisable(instance_p, FPCIE_PEU1_C1);
	FPcieMiscIrqDisable(instance_p, FPCIE_PEU1_C2);

	/* 清空ep模式下所有配置地址 */
	for (i = 0; i <= FPCIE_PEU1_C2; i++)
	{
		/* code */
		FPcieEpCleanBar(instance_p, i, FPCIE_BAR_0);
		FPcieEpCleanBar(instance_p, i, FPCIE_BAR_1);
		FPcieEpCleanBar(instance_p, i, FPCIE_BAR_2);
		FPcieEpCleanBar(instance_p, i, FPCIE_BAR_3);
		FPcieEpCleanBar(instance_p, i, FPCIE_BAR_4);
		FPcieEpCleanBar(instance_p, i, FPCIE_BAR_5);
	}

	return (FT_SUCCESS);
}



/**
 * @name: FPcieSearchFunByClass
 * @msg:  Get function information from class code
 * @param {FPcie} *instance_p is a pointer to the FPcie instance.
 * @param {u32} class_code
 * @param {FPcieSearchFunNode} *node_p is a pointer to the specific function information
 * @param {u32} node_num node_p Number of buffers
 * @return {*} The actual number of nodes in the output
 */
u32 FPcieSearchFunByClass(FPcie *instance_p,u32 class_code,FPcieSearchFunNode *node_p ,u32 node_num)
{
    u16 vendor, device;
    u8 header_type;
	s32 bdf, end, bdf_parent;
    u32 bus = 0;
	s32 found_multi;
	FError ret;
    u32 bar_response = 0,bar_response_1 = 0,class;
    u32 node_index = 0;
    FT_ASSERTNONVOID(instance_p != NULL);
    FT_ASSERTNONVOID(instance_p->is_ready == FT_COMPONENT_IS_READY);
    FT_ASSERTNONVOID(node_p != NULL);

    found_multi = 0;

    end = FPCIE_BDF(255, FT_PCIE_CFG_MAX_NUM_OF_DEV - 1,
    FT_PCIE_CFG_MAX_NUM_OF_FUN - 1); /*  该条总线上最多function的数量 */

    for (bdf = FPCIE_BDF(bus,0,0); bdf <= end; bdf += FPCIE_BDF(0,0,1))
    {

        bdf_parent = FPCIE_BDF(FPCIE_BUS(bdf), 0, 0); /* bus ， dev = 0 ,fun = 0 */
        
        if(FPcieSkipDevice(instance_p->config.ecam,bdf_parent) == FPCIE_NEED_SKIP)
        {
            continue; 
        }

        if(!(FPCIE_FUNC(bdf))) /* fun 为0 ，重置 found_multi*/
        {
            found_multi = 0;      
        }
        
        if(FPCIE_FUNC(bdf) && found_multi==0 ) /* fun 不为0 ，且未发现发现多个 */
        {
            continue;
        }
        FPcieEcamReadConfig16bit(instance_p->config.ecam,bdf,FPCIE_CFG_ID_REG,&vendor) ;


        if(vendor == 0xffff ||vendor == 0x0000)
        {
            continue ;
        }

        FPcieEcamReadConfig16bit(instance_p->config.ecam,bdf,FPCIE_DEVICE_ID_REG,&device) ;
        FPcieEcamReadConfig32bit(instance_p->config.ecam,bdf,0x8,&class) ;
        class = (class) >> 8 ;

 
        if(class == class_code)
        {
            FPCIE_DEBUG_I("%s: Searching for driver: bus %d,dev %d,function %d,vendor=%.4x, device=%.4x , class=%.4x\n", __func__,
            bus,FPCIE_DEV(bdf),FPCIE_FUNC(bdf),vendor, device, class);

            if(node_index < node_num){
                node_p[node_index].vender_id = vendor;
                node_p[node_index].device_id = device ;
                node_p[node_index].bus_num  = FPCIE_BUS(bdf) ;
                node_p[node_index].dev_num  = FPCIE_DEV(bdf) ;
                node_p[node_index].fun_num  = FPCIE_FUNC(bdf) ;
                node_p[node_index].class_code  = class_code ;
                node_index++;
            }
            else
            {
                return node_index; 
            }
        }
    }

    return node_index;
}



static void FPciePrintNode(FPcie *instance_p,s32 bdf)
{
	FError ret;
	u16 vendor,device,class ;
	u8 head_type,primary_bus,secondary_bus,subordinate_bus;
    u32 max_bar_num = 6;
    u32 bar_response = 0,bar_response_1 = 0;
	u32 bar = 0 ;
    FPCIE_DEBUG_I("****************************************************************** \r\n");

	FPCIE_DEBUG_I("bus %d: found device %x, function %d ",
			FPCIE_BUS(bdf), FPCIE_DEV(bdf), FPCIE_FUNC(bdf));

	/* step 1 read current  vendor id ,device id */
	FPcieEcamReadConfig16bit(instance_p->config.ecam,bdf,FPCIE_CFG_ID_REG,&vendor) ;
	FPcieEcamReadConfig16bit(instance_p->config.ecam,bdf,FPCIE_DEVICE_ID_REG,&device) ;
	FPCIE_DEBUG_I("Vid %x , dev %x ",vendor,device) ;

	
	/* step 2 check type  */
	FPcieEcamReadConfig8bit(instance_p->config.ecam,bdf,FPCIE_HEADER_TYPE_REG,&head_type) ;
	head_type &= 0xef; 
	if(head_type == 0)
	{
        max_bar_num = 6 ;
	}else
	{
        /* step 4 type1 print bar addr and   primary bus\ secondary bus \ subordinate bus  */
		FPcieEcamReadConfig8bit(instance_p->config.ecam,bdf,FPCIE_PRIMARY_BUS_REG,&primary_bus) ;
        FPcieEcamReadConfig8bit(instance_p->config.ecam,bdf,FPCIE_SECONDARY_BUS_REG,&secondary_bus) ;
        FPcieEcamReadConfig8bit(instance_p->config.ecam,bdf,FPCIE_SUBORDINATE_BUS_REG,&subordinate_bus) ;
        FPCIE_DEBUG_I("pb %x , sb %x , seb %x ",primary_bus,secondary_bus,subordinate_bus) ;
        max_bar_num = 2 ;
    }

    /*  step 3 type0 print bar addr */
    for (bar = FPCIE_BASE_ADDRESS_0 ;
        bar < FPCIE_BASE_ADDRESS_0 + (max_bar_num * 4) ; bar += 4)
    {
        /* 读取BAR的值 */
        FPcieEcamReadConfig32bit(instance_p->config.ecam,bdf,bar,&bar_response) ;
        /* If BAR is not implemented go to the next BAR */
        if(bar_response == 0)
        {
            // FPCIE_DEBUG_I("BAR %d is not implemented ",(bar - FPCIE_BASE_ADDRESS_0) / 4) ;
            continue ;
        }


        if(bar_response & FPCIE_BASE_ADDRESS_SPACE)
        {
            bar_response &= ~0xf ;
            FPCIE_DEBUG_I("BAR %d, I/O, adr %p, ",(bar - FPCIE_BASE_ADDRESS_0)/4, bar_response) ;
        }
        else
        {
            if((bar_response & 0x6ULL) == 0) /* 32-bit decodeing */
            {
                FPcieEcamReadConfig32bit(instance_p->config.ecam,bdf,bar,&bar_response) ;
                bar_response &= ~0xf ;  
                FPCIE_DEBUG_I("BAR %d, MEM32, adr %p, ",(bar - FPCIE_BASE_ADDRESS_0)/4, bar_response) ;
            }
            else if((bar_response &0x6) == 0x4) 
            {
                bar_response = 0 ;
                FPcieEcamReadConfig32bit(instance_p->config.ecam,bdf,bar,&bar_response) ;
                bar_response &= ~0xf ;
                FPcieEcamReadConfig32bit(instance_p->config.ecam,bdf,bar + 4 ,&bar_response_1) ;
                FPCIE_DEBUG_I("BAR %d, MEM64, adr %p, ",(bar - FPCIE_BASE_ADDRESS_0)/4, (uintptr_t)( (bar_response&0xffffffffU) + ((u64)bar_response_1<<32))) ;

                bar += 4 ;
            }
        }
    }

    FPCIE_DEBUG_I("\r\n") ;

    FPCIE_DEBUG_I("****************************************************************** ");

}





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
 * FilePath: cmd_fsata.c
 * Date: 2022-02-10 14:55:11
 * LastEditTime: 2022-02-17 17:46:51
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "strto.h"
#include "generic_timer.h"
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif
#include "ft_debug.h"
#include "parameters.h"
#include "../src/shell.h"
#include "fsleep.h"
#include "interrupt.h"
#include "fpcie.h"
#include "fpcie_common.h"
#include "fsata.h"
#include "fsata_hw.h"

#define FSATA_BLOCK_SIZE    512
#define FSATA_MAX_BLK_TRANS 8

#define FSATA_DEBUG_TAG "FSATA-CMD"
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

static FSataCtrl sata_device;

static boolean sata_ok = FALSE;

FPcie pcie_obj;

static void FSataStatusPrint(u8 port);
static uintptr_t FSataPcieIrqInstall(void) ;
static uintptr_t FSataPcieInstall(void);

static uintptr FPCieFindSata(void)
{
    FPcieCfgInitialize(&pcie_obj, FPcieLookupConfig(FT_PCIE0_ID));

    FPcieFetchDeviceInBus(&pcie_obj, 0);

    uintptr base_addr = FSataPcieInstall();

    return base_addr;
}

#ifdef CONFIG_TARGET_F2000_4
#define BUS_NUM 3 /* notice sata's bus number, ft2004-J7:3  */
#else
#define BUS_NUM 2 /* notice sata's bus number, d2000-J7:2  */
#endif

#define VENDOR_ID 0x1b4b
#define DEVICE_ID 0x9215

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

    ret = FPcieGetBusDeviceBarInfo(&pcie_obj, bus, vendor_id, device_id, \
                                    bar_num, &device, &function, &bar_addr);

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

    FSataPcieIrqInstall();

    return bar_addr;
}


static uintptr_t FSataPcieIrqInstall(void)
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


/* indicate the whether fpdma operation is finished */
u8 dhrs_flag = 0;
u8 sdb_flag = 0;

static void FSataDhrsIrq(void *args)
{
    dhrs_flag = 1;
}

static void FSataPssIrq(void *args)
{
    /* pio setup fis irq handler */
}

static void FSataSdbIrq(void *args)
{
    sdb_flag = 1;
}

static void FSataConnectIrq(void *args)
{
    /* connnect irq handler */
}

void FSataIrqInit(void)
{
    FSataSetHandler(&sata_device, FSATA_PORT_IRQ_CONNECT, FSataConnectIrq, NULL);
    FSataSetHandler(&sata_device, FSATA_PORT_IRQ_SDB_FIS, FSataSdbIrq, NULL);
    FSataSetHandler(&sata_device, FSATA_PORT_IRQ_D2H_REG_FIS, FSataDhrsIrq, NULL);
    FSataSetHandler(&sata_device, FSATA_PORT_IRQ_PIOS_FIS, FSataPssIrq, NULL);
    FSataIrqEnable(&sata_device, FSATA_PORT_IRQ_FREEZE);
}

static void FSataHostStatusPrint(u32 offset)
{
    FSataCtrl *instance_p = &sata_device;

    uintptr base_addr = instance_p->config.base_addr;

    FSATA_INFO("host register %p = %p", (base_addr + offset), FSATA_READ_REG32(base_addr, offset));
    
}


static void FSataPortStatusPrint(u8 port, u32 offset)
{
    FSataCtrl *instance_p = &sata_device;

	uintptr port_mmio = instance_p->port[port].port_mmio;

    FSATA_INFO("port register %p = %p", (port_mmio + 0x100 + offset), FSATA_READ_REG32(port_mmio, offset));
    
}

static int FSataInit(u8 port)
{
    const FSataConfig *config_p = NULL;
    FSataConfig input_cfg;
    FSataCtrl *instance_p = &sata_device;
    FError status = FSATA_SUCCESS;

    uintptr sata_pci_addr = FPCieFindSata();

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
        FSataCfgDeInitialize(instance_p);
        printf("FSataAhciRestart sata failed, ret: 0x%x\r\n", status);
        return -3;
    }

    status = FSataAhciReadInfo(&sata_device, port);
    if (FSATA_SUCCESS != status)
    {
        FSataCfgDeInitialize(instance_p);
        printf("FSataAhciReadInfo failed, ret: 0x%x\r\n", status);
        return -4;
    }
    
    FSataIrqInit();
    sata_ok = TRUE;
    
    return 0;
}


static int FSataRead(u32 blk, u32 blk_num, u8 port)
{
    int ret;

    if (FALSE == sata_ok)
    {
        FSATA_ERROR("please probe sata first");
        return -5;
    }
    u8 *read_buf = malloc(blk_num * FSATA_BLOCK_SIZE);
    if (NULL == read_buf)
    {
        printf("failed to allocate write buffer");
        return -8;
    }

    memset(read_buf, 0, sizeof(read_buf));
    ret = FSataReadWrite(&sata_device, port, blk, blk_num, read_buf, 0);

     /* wait until read is finish */
    do
    {
        fsleep_millisec(20);
    } while (!dhrs_flag);

    if (0 == ret)
        FtDumpHexByte(read_buf, FSATA_BLOCK_SIZE * blk_num);

    free(read_buf);
    
    dhrs_flag = 0;

    return ret;
}

static int FSataWrite(u8 port, u32 blk, int blk_num, char *strs[], int str_num)
{
    int ret;

    if (FALSE == sata_ok)
    {
        FSATA_ERROR("please probe sata first");
        return -6;
    }
    if (blk_num != str_num)
    {
        FSATA_ERROR("please ensure blk_num equal to str_num");
        return -7;
    }

    u8 *write_buf = malloc(blk_num * FSATA_BLOCK_SIZE);
    if (NULL == write_buf)
    {
        printf("failed to allocate write buffer");
        return -8;
    }

    memset(write_buf, 0, blk_num * FSATA_BLOCK_SIZE);

    int i = 0;

    for (i = 0; i < str_num; i++)
    {   
        if ((NULL == strs[i]) || (0 == strlen(strs[i])))
        {
            free(write_buf);
            return -9;
        }
        memcpy((write_buf + i * FSATA_BLOCK_SIZE), strs[i], strlen(strs[i]));
    }

    ret = FSataReadWrite(&sata_device, port, blk, blk_num, write_buf, 1); 

    if (FSATA_SUCCESS != ret)
    {
        printf("FSataReadWrite failed, ret: 0x%x\r\n", ret);
        free(write_buf);
        return -10;
    }

    /* wait until write is finish */
    do
    {
        fsleep_millisec(20);
    } while (!dhrs_flag);

    free(write_buf);

    dhrs_flag = 0;

    return ret;
}


static int FSataFPDmaRead(u8 port, u32 blk, u32 blk_num)
{
    int ret;

    if (FALSE == sata_ok)
    {
        FSATA_ERROR("please probe sata first");
        return -5;
    }
    
    u8 *read_buf = malloc(blk_num * FSATA_BLOCK_SIZE);
    if (NULL == read_buf)
    {
        printf("failed to allocate dma write buffer");
        return -8;
    }

    memset(read_buf, 0, sizeof(read_buf));

    ret = FSataFPDmaReadWrite(&sata_device, port, blk, blk_num, read_buf, 0);

    /* wait until fpdma read is finish */
    do
    {
        fsleep_millisec(20);
    } while (!sdb_flag);
    
    if (0 == ret)
        FtDumpHexByte(read_buf, FSATA_BLOCK_SIZE * blk_num);
    
    free(read_buf);

    sdb_flag = 0;
    
    return ret;
}


static int FSataFPDmaWrite(u8 port, u32 blk, int blk_num, char *strs[], int str_num)
{
    int ret;

    if (FALSE == sata_ok)
    {
        FSATA_ERROR("please probe sata first");
        return -6;
    }
    if (blk_num != str_num)
    {
        FSATA_ERROR("please ensure blk_num equal to str_num");
        return -7;
    }

    u8 *write_buf = malloc(blk_num * FSATA_BLOCK_SIZE);
    if (NULL == write_buf)
    {
        printf("failed to allocate dma write buffer");
        return -8;
    }

    memset(write_buf, 0, blk_num * FSATA_BLOCK_SIZE);

    for (int i = 0; i < str_num; i++)
    {   
        if ((NULL == strs[i]) || (0 == strlen(strs[i])))
        {
            free(write_buf);
            return -9;
        }
        memcpy(write_buf + i * FSATA_BLOCK_SIZE, strs[i], strlen(strs[i]) + 1);
    }

    ret = FSataFPDmaReadWrite(&sata_device, port, blk, blk_num, write_buf, 1);
    if (FSATA_SUCCESS != ret)
    {
        printf("FSataWriteFPDmaQueued failed, ret: 0x%x\r\n", ret);
        free(write_buf);
        return -10;
    }

    /* wait until fpdma write is finish */
    do
    {
        fsleep_millisec(20);
    } while (!sdb_flag);

    free(write_buf);

    sdb_flag = 0;
      
    return ret;
}

static void FSataUsage()
{
	printf("usage:\r\n");
	printf("    sata probe [port]\r\n");
    printf("        -- probe port x and print sata info\r\n");
    printf("    sata read [port] [start_blk] [blk_num]\r\n");
    printf("        -- read port x blk_num blocks from start_blk\r\n");
    printf("    sata write [port] [start_blk] [blk_num] [string] \r\n");
    printf("        -- write string to port x blk_num blocks from start_blk\r\n");
    printf("    sata dmar [port] [start_blk] [blk_num] \r\n");
    printf("        -- fpdma read port x blk_num blocks from start_blk \r\n");
    printf("    sata dmaw [port] [start_blk] [blk_num] [string] \r\n");
    printf("        -- fpdma write string to port x blk_num blocks from start_blk \r\n");
    printf("    sata host [offset]\r\n");
    printf("        -- print host register status\r\n");
    printf("    sata port [port] [offset]\r\n");
    printf("        -- print port x register status\r\n");

}

static int FSataCmdEntry(int argc, char *argv[])
{
    u32 err = FSATA_SUCCESS;
	u32 blk, cnt, align;
	void *addr;
    char *str;
    int ret = 0;
    u8 port = 0;
    u16 offset = 0;

    if(argc < 2)
	{
		FSataUsage();
        return -1;
	}

    /* init sdmmc ctrl if not ready */
    if(!strcmp(argv[1], "probe"))
    {
        port = simple_strtoul(argv[2], NULL, 16);
        ret = FSataInit(port);
        
    }
    else if (!strcmp(argv[1], "read"))
    {
        if(argc < 4)
        {
            FSataUsage();
            return -1;
        }
        port = simple_strtoul(argv[2], NULL, 16);
        blk = simple_strtoul(argv[3], NULL, 16);
        cnt = simple_strtoul(argv[4], NULL, 16);
        ret = FSataRead(blk, cnt, port);
        
    }
    else if (!strcmp(argv[1], "write"))
    {
        if(argc < 5)
        {
            FSataUsage();
            return -1;
        }
        port = simple_strtoul(argv[2], NULL, 16);
        blk = simple_strtoul(argv[3], NULL, 16);
        cnt = simple_strtoul(argv[4], NULL, 16);
        ret = FSataWrite(port, blk, cnt, &argv[5], argc - 5);
        
    }
    else if (!strcmp(argv[1], "host"))
    {
        if(argc < 2)
        {
            FSataUsage();
            return -1;
        }
        
        offset = simple_strtoul(argv[2], NULL, 16);
        
        FSataHostStatusPrint(offset);
    }
    else if (!strcmp(argv[1], "port"))
    {
        if(argc < 2)
        {
            FSataUsage();
            return -1;
        }
        port = simple_strtoul(argv[2], NULL, 16);
        offset = simple_strtoul(argv[3], NULL, 16);
        
        FSataPortStatusPrint(port, offset);
    }
    else if (!strcmp(argv[1], "dmar"))
    {
        if(argc < 2)
        {
            FSataUsage();
            return -1;
        }
        port = simple_strtoul(argv[2], NULL, 16);
        blk = simple_strtoul(argv[3], NULL, 16);
        cnt = simple_strtoul(argv[4], NULL, 16);
        ret = FSataFPDmaRead(port, blk, cnt);
    }
    else if (!strcmp(argv[1], "dmaw"))
    {
        if(argc < 2)
        {
            FSataUsage();
            return -1;
        }
        port = simple_strtoul(argv[2], NULL, 16);
        blk = simple_strtoul(argv[3], NULL, 16);
        cnt = simple_strtoul(argv[4], NULL, 16);
        ret = FSataFPDmaWrite(port, blk, cnt, &argv[5], argc - 5);
    }
    else if (!strcmp(argv[1], "clear"))
    {
        if(argc < 2)
        {
            FSataUsage();
            return -1;
        }
        port = simple_strtoul(argv[2], NULL, 16);
        uintptr port_mmio = sata_device.port[port].port_mmio;
        FtClearBit32(port_mmio + FSATA_PORT_CMD, 1);
    }
    else if (!strcmp(argv[1], "set"))
    {
        if(argc < 2)
        {
            FSataUsage();
            return -1;
        }
        port = simple_strtoul(argv[2], NULL, 16);
        uintptr port_mmio = sata_device.port[port].port_mmio;
        FtSetBit32(port_mmio + FSATA_PORT_CMD, 1);
    }

    return ret;
}
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), sata, FSataCmdEntry, test sata driver);
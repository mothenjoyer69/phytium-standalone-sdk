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
 * FilePath: cmd_fsata_controller.c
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
#include "fsata.h"
#include "fsata_hw.h"
#include "cpu_info.h"

#if defined(CONFIG_TARGET_E2000)

#define FSATA_PORT_MEM_SIZE 0x00000C00

#define FSATA_BLOCK_SIZE    512

#define FSATA_DEBUG_TAG "FSATA-CONTROLLER-CMD"
#define FSATA_ERROR(format, ...)   FT_DEBUG_PRINT_E(FSATA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSATA_WARN(format, ...)    FT_DEBUG_PRINT_W(FSATA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSATA_INFO(format, ...)    FT_DEBUG_PRINT_I(FSATA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSATA_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FSATA_DEBUG_TAG, format, ##__VA_ARGS__)

static u8 mem[50000] __attribute__((aligned(1024))) = {0};

static u32 port_mem_count = 0;
/* sata controller */
static FSataCtrl sata_device[FSATA_INSTANCE_NUM];
static s32 sata_host_count = 0;
static boolean sata_ok = FALSE;

static void FSataDhrsIrq(void *args)
{
	FSataCtrl *instance_p = (FSataCtrl *)args;
    FSATA_DEBUG("FSataDhrsIrq.");
	instance_p->dhrs_flag = 1;
}

static void FSataPssIrq(void *args)
{
    /* pio setup fis irq handler */
    FSATA_DEBUG("PIO Setup FIS Interrupt.");
}

static void FSataSdbIrq(void *args)
{
	FSataCtrl *instance_p = (FSataCtrl *)args;
    FSATA_DEBUG("FSataSdbIrq.");
    instance_p->sdb_flag = 1;
}

static void FSataConnectIrq(void *args)
{
    /* connnect irq handler */
    FSATA_DEBUG("Port Connect Change Status.\r\n");
}

void FSataIrqInit(FSataCtrl* instance_p)
{
    u32 cpu_id;
    GetCpuId(&cpu_id);
    FSATA_DEBUG("cpu_id is %d, irq_num=%d",cpu_id, instance_p->config.irq_num);
    InterruptSetTargetCpus(instance_p->config.irq_num, cpu_id);
    
    FSataSetHandler(instance_p, FSATA_PORT_IRQ_CONNECT, FSataConnectIrq, NULL);
    FSataSetHandler(instance_p, FSATA_PORT_IRQ_SDB_FIS, FSataSdbIrq, instance_p);
    FSataSetHandler(instance_p, FSATA_PORT_IRQ_D2H_REG_FIS, FSataDhrsIrq, instance_p);
    FSataSetHandler(instance_p, FSATA_PORT_IRQ_PIOS_FIS, FSataPssIrq, NULL);
    FSataIrqEnable(instance_p, FSATA_PORT_IRQ_FREEZE);

    /* register interrupt handler*/
    InterruptSetPriority(instance_p->config.irq_num, 0);
    InterruptInstall(instance_p->config.irq_num, FSataIrqHandler, instance_p, instance_p->config.instance_name);
    InterruptUmask(instance_p->config.irq_num);

}

static void FSataHostStatusPrint(u8 ahci_host, u32 offset)
{
	if( ahci_host >= sata_host_count)
	{
		FSATA_ERROR("ahci_host number is bigger than sata_host_count");
        return;
	}

    FSataCtrl *instance_p = &(sata_device[ahci_host]);
    uintptr base_addr = instance_p->config.base_addr;

    FSATA_INFO("ahci_host %d: register %p = %p", ahci_host, 
		(base_addr + offset), FSATA_READ_REG32(base_addr, offset));
    
}

static void FSataPortStatusPrint(u8 ahci_host, u8 port, u32 offset)
{
	if( ahci_host >= sata_host_count)
	{
		FSATA_ERROR("ahci_host number is bigger than sata_host_count");
        return;
	}
	if (!(sata_device[ahci_host].link_port_map & (1 << port)))
	{
		FSATA_ERROR("port number is out of port_map");
        return;
	}
	
    FSataCtrl *instance_p = &(sata_device[ahci_host]);
	uintptr port_mmio = instance_p->port[port].port_mmio;

    FSATA_INFO("ahci_host %d: port %d: port register %p = %p", ahci_host, port, 
				(port_mmio + offset), FSATA_READ_REG32(port_mmio, offset));
    
}

static int FSataInit(void)
{
	s32 i;
	u32	j;
    u8 id = 0;

    const FSataConfig *config_p = NULL;
    FSataCtrl *instance_p;
    FError status = FSATA_SUCCESS;
    FError ret = FSATA_SUCCESS;
    boolean host_valid = FALSE;

    if (sata_ok == TRUE)
    {
        FSATA_WARN("sata already init\r\n");
        return 0;
    }

	for(i = 0; i < FSATA_INSTANCE_NUM; i++)
    {
		instance_p = &(sata_device[i]);
		memset(instance_p, 0, sizeof(*instance_p));
	}

	/* get xhci host from fsata_g.c */
	for(id = 0;id < FSATA_INSTANCE_NUM; id++)
	{
		config_p = FSataLookupConfig(id, FSATA_TYPE_CONTROLLER);
		/* 如果有一个定义的PLATFORM AHCI HOST，则获取，否则跳过 */
		if(config_p->base_addr != 0)
        {
            /* base不为0，表示有platform ahci自定义 */
            status = FSataCfgInitialize(&sata_device[sata_host_count], config_p);
            if (FSATA_SUCCESS != status)
            {
                FSATA_ERROR("init sata failed, status: 0x%x", status);
                continue;
            }

			FSATA_DEBUG("plat ahci host[%d] base_addr = 0x%x", id, sata_device[sata_host_count].config.base_addr);
			FSATA_DEBUG("plat ahci host[%d] irq_num = %d", id, sata_device[sata_host_count].config.irq_num);
			sata_host_count++;
		}
        else
        {
			continue;
		}
	}

	for(i = 0; i < sata_host_count; i++)
	{
        host_valid = FALSE;
		instance_p = &(sata_device[i]);

	    /* init ahci controller and port */
		status = FSataAhciInit(instance_p);
	    if (FSATA_SUCCESS != status)
	    {
	        FSataCfgDeInitialize(instance_p);
	        FSATA_ERROR("FSataAhciInit sata failed, status: 0x%x", status);
			continue;
	    }

        FSATA_DEBUG("instance_p->n_ports = %d\n", instance_p->n_ports);

        for (j = 0; j < instance_p->n_ports; j++)
		{
			u32 port_map = instance_p->port_map;
			if (!(port_map & (1 << j)))
				continue;
			ret = FSataAhciPortStart(instance_p, j, (uintptr)mem + FSATA_PORT_MEM_SIZE*port_mem_count);
			port_mem_count++;
		    if (FSATA_SUCCESS != ret)
		    {
		        FSATA_ERROR("FSataAhciPortStart %d-%d failed, ret: 0x%x", i, j, ret);
				continue;
		    }
			
		    ret = FSataAhciReadInfo(instance_p, j);
		    if (FSATA_SUCCESS != ret)
		    {
		        FSataCfgDeInitialize(instance_p);
		        FSATA_ERROR("FSataAhciReadInfo %d-%d failed, ret: 0x%x", i, j, ret);
				continue;
		    }
            if(FSATA_SUCCESS == ret)
            {
                host_valid = TRUE;
            }
		}

        if(host_valid == TRUE)
        {
            FSataIrqInit(&sata_device[i]);
        }
	    
	}
	
    sata_ok = TRUE;

    return 0;
}

static int FSataRead(u8 ahci_host, u8 port, u32 blk, u32 blk_num)
{
    int ret;

    if (FALSE == sata_ok)
    {
        FSATA_ERROR("please probe sata first");
        return -5;
    }
	if( ahci_host >= sata_host_count)
	{
		FSATA_ERROR("ahci_host number is bigger than sata_host_count");
        return -5;
	}
	if (!(sata_device[ahci_host].link_port_map & (1 << port)))
	{
		FSATA_ERROR("port number is out of link_port_map");
        return -5;
	}
	
    u8 *read_buf = malloc(blk_num * FSATA_BLOCK_SIZE);
    if (NULL == read_buf)
    {
        FSATA_ERROR("failed to allocate write buffer");
        return -8;
    }

    memset(read_buf, 0, sizeof(read_buf));
    ret = FSataReadWrite(&(sata_device[ahci_host]), port, blk, blk_num, read_buf, 0);
    /* wait until read is finish */
    do
    {
        fsleep_millisec(20);
    } while (!sata_device[ahci_host].dhrs_flag);
    
    if (0 == ret)
        FtDumpHexByte(read_buf, FSATA_BLOCK_SIZE * blk_num);

    free(read_buf);
    
    sata_device[ahci_host].dhrs_flag = 0;

    return ret;
}

static int FSataWrite(u8 ahci_host, u8 port, u32 blk, int blk_num, char *strs[], int str_num)
{
    int ret;

    if (FALSE == sata_ok)
    {
        FSATA_ERROR("please probe sata first");
        return -6;
    }
	if( ahci_host >= sata_host_count)
	{
		FSATA_ERROR("ahci_host number is bigger than sata_host_count");
        return -5;
	}
	if (!(sata_device[ahci_host].link_port_map & (1 << port)))
	{
		FSATA_ERROR("port number is out of link_port_map");
        return -5;
	}
    if (blk_num != str_num)
    {
        FSATA_ERROR("please ensure blk_num equal to str_num");
        return -7;
    }

    u8 *write_buf = malloc(blk_num * FSATA_BLOCK_SIZE);
    if (NULL == write_buf)
    {
        FSATA_ERROR("failed to allocate write buffer");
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

    ret = FSataReadWrite(&(sata_device[ahci_host]), port, blk, blk_num, write_buf, 1); 

    if (FSATA_SUCCESS != ret)
    {
        FSATA_ERROR("FSataReadWrite failed, ret: 0x%x\r\n", ret);
        free(write_buf);
        return -10;
    }

    /* wait until write is finish */
    do
    {
        fsleep_millisec(20);
    } while (!sata_device[ahci_host].dhrs_flag);

    free(write_buf);

    sata_device[ahci_host].dhrs_flag = 0;

    return ret;
}


static int FSataFPDmaRead(u8 ahci_host, u8 port, u32 blk, u32 blk_num)
{
    int ret;

    if (FALSE == sata_ok)
    {
        FSATA_ERROR("please probe sata first");
        return -5;
    }
	if( ahci_host >= sata_host_count)
	{
		FSATA_ERROR("ahci_host number is bigger than sata_host_count");
        return -5;
	}
	if (!(sata_device[ahci_host].link_port_map & (1 << port)))
	{
		FSATA_ERROR("port number is out of link_port_map");
        return -5;
	}
    
    u8 *read_buf = malloc(blk_num * FSATA_BLOCK_SIZE);
    if (NULL == read_buf)
    {
        FSATA_ERROR("failed to allocate dma write buffer");
        return -8;
    }

    memset(read_buf, 0, sizeof(read_buf));

    ret = FSataFPDmaReadWrite(&(sata_device[ahci_host]), port, blk, blk_num, read_buf, 0);

    /* wait until fpdma read is finish */
    do
    {
        fsleep_millisec(20);
    } while (!sata_device[ahci_host].sdb_flag);
    
    if (0 == ret)
        FtDumpHexByte(read_buf, FSATA_BLOCK_SIZE * blk_num);
    
    free(read_buf);

    sata_device[ahci_host].sdb_flag = 0;
    
    return ret;
}


static int FSataFPDmaWrite(u8 ahci_host, u8 port, u32 blk, int blk_num, char *strs[], int str_num)
{
    int ret;

    if (FALSE == sata_ok)
    {
        FSATA_ERROR("please probe sata first");
        return -6;
    }
	if( ahci_host >= sata_host_count)
	{
		FSATA_ERROR("ahci_host number is bigger than sata_host_count");
        return -5;
	}
	if (!(sata_device[ahci_host].link_port_map & (1 << port)))
	{
		FSATA_ERROR("port number is out of link_port_map");
        return -5;
	}
    if (blk_num != str_num)
    {
        FSATA_ERROR("please ensure blk_num equal to str_num");
        return -7;
    }

    u8 *write_buf = malloc(blk_num * FSATA_BLOCK_SIZE);
    if (NULL == write_buf)
    {
        FSATA_ERROR("failed to allocate dma write buffer");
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

    ret = FSataFPDmaReadWrite(&(sata_device[ahci_host]), port, blk, blk_num, write_buf, 1);
    if (FSATA_SUCCESS != ret)
    {
        FSATA_ERROR("FSataWriteFPDmaQueued failed, ret: 0x%x\r\n", ret);
        free(write_buf);
        return -10;
    }

    /* wait until fpdma write is finish */
    do
    {
        fsleep_millisec(20);
    } while (!sata_device[ahci_host].sdb_flag);

    free(write_buf);

    sata_device[ahci_host].sdb_flag = 0;
      
    return ret;
}


static int FSataAutoTest(void)
{
	int ret = 0;

    u8 ahci_host = 0;
    u8 port = 0;
    u32 start_blk = 30;
    u16 blk_num = 1;

    char write_buf[FSATA_BLOCK_SIZE] = "write something to block 30  !!";
    char read_buf[FSATA_BLOCK_SIZE] = {0};

    ret = FSataInit();
    if(ret !=0)
    {
        FSATA_ERROR("FSataInit failed, ret: 0x%x\r\n", ret);
        return -1;
    }

    /* write 1 string to block 30 */
    printf("write string to host 0 port 0 block 30 , string=%s\n", write_buf);
    ret = FSataReadWrite(&(sata_device[ahci_host]), port, start_blk, blk_num, write_buf, 1);
    if(ret !=0)
    {
        FSATA_ERROR("FSataWrite 1 blk failed, ret: 0x%x\r\n", ret);
        return -2;
    }

    /* wait until write is finish */
    do
    {
        fsleep_millisec(20);
    } while (!sata_device[ahci_host].dhrs_flag);

    sata_device[ahci_host].dhrs_flag = 0;

    /* read 1 string from block 30 */
    printf("read string from host 0 port 0 block 30 \n");
    memset(read_buf, 0, sizeof(read_buf));
    ret = FSataReadWrite(&(sata_device[ahci_host]), port, start_blk, blk_num, read_buf, 0);
    if(ret !=0)
    {
        FSATA_ERROR("FSataRead 1 blk failed, ret: 0x%x\r\n", ret);
        return -3;
    }
    /* wait until read is finish */
    do
    {
        fsleep_millisec(20);
    } while (!sata_device[ahci_host].dhrs_flag);

    sata_device[ahci_host].dhrs_flag = 0;

    ret = strcmp(write_buf, read_buf);
    if(ret !=0)
    {
        FSATA_ERROR("FSata Write and Read 1 blk failed, ret: 0x%x\r\n", ret);
        FSATA_ERROR("write string =%s\n", write_buf);
        FSATA_ERROR("read string =%s\n", read_buf);
        return -4;
    }
    else
    {
        printf("FSata Write and Read data in host 0 port 0 block 30  success!!!!\n\n");
    }

    char dma_write_buf[FSATA_BLOCK_SIZE] = "dma write something to block 30 !!";
    char dma_read_buf[FSATA_BLOCK_SIZE] = {0};
    /* dma write 1 string to block 30 */
    printf("dma write string to host 0 port 0 block 30 , string=%s\n", dma_write_buf);
    ret = FSataFPDmaReadWrite(&(sata_device[ahci_host]), port, start_blk, blk_num, dma_write_buf, 1);
    if(ret !=0)
    {
        FSATA_ERROR("FSataFPDmaReadWrite write 1 blk failed, ret: 0x%x\r\n", ret);
        return -5;
    }

    /* wait until fpdma write is finish */
    do
    {
        fsleep_millisec(20);
    } while (!sata_device[ahci_host].sdb_flag);

    sata_device[ahci_host].sdb_flag = 0;

    /* dma read 1 string from block 30 */
    printf("dma read string from host 0 port 0 block 30 \n");
    memset(dma_read_buf, 0, sizeof(dma_read_buf));
    ret = FSataFPDmaReadWrite(&(sata_device[ahci_host]), port, start_blk, blk_num, dma_read_buf, 0);
    if (ret != 0)
    {
        FSATA_ERROR("FSataFPDmaReadWrite read 1 blk failed, ret: 0x%x\r\n", ret);
        return -6;
    }

    /* wait until fpdma read is finish */
    do
    {
        fsleep_millisec(20);
    } while (!sata_device[ahci_host].sdb_flag);

    sata_device[ahci_host].sdb_flag = 0;

    ret = strcmp(dma_write_buf, dma_read_buf);
    if(ret !=0)
    {
        FSATA_ERROR("FSata Dma Write and Read 1 blk failed, ret: 0x%x\r\n", ret);
        FSATA_ERROR("dma write string =%s\n", dma_write_buf);
        FSATA_ERROR("dma read string =%s\n", dma_read_buf);
        return -7;
    }
    else
    {
        printf("FSata Dma Write and Read data in host 0 port 0 block 30  success!!!!\n");
    }

    return 0;
}

static void FSataUsage()
{
	printf("usage:\r\n");
	printf("    fsata probe\r\n");
    printf("        -- probe ahci port and print sata info\r\n");
    printf("    fsata read [ahci_host] [port] [start_blk] [blk_num]\r\n");
    printf("        -- read port x blk_num blocks from start_blk\r\n");
    printf("    fsata write [ahci_host] [port] [start_blk] [blk_num] [string] \r\n");
    printf("        -- write string to port x blk_num blocks from start_blk\r\n");
    printf("    fsata dmar [ahci_host] [port] [start_blk] [blk_num] \r\n");
    printf("        -- fpdma read port x blk_num blocks from start_blk \r\n");
    printf("    fsata dmaw [ahci_host] [port] [start_blk] [blk_num] [string] \r\n");
    printf("        -- fpdma write string to port x blk_num blocks from start_blk \r\n");
    printf("    fsata host [ahci_host] [offset]\r\n");
    printf("        -- print host register status\r\n");
    printf("    fsata port [ahci_host] [port] [offset]\r\n");
    printf("        -- print port x register status\r\n");
    printf("    fsata auto\r\n");
    printf("        -- auto test fsata host 0, port 0 \r\n");

}

static int FSataCmdEntry(int argc, char *argv[])
{
    u32 err = FSATA_SUCCESS;
	u32 blk, cnt, align;
	void *addr;
    char *str;
    int ret = 0;
	u8 ahci_host = 0;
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
        ret = FSataInit();
    }
    else if (!strcmp(argv[1], "read"))
    {
        if(argc < 5)
        {
            FSataUsage();
            return -1;
        }
		ahci_host = simple_strtoul(argv[2], NULL, 16);
        port = simple_strtoul(argv[3], NULL, 16);
        blk = simple_strtoul(argv[4], NULL, 16);
        cnt = simple_strtoul(argv[5], NULL, 16);
        ret = FSataRead(ahci_host, port, blk, cnt);
        
    }
    else if (!strcmp(argv[1], "write"))
    {
        if(argc < 6)
        {
            FSataUsage();
            return -1;
        }
		ahci_host = simple_strtoul(argv[2], NULL, 16);
        port = simple_strtoul(argv[3], NULL, 16);
        blk = simple_strtoul(argv[4], NULL, 16);
        cnt = simple_strtoul(argv[5], NULL, 16);
        ret = FSataWrite(ahci_host, port, blk, cnt, &argv[6], argc - 6);
    }
    else if (!strcmp(argv[1], "host"))
    {
        if(argc < 3)
        {
            FSataUsage();
            return -1;
        }
        ahci_host = simple_strtoul(argv[2], NULL, 16);
        offset = simple_strtoul(argv[3], NULL, 16);
        
        FSataHostStatusPrint(ahci_host, offset);
    }
    else if (!strcmp(argv[1], "port"))
    {
        if(argc < 4)
        {
            FSataUsage();
            return -1;
        }
		ahci_host = simple_strtoul(argv[2], NULL, 16);
        port = simple_strtoul(argv[3], NULL, 16);
        offset = simple_strtoul(argv[4], NULL, 16);
        
        FSataPortStatusPrint(ahci_host, port, offset);
    }
    else if (!strcmp(argv[1], "dmar"))
    {
        if(argc < 5)
        {
            FSataUsage();
            return -1;
        }
		ahci_host = simple_strtoul(argv[2], NULL, 16);
        port = simple_strtoul(argv[3], NULL, 16);
        blk = simple_strtoul(argv[4], NULL, 16);
        cnt = simple_strtoul(argv[5], NULL, 16);
        ret = FSataFPDmaRead(ahci_host, port, blk, cnt);
    }
    else if (!strcmp(argv[1], "dmaw"))
    {
        if(argc < 6)
        {
            FSataUsage();
            return -1;
        }
		ahci_host = simple_strtoul(argv[2], NULL, 16);
        port = simple_strtoul(argv[3], NULL, 16);
        blk = simple_strtoul(argv[4], NULL, 16);
        cnt = simple_strtoul(argv[5], NULL, 16);
        ret = FSataFPDmaWrite(ahci_host, port, blk, cnt, &argv[6], argc - 6);
    }
    else if(!strcmp(argv[1], "auto"))
    {
        ret = FSataAutoTest();
    }


    return ret;
}
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), fsata, FSataCmdEntry, test sata controller driver);

#endif

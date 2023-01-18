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
 * Description:  This file is for the sata controller test command functions
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   wangxiaodong  2022/9/23    first release
 * 1.1   wangxiaodong  2022/10/21   improve functions
 */

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "strto.h"
#include "fgeneric_timer.h"
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif
#include "fdebug.h"
#include "fparameters.h"
#include "../src/shell.h"
#include "fsleep.h"
#include "finterrupt.h"
#include "fsata.h"
#include "fsata_hw.h"
#include "fcpu_info.h"

#if defined(CONFIG_TARGET_E2000)

#define FSATA_BLOCK_SIZE    512

#define FSATA_DEBUG_TAG "FSATA-CONTROLLER-CMD"
#define FSATA_ERROR(format, ...)   FT_DEBUG_PRINT_E(FSATA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSATA_WARN(format, ...)    FT_DEBUG_PRINT_W(FSATA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSATA_INFO(format, ...)    FT_DEBUG_PRINT_I(FSATA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSATA_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FSATA_DEBUG_TAG, format, ##__VA_ARGS__)

#define ADDR_ALIGNMENT 1024

static u8 mem[50000] __attribute__((aligned(ADDR_ALIGNMENT))) = {0};

/* sata controller */
static FSataCtrl sata_device[FSATA_NUM];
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
    FSATA_DEBUG("FSataPssIrq.");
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

void FSataIrqInit(FSataCtrl *instance_p)
{
    u32 cpu_id;
    GetCpuId(&cpu_id);
    FSATA_DEBUG("cpu_id is %d, irq_num=%d", cpu_id, instance_p->config.irq_num);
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
    if (ahci_host >= FSATA_NUM)
    {
        FSATA_ERROR("ahci_host number is bigger than FSATA_NUM");
        return;
    }

    FSataCtrl *instance_p = &sata_device[ahci_host];
    uintptr base_addr = instance_p->config.base_addr;

    FSATA_INFO("ahci_host %d: register %p = %p", ahci_host,
               (base_addr + offset), FSATA_READ_REG32(base_addr, offset));

}

static void FSataPortStatusPrint(u8 ahci_host, u8 port, u32 offset)
{
    if (ahci_host >= FSATA_NUM)
    {
        FSATA_ERROR("ahci_host number is bigger than FSATA_NUM");
        return;
    }
    if (!(sata_device[ahci_host].link_port_map & BIT(port)))
    {
        FSATA_ERROR("port number is out of port_map");
        return;
    }

    FSataCtrl *instance_p = &sata_device[ahci_host];
    uintptr port_base_addr = instance_p->port[port].port_base_addr;

    FSATA_INFO("ahci_host %d: port %d: port register %p = %p", ahci_host, port,
               (port_base_addr + offset), FSATA_READ_REG32(port_base_addr, offset));

}

static int FSataInit(void)
{
    u32 instance_id = 0;
    u32 port = 0;
    u32 port_mem_count = 0;
    const FSataConfig *config_p = NULL;
    FSataCtrl *instance_p;
    FError ret = FSATA_SUCCESS;
    boolean host_valid = FALSE;

    if (sata_ok == TRUE)
    {
        FSATA_WARN("sata already init\r\n");
        return 0;
    }

    for (instance_id = 0; instance_id < FSATA_NUM; instance_id++)
    {
        host_valid = FALSE;

        config_p = FSataLookupConfig(instance_id, FSATA_TYPE_CONTROLLER);
        if (config_p != NULL)
        {
            ret = FSataCfgInitialize(&sata_device[instance_id], config_p);
            if (FSATA_SUCCESS != ret)
            {
                FSATA_ERROR("init sata failed, ret: 0x%x", ret);
                continue;
            }

            FSATA_DEBUG("plat ahci host[%d] base_addr = 0x%x", instance_id, sata_device[instance_id].config.base_addr);
            FSATA_DEBUG("plat ahci host[%d] irq_num = %d", instance_id, sata_device[instance_id].config.irq_num);
        }
        else
        {
            continue;
        }

        instance_p = &sata_device[instance_id];

        /* init ahci host and port */
        ret = FSataAhciInit(instance_p);
        if (FSATA_SUCCESS != ret)
        {
            FSataCfgDeInitialize(instance_p);
            FSATA_ERROR("FSataAhciInit sata failed, ret: 0x%x", ret);
            continue;
        }

        for (port = 0; port < instance_p->n_ports; port++)
        {
            u32 port_map = instance_p->port_map;
            if (!(port_map & BIT(port)))
            {
                continue;
            }

            /* command list address must be 1K-byte aligned */
            ret = FSataAhciPortStart(instance_p, port,
                                     (uintptr)mem + PALIGN_UP(FSATA_AHCI_PORT_PRIV_DMA_SZ, ADDR_ALIGNMENT) * port_mem_count);
            port_mem_count++;
            if (FSATA_SUCCESS != ret)
            {
                FSATA_ERROR("FSataAhciPortStart host %d port %d failed, ret: 0x%x", instance_id, port, ret);
                continue;
            }

            ret = FSataAhciReadInfo(instance_p, port);
            if (FSATA_SUCCESS != ret)
            {
                FSataCfgDeInitialize(instance_p);
                FSATA_ERROR("FSataAhciReadInfo %d-%d failed, ret: 0x%x", instance_id, port, ret);
                continue;
            }
            if (FSATA_SUCCESS == ret)
            {
                host_valid = TRUE;
            }
        }

        if (host_valid == TRUE)
        {
            FSataIrqInit(&sata_device[instance_id]);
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
    if (ahci_host >= FSATA_NUM)
    {
        FSATA_ERROR("ahci_host number is bigger than FSATA_NUM");
        return -5;
    }
    if (!(sata_device[ahci_host].link_port_map & BIT(port)))
    {
        FSATA_ERROR("port number is out of link_port_map");
        return -5;
    }
    if (blk_num == 0)
    {
        FSATA_ERROR("blk_num is invalid");
        return -5;
    }

    u8 *read_buf = malloc(blk_num * FSATA_BLOCK_SIZE);
    if (NULL == read_buf)
    {
        FSATA_ERROR("failed to allocate write buffer");
        return -8;
    }

    memset(read_buf, 0, sizeof(read_buf));
    ret = FSataReadWrite(&sata_device[ahci_host], port, blk, blk_num, read_buf, FALSE, FALSE);
    /* wait until read is finish */
    do
    {
        fsleep_millisec(20);
    }
    while (!sata_device[ahci_host].dhrs_flag);

    if (FSATA_SUCCESS == ret)
    {
        FtDumpHexByte(read_buf, FSATA_BLOCK_SIZE * blk_num);
    }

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
    if (ahci_host >= FSATA_NUM)
    {
        FSATA_ERROR("ahci_host number is bigger than FSATA_NUM");
        return -5;
    }
    if (!(sata_device[ahci_host].link_port_map & BIT(port)))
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

    ret = FSataReadWrite(&sata_device[ahci_host], port, blk, blk_num, write_buf, FALSE, TRUE);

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
    }
    while (!sata_device[ahci_host].dhrs_flag);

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
    if (ahci_host >= FSATA_NUM)
    {
        FSATA_ERROR("ahci_host number is bigger than FSATA_NUM");
        return -5;
    }
    if (!(sata_device[ahci_host].link_port_map & BIT(port)))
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

    ret = FSataReadWrite(&sata_device[ahci_host], port, blk, blk_num, read_buf, TRUE, FALSE);

    /* wait until fpdma read is finish */
    do
    {
        fsleep_millisec(20);
    }
    while (!sata_device[ahci_host].sdb_flag);

    if (FSATA_SUCCESS == ret)
    {
        FtDumpHexByte(read_buf, FSATA_BLOCK_SIZE * blk_num);
    }

    free(read_buf);

    sata_device[ahci_host].sdb_flag = 0;

    return ret;
}


static int FSataFPDmaWrite(u8 ahci_host, u8 port, u32 blk, int blk_num, char *strs[], int str_num)
{
    int ret;

    if (FALSE == sata_ok)
    {
        FSATA_ERROR("Please probe sata first.");
        return -6;
    }
    if (ahci_host >= FSATA_NUM)
    {
        FSATA_ERROR("ahci_host number is bigger than FSATA_NUM");
        return -5;
    }
    if (!(sata_device[ahci_host].link_port_map & BIT(port)))
    {
        FSATA_ERROR("Port number is out of link_port_map.");
        return -5;
    }
    if (blk_num != str_num)
    {
        FSATA_ERROR("Please ensure blk_num equal to str_num.");
        return -7;
    }

    u8 *write_buf = malloc(blk_num * FSATA_BLOCK_SIZE);
    if (NULL == write_buf)
    {
        FSATA_ERROR("Failed to allocate dma write buffer.");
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

    ret = FSataReadWrite(&sata_device[ahci_host], port, blk, blk_num, write_buf, TRUE, TRUE);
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
    }
    while (!sata_device[ahci_host].sdb_flag);

    free(write_buf);

    sata_device[ahci_host].sdb_flag = 0;

    return ret;
}


static int FSataAutoTest(void)
{
    int ret = 0;
    u8 ahci_host = 0;
    u8 port = 0;
    u32 start_blk = 100;
    u16 blk_num = 1;
    u8 link_success = 0;

    char write_buf[FSATA_BLOCK_SIZE] = "write something to block !!";
    char read_buf[FSATA_BLOCK_SIZE] = {0};

    ret = FSataInit();
    if (ret != 0)
    {
        FSATA_ERROR("FSataInit failed, ret: 0x%x\r\n", ret);
        return -1;
    }

    for (ahci_host = 0; ahci_host < FSATA_NUM; ahci_host++)
    {
        for (port = 0; port < sata_device[ahci_host].n_ports; port++)
        {
            if (!(sata_device[ahci_host].link_port_map & BIT(port)))
            {
                printf("ahci_host %d port %d is not link\n", ahci_host, port);
                continue;
            }
            else
            {
                printf("ahci_host %d port %d is link\n", ahci_host, port);
                link_success = 1;
                break;
            }
        }
        if (link_success == 1)
        {
            break;
        }
    }
    if (link_success != 1)
    {
        FSATA_ERROR("FSataAutoTest host port link failed\n");
        return -1;
    }

    printf("Test sata read and write in host %d port %d block %d\n", ahci_host, port, start_blk);

    /* write string to block */
    printf("Write string.\n");
    ret = FSataReadWrite(&sata_device[ahci_host], port, start_blk, blk_num, write_buf, FALSE, TRUE);
    if (ret != FSATA_SUCCESS)
    {
        FSATA_ERROR("FSataWrite failed, ret: 0x%x\r\n", ret);
        return -2;
    }

    /* wait until write is finish */
    do
    {
        fsleep_millisec(20);
    }
    while (!sata_device[ahci_host].dhrs_flag);

    sata_device[ahci_host].dhrs_flag = 0;

    /* read string from block */
    printf("Read string.\n");
    memset(read_buf, 0, sizeof(read_buf));
    ret = FSataReadWrite(&sata_device[ahci_host], port, start_blk, blk_num, read_buf, FALSE, FALSE);
    if (ret != FSATA_SUCCESS)
    {
        FSATA_ERROR("FSataRead failed, ret: 0x%x\r\n", ret);
        return -3;
    }
    /* wait until read is finish */
    do
    {
        fsleep_millisec(20);
    }
    while (!sata_device[ahci_host].dhrs_flag);

    sata_device[ahci_host].dhrs_flag = 0;

    ret = strcmp(write_buf, read_buf);
    if (ret != 0)
    {
        FSATA_ERROR("FSata Write and Read blk failed, ret: 0x%x\r\n", ret);
        FSATA_ERROR("Write string =%s\n", write_buf);
        FSATA_ERROR("Read string =%s\n", read_buf);
        return -4;
    }
    else
    {
        printf("FSata Write and Read data in success!!!!\n\n");
    }

    char fpdma_write_buf[FSATA_BLOCK_SIZE] = "fpdma write something to block !!";
    char fpdma_read_buf[FSATA_BLOCK_SIZE] = {0};
    /* fpdma write string to block */
    printf("fpdma write string.\n");
    ret = FSataReadWrite(&sata_device[ahci_host], port, start_blk, blk_num, fpdma_write_buf, TRUE, TRUE);
    if (ret != FSATA_SUCCESS)
    {
        FSATA_ERROR("FSata fpdma write blk failed, ret: 0x%x\r\n", ret);
        return -5;
    }

    /* wait until fpdma write is finish */
    do
    {
        fsleep_millisec(20);
    }
    while (!sata_device[ahci_host].sdb_flag);

    sata_device[ahci_host].sdb_flag = 0;

    /* fpdma read string from block */
    printf("fpdma read string\n");
    memset(fpdma_read_buf, 0, sizeof(fpdma_read_buf));
    ret = FSataReadWrite(&sata_device[ahci_host], port, start_blk, blk_num, fpdma_read_buf, TRUE, FALSE);
    if (ret != FSATA_SUCCESS)
    {
        FSATA_ERROR("FSata fpdma read blk failed, ret: 0x%x\r\n", ret);
        return -6;
    }

    /* wait until fpdma read is finish */
    do
    {
        fsleep_millisec(20);
    }
    while (!sata_device[ahci_host].sdb_flag);

    sata_device[ahci_host].sdb_flag = 0;

    ret = strcmp(fpdma_write_buf, fpdma_read_buf);
    if (ret != 0)
    {
        FSATA_ERROR("FSata fpdma Write and Read blk failed, ret: 0x%x\r\n", ret);
        FSATA_ERROR("fpdma write string =%s\n", fpdma_write_buf);
        FSATA_ERROR("fpdma read string =%s\n", fpdma_read_buf);
        return -7;
    }
    else
    {
        printf("FSata fpdma Write and Read data success!!!!\n");
    }

    sata_ok = FALSE;

    return 0;
}

static void FSataUsage()
{
    printf("Usage:\r\n");
    printf("    fsata probe\r\n");
    printf("        -- probe ahci port and print sata info\r\n");
    printf("    fsata read [ahci_host] [port] [start_blk] [blk_num]\r\n");
    printf("        -- read port x blk_num blocks from start_blk\r\n");
    printf("    fsata write [ahci_host] [port] [start_blk] [blk_num] [string]\r\n");
    printf("        -- write string to port x blk_num blocks from start_blk\r\n");
    printf("    fsata fpdmar [ahci_host] [port] [start_blk] [blk_num] \r\n");
    printf("        -- fpdma read port x blk_num blocks from start_blk \r\n");
    printf("    fsata fpdmaw [ahci_host] [port] [start_blk] [blk_num] [string]\r\n");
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

    if (argc < 2)
    {
        FSataUsage();
        return -1;
    }

    /* init sdmmc ctrl if not ready */
    if (!strcmp(argv[1], "probe"))
    {
        ret = FSataInit();
    }
    else if (!strcmp(argv[1], "read"))
    {
        if (argc < 5)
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
        if (argc < 6)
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
        if (argc < 3)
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
        if (argc < 4)
        {
            FSataUsage();
            return -1;
        }
        ahci_host = simple_strtoul(argv[2], NULL, 16);
        port = simple_strtoul(argv[3], NULL, 16);
        offset = simple_strtoul(argv[4], NULL, 16);
        FSataPortStatusPrint(ahci_host, port, offset);
    }
    else if (!strcmp(argv[1], "fpdmar"))
    {
        if (argc < 5)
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
    else if (!strcmp(argv[1], "fpdmaw"))
    {
        if (argc < 6)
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
    else if (!strcmp(argv[1], "auto"))
    {
        ret = FSataAutoTest();
    }

    return ret;
}
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), fsata, FSataCmdEntry, test sata controller driver);

#endif

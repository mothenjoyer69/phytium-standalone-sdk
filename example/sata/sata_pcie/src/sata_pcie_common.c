
/*
 * Copyright : (C) 2023 Phytium Information Technology, Inc.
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
 * FilePath: sata_pcie_common.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:46:03
 * Description:  This file is for sata pcie common functions 
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 *  * 1.0   zhangyan   2023/3/31   first release
 */

/***************************** Include Files *********************************/
#include <stdio.h>
#include <string.h>
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif
#include "finterrupt.h"
#include "fpcie.h"
#include "fpcie_common.h"
#include "fsata.h"
#include "fsata_hw.h"
#include "fcpu_info.h"
#include "ferror_code.h"

#include "sata_pcie_common.h"

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/
static u8 mem[50000] __attribute__((aligned(ADDR_ALIGNMENT))) = {0};
/*max support 16 ahci controllers*/
static FSataCtrl sata_device[SATA_HOST_MAX_NUM];
static FPcie pcie_device; 
static u32 port;
static s32 sata_host_count = 0;
/************************** Variable Definitions *****************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/************************** Function *****************************************/
static void FSataPcieIrqHandler(void *param)
{
    FSataIrqHandler(0, param);
}

static void PCieIntxInit(FPcie *instance_p)
{
    u32 cpu_id;
    GetCpuId(&cpu_id);
    FSATA_DEBUG("cpu_id is %d", cpu_id);
    InterruptSetTargetCpus(FPCI_INTA_IRQ_NUM, cpu_id);
    InterruptSetTargetCpus(FPCI_INTB_IRQ_NUM, cpu_id);
    InterruptSetTargetCpus(FPCI_INTC_IRQ_NUM, cpu_id);
    InterruptSetTargetCpus(FPCI_INTD_IRQ_NUM, cpu_id);

    InterruptSetPriority(FPCI_INTA_IRQ_NUM, 0);
    /* register interrupt handler*/
    InterruptInstall(FPCI_INTA_IRQ_NUM, (IrqHandler)FPcieIntxIrqHandler, instance_p, "pcieInta");
    InterruptUmask(FPCI_INTA_IRQ_NUM);
    InterruptSetPriority(FPCI_INTB_IRQ_NUM, 0);
    InterruptInstall(FPCI_INTB_IRQ_NUM, (IrqHandler)FPcieIntxIrqHandler, instance_p, "pcieIntB");
    InterruptUmask(FPCI_INTB_IRQ_NUM);
    InterruptSetPriority(FPCI_INTC_IRQ_NUM, 0);
    InterruptInstall(FPCI_INTC_IRQ_NUM, (IrqHandler)FPcieIntxIrqHandler, instance_p, "pcieIntC");
    InterruptUmask(FPCI_INTC_IRQ_NUM);
    InterruptSetPriority(FPCI_INTD_IRQ_NUM, 0);
    InterruptInstall(FPCI_INTD_IRQ_NUM, (IrqHandler)FPcieIntxIrqHandler, instance_p, "pcieIntD");
    InterruptUmask(FPCI_INTD_IRQ_NUM);
}

static FError FPcieInit(FPcie *pcie_device)
{
    FError ret = FSATA_SUCCESS;
    /* 第一步初始化pcie_obj这个实例，初始化mem，io资源成员 */
    ret = FPcieCfgInitialize(pcie_device, FPcieLookupConfig(FPCIE0_ID));
    if (FSATA_SUCCESS != ret)
    {
        FSATA_ERROR("FPcieCfgInitialize failed.\n");
        return FSATA_ERR_OPERATION;
    }

    FSATA_DEBUG("\n");
    FSATA_DEBUG("	PCI:\n");
    FSATA_DEBUG("	B:D:F			VID:PID			parent_BDF			class_code\n");

    ret = FPcieScanBus(pcie_device, 0, 0xffffffff);
    if (FSATA_SUCCESS != ret)
    {
        FSATA_ERROR("FPcieScanBus failed.\n");
        return FSATA_ERR_OPERATION;
    }
    PCieIntxInit(pcie_device);    /*注册pcie intx中断处理函数*/

    return ret;
}

static FError SataPcieIrqInstall(FSataCtrl *sata_device, FPcie *pcie_device, u32 bdf)
{
    FError ret = FSATA_SUCCESS;
    /* 初始化sata 控制器对应的中断处理函数*/
    FPcieIntxFun intx_fun;
    intx_fun.IntxCallBack = FSataPcieIrqHandler;
    intx_fun.args = sata_device;
    intx_fun.bdf = bdf;

    /*将bdf的interrupt pin和interrupt line进行初始化，并将intx_fun写入到pcie_obj成员中，初始化pcie_obj*/
    ret = FPcieIntxRegiterIrqHandler(pcie_device, bdf, &intx_fun);
    if (FSATA_SUCCESS != ret)
    {
        FSATA_ERROR("FPcieIntxRegiterIrqHandler failed.\n");
        return FSATA_ERR_OPERATION;
    }

    return ret;
}

static void FSataDhrsIrq(void *args)
{
    FSataCtrl *instance_p = (FSataCtrl *)args;
    FSATA_DEBUG("FSataDhrsIrq.");
    instance_p->dhrs_flag = 1;
}

static void FSataPssIrq(void *args)
{
    /* pio setup fis irq handler */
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
}

static void FSataIrqInit(FSataCtrl *instance_p)
{
    FSataSetHandler(instance_p, FSATA_PORT_IRQ_CONNECT, FSataConnectIrq, NULL);
    FSataSetHandler(instance_p, FSATA_PORT_IRQ_SDB_FIS, FSataSdbIrq, instance_p);
    FSataSetHandler(instance_p, FSATA_PORT_IRQ_D2H_REG_FIS, FSataDhrsIrq, instance_p);
    FSataSetHandler(instance_p, FSATA_PORT_IRQ_PIOS_FIS, FSataPssIrq, NULL);
    FSataIrqEnable(instance_p, FSATA_PORT_IRQ_FREEZE);

    FSataConfig *config = &(instance_p->config);
    InterruptSetPriority(config->irq_num, 0);
    /*InterruptInstall，注册中断编号，中断响应函数，及中断响应函数的参数*/
    InterruptInstall(config->irq_num, (IrqHandler)FSataIrqHandler, instance_p, config->instance_name);
    InterruptUmask(config->irq_num);
}

FError FSataPcieInit(u32 ahci_host)
{
    FError ret = FSATA_SUCCESS;
    u32 instance_id = ahci_host;
    s32 host;
    u32 bdf;
    u32 class;
    u16 pci_command;
    const u32 class_code = PCI_CLASS_STORAGE_SATA_AHCI;
    uintptr bar_addr = 0;
    u16 vid, did;
    const FSataConfig *config_p = NULL;

    ret = FPcieInit(&pcie_device);
    if (FSATA_SUCCESS != ret)
    {
        FSATA_ERROR("FPcieInit failed.\n");
        return FSATA_ERR_OPERATION;
    }

    memset(&sata_device[instance_id], 0, sizeof(sata_device[instance_id]));
    config_p = FSataLookupConfig(ahci_host, FSATA_TYPE_PCIE);
    ret = FSataCfgInitialize(&sata_device[instance_id], config_p);
    if (FSATA_SUCCESS != ret)
    {
        FSATA_ERROR("Init sata failed. \n");
        return FSATA_ERR_OPERATION;
    }
    /* find xhci host from pcie instance */
    for (host = 0; host < pcie_device.scaned_bdf_count; host++)
    {
        bdf = pcie_device.scaned_bdf_array[host];
        FPcieEcamReadConfig32bit(pcie_device.config.ecam, bdf, FPCI_CLASS_REVISION, &class);
        class = (class) >> 8 ;

        if (class == class_code)
        {
            FPcieEcamReadConfig16bit(pcie_device.config.ecam, bdf, FPCIE_VENDOR_REG, &vid);
            FPcieEcamReadConfig16bit(pcie_device.config.ecam, bdf, FPCIE_DEVICE_ID_REG, &did);

            FSATA_DEBUG("AHCI-PCI HOST found !!!, b.d.f = %x.%x.%x\n", FPCIE_BUS(bdf), FPCIE_DEV(bdf), FPCIE_FUNC(bdf));

            FPcieEcamReadConfig32bit(pcie_device.config.ecam, bdf, FPCIE_BASE_ADDRESS_5, (u32 *)&bar_addr);
            FSATA_DEBUG("FSataPcieIntrInstall BarAddress %p", bar_addr);

            if (0x0 == bar_addr)
            {
                FSATA_ERROR("Bar address: 0x%lx", bar_addr);
                return -1;
            }
            FPcieEcamReadConfig16bit(pcie_device.config.ecam, bdf, FPCIE_COMMAND_REG, &pci_command);
            pci_command |= FPCIE_COMMAND_MASTER;
            FPcieEcamWriteConfig16bit(pcie_device.config.ecam, bdf, FPCIE_COMMAND_REG, pci_command);
            SataPcieIrqInstall(&sata_device[sata_host_count], &pcie_device, bdf);
            sata_device[sata_host_count].config.base_addr = bar_addr;
            sata_host_count++;
            if (sata_host_count >= SATA_HOST_MAX_NUM)
            {
                break;
            }
        }
    }

    /*中断设置，注册中断响应函数,包括pcie与各个sata控制器*/

    /* 对ahci控制器，及以下的port的初始化 */
    ret = FSataAhciInit(&sata_device[instance_id]);
    if (FSATA_SUCCESS != ret)
    {
        FSataCfgDeInitialize(&sata_device[instance_id]);
        FSATA_ERROR("FSataAhciInit sata failed, ret: 0x%x", ret);
        return FSATA_ERR_OPERATION;
    }

    for (port = 0; port < sata_device[instance_id].n_ports; port++)
    {
        if (!(sata_device[ahci_host].link_port_map & BIT(port)))
        {
            printf("ahci_host %d port %d is not link\n", ahci_host, port);
            continue;
        }
        else
        {
            printf("ahci_host %d port %d is link\n", ahci_host, port);
            break;
        }
    }
        
    /* command list address must be 1K-byte aligned */
    ret = FSataAhciPortStart(&sata_device[instance_id], port, (uintptr)mem);
    if (FSATA_SUCCESS != ret)
    {
        FSATA_ERROR("FSataAhciPortStart port %d failed, ret: 0x%x", port, ret);
        return FSATA_ERR_OPERATION;
    }

    ret = FSataAhciReadInfo(&sata_device[instance_id], port);
    if (FSATA_SUCCESS != ret)
    {
        FSataCfgDeInitialize(&sata_device[instance_id]);
        FSATA_ERROR("FSataAhciReadInfo failed, ret: 0x%x", ret);
        return FSATA_ERR_OPERATION;     
    }
        
    FSataIrqInit(&sata_device[instance_id]);

    return ret;
}

FError FSataPcieReadWrite(u8 ahci_host, u32 blk, int blk_num, u8 *buffer, u32 trans_type)
{
    FError ret;
    u32 instance_id = ahci_host;

    if (ahci_host >= sata_host_count)
    {
        FSATA_ERROR("ahci_host number is bigger than sata_host_count.");
        return -5;
    }
    
    switch (trans_type)
    {
    case SATA_PIO_READ_MODE:
        ret = FSataReadWrite(&sata_device[instance_id], port, blk, blk_num, buffer, FALSE, FALSE);
        break;
    case SATA_PIO_WRITE_MODE:
        ret = FSataReadWrite(&sata_device[instance_id], port, blk, blk_num, buffer, FALSE, TRUE);
        break;
    case SATA_FPDMA_READ_MODE:
        ret = FSataReadWrite(&sata_device[instance_id], port, blk, blk_num, buffer, TRUE, FALSE);
        break;
    case SATA_FPDMA_WRITE_MODE:
        ret = FSataReadWrite(&sata_device[instance_id], port, blk, blk_num, buffer, TRUE, TRUE);
        break;
    }

    if (FT_SUCCESS != ret)
    {
        FSATA_ERROR("Sata pcie failed to read and write data.\r\n");
        return FSATA_ERR_OPERATION;
    }

    return ret;
}

int FSataPcieDeinit(u32 ahci_host)
{
    u32 instance_id = ahci_host;
    /*interrupt deinit*/
    InterruptMask(sata_device[instance_id].config.irq_num);
    /*sata deinit*/
    FSataCfgDeInitialize(&sata_device[instance_id]);
    /*reset the sata_host_count*/
    sata_host_count = 0;
    return 0;
}
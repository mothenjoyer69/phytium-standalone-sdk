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
 * FilePath: pcie_config_write_example.c
 * Date: 2023-05-09 13:26:58
 * LastEditTime: 2023-05-09 17:23:07
 * Description:  This file is for PCIe config space data writing functions.
 *
 * Modify History:
 *  Ver       Who        Date         Changes
 * -----    ------     --------    --------------------------------------
 *  1.0   liqiaozhong  2023/5/9    add basic three examples, finish PCIe probe, config 
 *                                 space reading and writing function
 */

/***************************** Include Files *********************************/
#include <stdio.h>
#include <string.h>

#include "ftypes.h"

#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#include "fpcie.h"
#include "fpcie_common.h"

#include "pcie_config_write_example.h"
/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/
static FPcie pcie_obj;
static s32 bdf;
static u32 endpoint_flag;
static u32 display_addr;
static u32 write_addr;
static u32 display_length;
static u32 write_value;
static enum pci_size_t display_size;
/***************** Macros (Inline Functions) Definitions *********************/
#define DISP_LINE_LEN   16
/************************** Function Prototypes ******************************/

/************************** Function *****************************************/
int FPcieByteSize(enum pci_size_t size)
{
    switch (size)
    {
        case PCI_SIZE_8:
            return 1;

        case PCI_SIZE_16:
            return 2;

        case PCI_SIZE_32:

        default:
            return 4;
    }
}

static void FPcieCfgDisplay(FPcie *instance_p, u32 bdf, u32 addr,
                           enum pci_size_t size, u32 length)
{
    u8 b;
    u16 w;
    u32 l;
    u32 i;
    u32 nbytes;
    u32 linebytes;
    int byte_size;

    byte_size = FPcieByteSize(size);
    if (length == 0)
    {
        length = 0x40 / byte_size; /* standard PCI config space */
    }

    /* print the lines */
    nbytes = length * byte_size;
    do
    {
        printf("\t%08lx:", addr);
        linebytes = (nbytes > DISP_LINE_LEN) ? DISP_LINE_LEN : nbytes;
        for (i = 0; i < linebytes; i += byte_size)
        {
            u32 val;

            if (size == PCI_SIZE_8)
            {
                FPcieEcamReadConfig8bit(instance_p->config.ecam, bdf, addr, &b);
                printf(" %02lx", b);
            }
            else if (size == PCI_SIZE_16)
            {
                FPcieEcamReadConfig16bit(instance_p->config.ecam, bdf, addr, &w);
                printf(" %04lx", w);
            }
            else if (size == PCI_SIZE_32)
            {
                FPcieEcamReadConfig32bit(instance_p->config.ecam, bdf, addr, &l);
                printf(" %08lx", l);
            }

            addr += byte_size;
        }
        printf("\n");
        nbytes -= linebytes;
    }
    while (nbytes > 0);
}

/* function of PCIe config space data writing example */
int FPcieConfigWriteExample(void)
{
    /* PCIe probe */
    FPcieCfgInitialize(&pcie_obj, FPcieLookupConfig(FPCIE0_ID)); /* load base addr information of MMIO and IO space */
    printf("\n\tPCI enumeration info:\n");
    printf("\tB:D:F\t\t\tVID:PID\t\t\tparent_BDF\t\t\tclass_code\n");
    FPcieScanBus(&pcie_obj, 0, 0xffffffff); /* scan bus0, print basic information and resource allocation */

    /* go through all possible BDFs and get an endpoint BDF */
    for (bdf = FPCIE_BDF(1, 0, 0); bdf <= FPCIE_BDF(6, 0, 0); bdf += FPCIE_BDF(1, 0, 0))
    {
        FPcieEcamReadConfig32bit(pcie_obj.config.ecam, bdf, FPCIE_CAPABILITY_LIST, &endpoint_flag);
        if (endpoint_flag == 0xffffffff)
        {
            continue; /* not an endpoint BDF */
        }
        break;
    }

    /* do data writing operation */
    display_addr = 0x0; /* default value */
    display_size = PCI_SIZE_8;
    display_length = 0x30;
    write_addr = 0x4;
    write_value = 0x0;

    printf("\n\n\tFind an endpoint device %x:%x:%x\n\tDo data writing operation to it.\n", FPCIE_BUS(bdf), FPCIE_DEV(bdf), FPCIE_FUNC(bdf));
    printf("\n\tBefore config space writing, show part of data:\n");
    FPcieCfgDisplay(&pcie_obj, bdf, display_addr, display_size, display_length);

    if (display_size == PCI_SIZE_8)
    {
        FPcieEcamWriteConfig8bit(pcie_obj.config.ecam, bdf, write_addr, write_value);
    }
    else if (display_size == PCI_SIZE_16)
    {
        FPcieEcamWriteConfig16bit(pcie_obj.config.ecam, bdf, write_addr, write_value);
    }
    else if (display_size == PCI_SIZE_32)
    {
        FPcieEcamWriteConfig32bit(pcie_obj.config.ecam, bdf, write_addr, write_value);
    }

    printf("\n\tAfter config space writing, show part of data:\n");
    FPcieCfgDisplay(&pcie_obj, bdf, display_addr, display_size, display_length);

    /* print message on example run result */
    printf("\n%s@%d: PCIe config write example finish.\r\n", __func__, __LINE__);
    
    return 0;
}
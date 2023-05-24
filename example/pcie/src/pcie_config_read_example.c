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
 * FilePath: pcie_config_read_example.c
 * Date: 2023-05-09 13:26:58
 * LastEditTime: 2023-05-09 17:23:07
 * Description:  This file is for PCIe config space read functions.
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

#include "pcie_config_read_example.h"
/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/
static FPcie pcie_obj;
static s32 bdf;
/* list of PCIe register info */
static struct FPcieRegInfo regs_start[] =
{
    { "vendor ID", PCI_SIZE_16, FPCIE_VENDOR_REG },
    { "device ID", PCI_SIZE_16, FPCIE_DEVICE_ID_REG },
    { "command register ID", PCI_SIZE_16, FPCIE_COMMAND_REG },
    { "status register", PCI_SIZE_16, FPCIE_STATUS_REG },
    { "revision ID", PCI_SIZE_8, FPCI_CLASS_REVISION },
    {},
};

static struct FPcieRegInfo regs_rest[] =
{
    { "sub class code", PCI_SIZE_8, FPCI_CLASS_SUB_CODE },
    { "programming interface", PCI_SIZE_8, FPCIE_CLASS_PROG_REG },
    { "cache line", PCI_SIZE_8, FPCIE_CACHE_LINE_SIZE_REG },
    { "latency time", PCI_SIZE_8, FPCIE_LATENCY_TIMER_REG },
    { "header type", PCI_SIZE_8, FPCIE_HEADER_TYPE_REG },
    { "BIST", PCI_SIZE_8, FPCIE_BIST_REG },
    { "base address 0", PCI_SIZE_32, FPCIE_BASE_ADDRESS_0 },
    {},
};

static struct FPcieRegInfo regs_normal[] =
{
    { "base address 1", PCI_SIZE_32, FPCIE_BASE_ADDRESS_1 },
    { "base address 2", PCI_SIZE_32, FPCIE_BASE_ADDRESS_2 },
    { "base address 3", PCI_SIZE_32, FPCIE_BASE_ADDRESS_3 },
    { "base address 4", PCI_SIZE_32, FPCIE_BASE_ADDRESS_4 },
    { "base address 5", PCI_SIZE_32, FPCIE_BASE_ADDRESS_5 },
    { "cardBus CIS pointer", PCI_SIZE_32, FPCIE_CARDBUS_CIS },
    { "sub system vendor ID", PCI_SIZE_16, FPCIE_SUBSYSTEM_VENDOR_ID },
    { "sub system ID", PCI_SIZE_16, FPCIE_SUBSYSTEM_ID },
    { "expansion ROM base address", PCI_SIZE_32, FPCIE_ROM_ADDRESS },
    { "interrupt line", PCI_SIZE_8, FPCIE_INTERRUPT_LINE_REG },
    { "interrupt pin", PCI_SIZE_8, FPCIE_INTERRUPT_PIN_REG },
    { "min Grant", PCI_SIZE_8, FPCIE_MIN_GNT_REG },
    { "max Latency", PCI_SIZE_8, FPCIE_MAX_LAT_REG },
    {},
};

static struct FPcieRegInfo regs_bridge[] =
{
    { "base address 1", PCI_SIZE_32, FPCIE_BASE_ADDRESS_1 },
    { "primary bus number", PCI_SIZE_8, FPCIE_PRIMARY_BUS_REG },
    { "secondary bus number", PCI_SIZE_8, FPCIE_SECONDARY_BUS_REG },
    { "subordinate bus number", PCI_SIZE_8, FPCIE_SUBORDINATE_BUS_REG },
    { "secondary latency timer", PCI_SIZE_8, FPCIE_SEC_LATENCY_TIMER_REG },
    { "IO base", PCI_SIZE_8, FPCIE_IO_BASE_REG },
    { "IO limit", PCI_SIZE_8, FPCIE_IO_LIMIT_REG },
    { "secondary status", PCI_SIZE_16, FPCIE_SEC_STATUS_REG },
    { "memory base", PCI_SIZE_16, FPCIE_MEMORY_BASE_REG },
    { "memory limit", PCI_SIZE_16, FPCIE_MEMORY_LIMIT_REG },
    { "prefetch memory base", PCI_SIZE_16, FPCIE_PREF_MEMORY_BASE_REG },
    { "prefetch memory limit", PCI_SIZE_16, FPCIE_PREF_MEMORY_LIMIT_REG },
    { "prefetch memory base upper", PCI_SIZE_32, FPCIE_PREF_BASE_UPPER32_REG },
    { "prefetch memory limit upper", PCI_SIZE_32, FPCIE_PREF_LIMIT_UPPER32_REG },
    { "IO base upper 16 bits", PCI_SIZE_16, FPCIE_IO_BASE_UPPER16_REG },
    { "IO limit upper 16 bits", PCI_SIZE_16, FPCIE_IO_LIMIT_UPPER16_REG },
    { "expansion ROM base address", PCI_SIZE_32, FPCIE_ROM_ADDRESS1 },
    { "interrupt line", PCI_SIZE_8, FPCIE_INTERRUPT_LINE_REG },
    { "interrupt pin", PCI_SIZE_8, FPCIE_INTERRUPT_PIN_REG },
    { "bridge control", PCI_SIZE_16, FPCIE_BRIDGE_CONTROL_REG },
    {},
};

static struct FPcieRegInfo regs_cardbus[] =
{
    { "capabilities", PCI_SIZE_8, FPCI_CB_CAPABILITY_LIST },
    { "secondary status", PCI_SIZE_16, FPCI_CB_SEC_STATUS },
    { "primary bus number", PCI_SIZE_8, FPCI_CB_PRIMARY_BUS },
    { "CardBus number", PCI_SIZE_8, FPCI_CB_CARD_BUS },
    { "subordinate bus number", PCI_SIZE_8, FPCI_CB_SUBORDINATE_BUS },
    { "CardBus latency timer", PCI_SIZE_8, FPCI_CB_LATENCY_TIMER },
    { "CardBus memory base 0", PCI_SIZE_32, FPCI_CB_MEMORY_BASE_0 },
    { "CardBus memory limit 0", PCI_SIZE_32, FPCI_CB_MEMORY_LIMIT_0 },
    { "CardBus memory base 1", PCI_SIZE_32, FPCI_CB_MEMORY_BASE_1 },
    { "CardBus memory limit 1", PCI_SIZE_32, FPCI_CB_MEMORY_LIMIT_1 },
    { "CardBus IO base 0", PCI_SIZE_16, FPCI_CB_IO_BASE_0 },
    { "CardBus IO base high 0", PCI_SIZE_16, FPCI_CB_IO_BASE_0_HI },
    { "CardBus IO limit 0", PCI_SIZE_16, FPCI_CB_IO_LIMIT_0 },
    { "CardBus IO limit high 0", PCI_SIZE_16, FPCI_CB_IO_LIMIT_0_HI },
    { "CardBus IO base 1", PCI_SIZE_16, FPCI_CB_IO_BASE_1 },
    { "CardBus IO base high 1", PCI_SIZE_16, FPCI_CB_IO_BASE_1_HI },
    { "CardBus IO limit 1", PCI_SIZE_16, FPCI_CB_IO_LIMIT_1 },
    { "CardBus IO limit high 1", PCI_SIZE_16, FPCI_CB_IO_LIMIT_1_HI },
    { "interrupt line", PCI_SIZE_8, FPCIE_INTERRUPT_LINE_REG },
    { "interrupt pin", PCI_SIZE_8, FPCIE_INTERRUPT_PIN_REG },
    { "bridge control", PCI_SIZE_16, FPCI_CB_BRIDGE_CONTROL },
    { "subvendor ID", PCI_SIZE_16, FPCI_CB_SUBSYSTEM_VENDOR_ID },
    { "subdevice ID", PCI_SIZE_16, FPCI_CB_SUBSYSTEM_ID },
    { "PC Card 16bit base address", PCI_SIZE_32, FPCI_CB_LEGACY_MODE_BASE },
    {},
};

static struct FPcieCapabilityInfo capability_list[] =
{
    { FPCI_CAP_LIST_ID, "Capability ID"},
    { FPCI_CAP_ID_PM, "Power Management"},
    { FPCI_CAP_ID_AGP, "Accelerated Graphics Port"},
    { FPCI_CAP_ID_VPD, "Vital Product Data"},
    { FPCI_CAP_ID_SLOTID, "Slot Identification"},
    { FPCI_CAP_ID_MSI, "Message Signalled Interrupts"},
    { FPCI_CAP_ID_CHSWP, "CompactPCI HotSwap"},
    { FPCI_CAP_ID_PCIX, "PCI-X "},
    { FPCI_CAP_ID_HT, "HyperTransport"},
    { FPCI_CAP_ID_VNDR, "Vendor-Specific"},
    { FPCI_CAP_ID_DBG, "Debug port"},
    { FPCI_CAP_ID_CCRC, "CompactPCI Central Resource Control"},
    { FPCI_CAP_ID_SHPC, "PCI Standard Hot-Plug Controller"},
    { FPCI_CAP_ID_SSVID, "Bridge subsystem vendor/device ID"},
    { FPCI_CAP_ID_AGP3, "AGP Target PCI-PCI bridge"},
    { FPCI_CAP_ID_SECDEV, "Secure Device"},
    { FPCI_CAP_ID_EXP, "PCI Express"},
    { FPCI_CAP_ID_MSIX, "MSI-X"},
    { FPCI_CAP_ID_SATA, "SATA Data/Index Conf."},
    { FPCI_CAP_ID_AF, "PCI Advanced Features"},
    { FPCI_CAP_ID_EA, "PCI Enhanced Allocation"},
    {},
};

static struct FPcieCapabilityInfo extend_capability_list[] =
{
    { FPCI_EXT_CAP_ID_ERR, "Advanced Error Reporting"},
    { FPCI_EXT_CAP_ID_VC, "Virtual Channel Capability"},
    { FPCI_EXT_CAP_ID_DSN, "Device Serial Number"},
    { FPCI_EXT_CAP_ID_PWR, "Power Budgeting"},
    { FPCI_EXT_CAP_ID_RCLD, "Root Complex Link Declaration"},
    { FPCI_EXT_CAP_ID_RCILC, "Root Complex Internal Link Control"},
    { FPCI_EXT_CAP_ID_RCEC, "Root Complex Event Collector"},
    { FPCI_EXT_CAP_ID_MFVC, "Multi-Function VC Capability"},
    { FPCI_EXT_CAP_ID_VC9, "same as _VC "},
    { FPCI_EXT_CAP_ID_RCRB, "Root Complex RB?"},
    { FPCI_EXT_CAP_ID_VNDR, "Vendor-Specific"},
    { FPCI_EXT_CAP_ID_CAC, "Config Access - obsolete"},
    { FPCI_EXT_CAP_ID_ACS, "Access Control Services"},
    { FPCI_EXT_CAP_ID_ARI, "Alternate Routing ID"},
    { FPCI_EXT_CAP_ID_ATS, "Address Translation Services"},
    { FPCI_EXT_CAP_ID_SRIOV, "Single Root I/O Virtualization"},
    { FPCI_EXT_CAP_ID_MRIOV, "Multi Root I/O Virtualization"},
    { FPCI_EXT_CAP_ID_MCAST, "Multicast"},
    { FPCI_EXT_CAP_ID_PRI, "Page Request Interface"},
    { FPCI_EXT_CAP_ID_AMD_XXX, "Reserved for AMD"},
    { FPCI_EXT_CAP_ID_REBAR, "Resizable BAR"},
    { FPCI_EXT_CAP_ID_DPA, "Dynamic Power Allocation"},
    { FPCI_EXT_CAP_ID_TPH, "TPH Requester"},
    { FPCI_EXT_CAP_ID_LTR, "Latency Tolerance Reporting"},
    { FPCI_EXT_CAP_ID_SECPCI, "Secondary PCIe Capability"},
    { FPCI_EXT_CAP_ID_PMUX, "Protocol Multiplexing"},
    { FPCI_EXT_CAP_ID_PASID, "Process Address Space ID"},
    { FPCI_EXT_CAP_ID_DPC, "Downstream Port Containment"},
    { FPCI_EXT_CAP_ID_L1SS, "L1 PM Substates"},
    { FPCI_EXT_CAP_ID_PTM, "Precision Time Measurement"},
    {},
};
/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/************************** Function *****************************************/
static int FPcieByteSize(enum pci_size_t size)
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

static void FPcieShowRegs(FPcie *instance_p, u32 bdf, struct FPcieRegInfo *regs)
{
    u8  val_8 = 0;
    u16 val_16 = 0;
    u32 val_32 = 0;
    u32 val;

    for (; regs->name; regs++)
    {

        if (regs->size == PCI_SIZE_8)
        {
            FPcieEcamReadConfig8bit(instance_p->config.ecam, bdf, regs->offset, &val_8);
            val = val_8;
        }
        else if (regs->size == PCI_SIZE_16)
        {
            FPcieEcamReadConfig16bit(instance_p->config.ecam, bdf, regs->offset, &val_16);
            val = val_16;
        }
        else if (regs->size == PCI_SIZE_32)
        {
            FPcieEcamReadConfig32bit(instance_p->config.ecam, bdf, regs->offset, &val_32);
            val = val_32;
        }
        else
        {
            printf("Read pci_size failed.\n");
            return;
        }

        printf("\t%s =%*s%#.*lx\n", regs->name,
               (int)(28 - strlen(regs->name)), "",
               FPcieByteSize(regs->size) * 2, val);
    }
}

static void FPcieHeaderShow(FPcie *instance_p, u32 bdf)
{
    u8 class;
    u8 header_type;

    FPcieEcamReadConfig8bit(instance_p->config.ecam, bdf, FPCIE_CLASS_CODE_REG, &class);
    FPcieEcamReadConfig8bit(instance_p->config.ecam, bdf, FPCIE_HEADER_TYPE_REG, &header_type);

    if ((header_type & 0x03) != FPCIE_HEADER_TYPE_NORMAL && 
        (header_type & 0x03) != FPCIE_HEADER_TYPE_BRIDGE && 
        (header_type & 0x03) != FPCIE_HEADER_TYPE_CARDBUS)
    {
        return;
    }
    else 
    {
        printf("\n\n\tFind an endpoint device %x:%x:%x\n\tHeader info:", FPCIE_BUS(bdf), FPCIE_DEV(bdf), FPCIE_FUNC(bdf));
        FPcieShowRegs(instance_p, bdf, regs_start);
        printf("\tClass code =                  0x%.2x (%s)\n", (int)class, FPcieClassStr(class));
        FPcieShowRegs(instance_p, bdf, regs_rest);

        switch (header_type & 0x03)
        {
            case FPCIE_HEADER_TYPE_NORMAL:  /* "normal" PCI device */
                FPcieShowRegs(instance_p, bdf, regs_normal);
                break;

            case FPCIE_HEADER_TYPE_BRIDGE:  /* PCI-to-PCI bridge */
                FPcieShowRegs(instance_p, bdf, regs_bridge);
                break;

            case FPCIE_HEADER_TYPE_CARDBUS: /* PCI-to-CardBus bridge */
                FPcieShowRegs(instance_p, bdf, regs_cardbus);
                break;
        }
    }
}

static void FPcieScanAllCapability(FPcie *instance_p, u32 bdf, u32 cid_type, struct FPcieCapabilityInfo *cap_list)
{   
    u32 cid;
    u32 cid_offset;
    u32 reg_value;
    u32 next_cap_offset;
    struct FPcieCapabilityInfo *c_list;

    /* serach in PCIe configuration space */
    FPcieEcamReadConfig32bit(instance_p->config.ecam, bdf, FPCIE_CAPABILITY_LIST, &reg_value);
    if (reg_value == 0xffffffff)
    {
        return;
    }
    
    if (cid_type == PCIE_CAP)
    {
        next_cap_offset = (reg_value & 0xff);
        printf("\n\n\tPcie capability:\n");
        while (next_cap_offset)
        {
            FPcieEcamReadConfig32bit(instance_p->config.ecam, bdf, next_cap_offset, &reg_value);

            cid = reg_value & 0xff; /* capability ID */
            cid_offset = next_cap_offset; /* capability offset */

            next_cap_offset = ((reg_value >> 8) & 0xff);

            c_list = cap_list;
            for (; c_list->name; c_list++)
            {
                if (c_list->cid == cid)
                {
                    printf("	%s %*s", c_list->name, (int)(36 - strlen(c_list->name)), "");
                }
            }
            printf("	cid = 0x%x\n", cid);
        }
    }
    else if (cid_type == PCIE_ECAP)
    {
        /* serach in PCIe extended configuration space */
        next_cap_offset = FPCIE_ECAP_START;
        printf("\n\n\tPcie extend capability:\n");
        while (next_cap_offset)
        {
            FPcieEcamReadConfig32bit(instance_p->config.ecam, bdf, next_cap_offset, &reg_value);

            cid = reg_value & 0xffff;
            cid_offset = next_cap_offset;

            next_cap_offset = ((reg_value >> 20) & 0xfff);

            c_list = cap_list;
            for (; c_list->name; c_list++)
            {
                if (c_list->cid == cid)
                {
                    printf("	%s %*s", c_list->name, (int)(36 - strlen(c_list->name)), "");
                }
            }
            printf("	cid = 0x%x\n", cid);
        }
    }
}

/* function of PCIe config space read example */
int FPcieConfigReadExample(void)
{
    /* PCIe probe */
    FPcieCfgInitialize(&pcie_obj, FPcieLookupConfig(FPCIE0_ID)); /* load base addr information of MMIO and IO space */
    printf("\n\tPCI:\n");
    printf("\tB:D:F\t\t\tVID:PID\t\t\tparent_BDF\t\t\tclass_code\n");
    FPcieScanBus(&pcie_obj, 0, 0xffffffff); /* scan bus0 and print BDF information of found devices */

    /* show header and function capability of an endpoint */
    /* we will go through all possible BDFs */
    for (bdf = FPCIE_BDF(1, 0, 0); bdf <= FPCIE_BDF(6, 0, 0); bdf += FPCIE_BDF(1, 0, 0))
    {
        FPcieHeaderShow(&pcie_obj, bdf);
        FPcieScanAllCapability(&pcie_obj, bdf, PCIE_CAP, (struct FPcieCapabilityInfo *)&capability_list);
        FPcieScanAllCapability(&pcie_obj, bdf, PCIE_ECAP, (struct FPcieCapabilityInfo *)&extend_capability_list);
    }

    /* print message on example run result */
    printf("\n%s@%d: PCIe config space read example finish.\r\n", __func__, __LINE__);

    return 0;
}
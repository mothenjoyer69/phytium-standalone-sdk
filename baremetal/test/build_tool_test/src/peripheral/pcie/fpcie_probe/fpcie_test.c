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
 * FilePath: fpcie_test.c
 * Date: 2022-08-10 14:55:11
 * LastEditTime: 2022-08-20 17:45:44
 * Description: This file is for pcie function test.
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   huanghe  2022/8/20   init commit
 */

#include "fpcie.h"
#include "fpcie_common.h"
#include "shell.h"
#include "string.h"
#include "stdio.h"
#include "strto.h"

FPcie pcie_obj = {0};

struct FPcieRegInfo
{
    const char *name;
    enum pci_size_t size;
    u8 offset;
};

struct FPcieCapabilityInfo
{
    u8 cid;
    const char *name;
};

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

int CmdGetDataSize(char *arg, int default_size)
{
    /* Check for a size specification .b, .w or .l.
     */
    int len = strlen(arg);
    if ((len >= 2) && (arg[len - 2] == '.'))
    {
        switch (arg[len - 1])
        {
            case 'b':
                return 1;
            case 'w':
                return 2;
            case 'l':
                return 4;
            case 's':
                return -2;
            default:
                return -1;
        }
    }
    return default_size;
}


int FPcieFieldWidth(enum pci_size_t size)
{
    return FPcieByteSize(size) * 2;
}

static int FPcieCfgDisplay(FPcie *instance_p, u32 bdf, u32 addr,
                           enum pci_size_t size, u32 length)
{
#define DISP_LINE_LEN   16
    u32 i, nbytes, linebytes;
    int byte_size;

    u8 b;
    u16 w;
    u32 l;

    byte_size = FPcieByteSize(size);
    if (length == 0)
    {
        length = 0x40 / byte_size;    /* Standard PCI config space */
    }

    /* Print the lines.
     * once, and all accesses are with the specified bus width.
     */
    nbytes = length * byte_size;
    do
    {
        printf("%08lx:", addr);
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

    return 0;
}

void FPcieShowRegs(FPcie *instance_p, u32 bdf, struct FPcieRegInfo *regs)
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

        printf("  %s =%*s%#.*lx\n", regs->name,
               (int)(28 - strlen(regs->name)), "",
               FPcieFieldWidth(regs->size), val);
    }

}

struct FPcieRegInfo regs_start[] =
{
    { "vendor ID", PCI_SIZE_16, FPCIE_VENDOR_REG },
    { "device ID", PCI_SIZE_16, FPCIE_DEVICE_ID_REG },
    { "command register ID", PCI_SIZE_16, FPCIE_COMMAND_REG },
    { "status register", PCI_SIZE_16, FPCIE_STATUS_REG },
    { "revision ID", PCI_SIZE_8, FPCI_CLASS_REVISION },
    {},
};

struct FPcieRegInfo regs_rest[] =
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

struct FPcieRegInfo regs_normal[] =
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

struct FPcieRegInfo regs_bridge[] =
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

struct FPcieRegInfo regs_cardbus[] =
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

struct FPcieCapabilityInfo capability_list[] =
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

struct FPcieCapabilityInfo extend_capability_list[] =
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

u32 FPcieScanAllCapability(FPcie *instance_p, u32 bdf, u32 cid_type, struct FPcieCapabilityInfo *cap_list)
{

    u32 cid_offset;
    u32 reg_value;
    u32 next_cap_offset;
    u32 cid;
    //u32 ret;
    struct FPcieCapabilityInfo *c_list;

    if (cid_type == PCIE_CAP)
    {

        /* Serach in PCIe configuration space */
        FPcieEcamReadConfig32bit(instance_p->config.ecam, bdf, FPCIE_CAPABILITY_LIST, &reg_value);
        if (reg_value == 0xffffffff)
        {
            return -1;
        }

        next_cap_offset = (reg_value & 0xff);
        printf("Pcie capability:\n");
        while (next_cap_offset)
        {
            FPcieEcamReadConfig32bit(instance_p->config.ecam, bdf, next_cap_offset, &reg_value);

            cid = reg_value & 0xff;       //capability ID
            cid_offset = next_cap_offset;     //capability offset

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

        /* Serach in PCIe extended configuration space */
        next_cap_offset = FPCIE_ECAP_START;
        printf("Pcie extend capability:\n");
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

    /* The capability was not found */
    return -1;
}


/**
 * pci_header_show() - Show the header of the specified PCI device.
 *
 * @dev: Bus+Device+Function number
 */
void FPcieHeaderShow(FPcie *instance_p, u32 bdf)
{
    u8 class;
    u8 header_type;

    FPcieEcamReadConfig8bit(instance_p->config.ecam, bdf, FPCIE_CLASS_CODE_REG, &class);
    FPcieEcamReadConfig8bit(instance_p->config.ecam, bdf, FPCIE_HEADER_TYPE_REG, &header_type);

    FPcieShowRegs(instance_p, bdf, regs_start);
    printf("  Class code =                  0x%.2x (%s)\n", (int)class,
           FPcieClassStr(class));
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

        default:
            printf("Unknown header.\n");
            break;
    }
}

/**
 * get_pci_dev() - Convert the "bus.device.function" identifier into a number
 *
 * @name: Device string in the form "bus.device.function" where each is in hex
 * @return encoded pci_dev_t or -1 if the string was invalid
 */
static s32 GetPciDev(char *name)
{
    char cnum[12];
    int len, i, iold, n;
    int bdfs[3] = {0, 0, 0};

    len = strlen(name);
    if (len > 8)
    {
        return -1;
    }
    for (i = 0, iold = 0, n = 0; i < len; i++)
    {
        if (name[i] == '.')
        {
            memcpy(cnum, &name[iold], i - iold);
            cnum[i - iold] = '\0';
            bdfs[n++] = simple_strtoul(cnum, NULL, 16);
            iold = i + 1;
        }
    }
    strcpy(cnum, &name[iold]);
    if (n == 0)
    {
        n = 1;
    }
    bdfs[n] = simple_strtoul(cnum, NULL, 16);

    return FPCIE_BDF(bdfs[0], bdfs[1], bdfs[2]);
}

void FPcieInit()
{
    //第一步初始化pcie_obj这个实例，初始化mem，io资源成员
    FPcieCfgInitialize(&pcie_obj, FPcieLookupConfig(FPCIE0_ID));
    printf("\n");
    printf("	PCI:\n");
    printf("	B:D:F			VID:PID			parent_BDF			class_code\n");
    FPcieScanBus(&pcie_obj, 0, 0xffffffff);
}

static void FPcieUsage()
{
    printf("Usage:\r\n");
    printf("    pcie probe\r\n");
    printf("        -- Enumerate PCI buses\r\n");
    printf("    pcie header b.d.f\r\n");
    printf("        -- show header of PCI device 'bus.device.function'\r\n");
    printf("    pcie capability b.d.f\r\n");
    printf("        -- show capability of PCI device 'bus.device.function\r\n");
    printf("    pcie display [.b, .w, .l] b.d.f [address] [count]\r\n");
    printf("        -- display PCI configuration space\r\n");
    printf("    pcie write [.b, .w, .l] b.d.f address value\r\n");
    printf("        -- write to CFG address\r\n");

}

static int FPcieCmdEntry(int argc, char *argv[])
{
    u32 addr = 0, value = 0, cmd_size = 0;
    enum pci_size_t size = PCI_SIZE_32;
    int ret = 0;
    char cmd = 's';
    s32 bdf;

    if (argc < 2)
    {
        FPcieUsage();
        return -1;
    }


    if (argc > 1)
    {
        cmd = argv[1][0];
    }

    /* 第一个case，提取共同需要的参数 */
    switch (cmd)
    {
        case 'd':       /* display */
        case 'w':       /* write */
            /* Check for a size specification. */
            cmd_size = CmdGetDataSize(argv[2], 4);
            size = (cmd_size == 4) ? PCI_SIZE_32 : cmd_size - 1;
            if (argc > 4)
            {
                addr = simple_strtoul(argv[4], NULL, 16);
            }
            if (argc > 5)
            {
                value = simple_strtoul(argv[5], NULL, 16);
            }
            break;
        case 'h':
        case 'c':       /* capability scan */
            if (pcie_obj.is_scaned == 0)    //display,write,header指令都必须在pcie probe之后执行
            {
                printf("Probe the pcie first !\r\n") ;
                return -1;
            }
            if (argc < 3)
            {
                goto usage;
            }
            bdf = GetPciDev(argv[2]);
            printf("bdf = %x.%x.%x\n", FPCIE_BUS(bdf), FPCIE_DEV(bdf), FPCIE_FUNC(bdf));

            break;
        default:
            break;
    }


    if (!strcmp(argv[1], "probe"))
    {
        FPcieInit() ;
    }
    else if (!strcmp(argv[1], "header"))
    {
        if (argc < 3)
        {
            FPcieUsage();
            return -1;
        }

        FPcieHeaderShow(&pcie_obj, bdf);
    }
    else if (!strcmp(argv[1], "display"))
    {
        if (argc < 6)
        {
            FPcieUsage();
            return -1;
        }

        bdf = GetPciDev(argv[3]);
        printf("bdf = %x.%x.%x\n", FPCIE_BUS(bdf), FPCIE_DEV(bdf), FPCIE_FUNC(bdf));

        return FPcieCfgDisplay(&pcie_obj, bdf, addr, size, value);
    }
    else if (!strcmp(argv[1], "write"))
    {
        if (argc < 6)
        {
            FPcieUsage();
            return -1;
        }
        bdf = GetPciDev(argv[3]);
        printf("bdf = %x.%x.%x\n", FPCIE_BUS(bdf), FPCIE_DEV(bdf), FPCIE_FUNC(bdf));
        if (size == PCI_SIZE_8)
        {
            FPcieEcamWriteConfig8bit(pcie_obj.config.ecam, bdf, addr, value);
        }
        else if (size == PCI_SIZE_16)
        {
            FPcieEcamWriteConfig16bit(pcie_obj.config.ecam, bdf, addr, value);
        }
        else if (size == PCI_SIZE_32)
        {
            FPcieEcamWriteConfig32bit(pcie_obj.config.ecam, bdf, addr, value);
        }
    }
    else if (!strcmp(argv[1], "capability"))
    {
        FPcieScanAllCapability(&pcie_obj, bdf, PCIE_CAP, (struct FPcieCapabilityInfo *)&capability_list);
        FPcieScanAllCapability(&pcie_obj, bdf, PCIE_ECAP, (struct FPcieCapabilityInfo *)&extend_capability_list);
    }


    return ret ;
usage:
    return -1;
}

SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), pcie, FPcieCmdEntry, test pcie driver);

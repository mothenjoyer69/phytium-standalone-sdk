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
 * FilePath: fxhci_pcie.c
 * Date: 2022-02-11 13:33:09
 * LastEditTime: 2022-02-17 17:51:09
 * Description:  This files is for probe and use XHCI in PCIe bus
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   Zhugengyu  2022/2/7	init commit
 */

/***************************** Include Files *********************************/
#include "ft_debug.h"
#include "parameters.h"
#include "interrupt.h"

#include "fusb_private.h"
#include "fxhci_pcie.h"
#include "fxhci.h"

/************************** Constant Definitions *****************************/
#define FUSB_XHCI_PCIE_BAR_NUM    0
#define FUSB_XHCI_PCIE_BUS_ID     3
#define FUSB_XHCI_PCIE_DEV_CLASS  0xc03

/** @name PCi Configuration Register Map
 *
 * Register offsets from the base address of an SD device.
 * @{
 */
#define FXHCI_PCI_VENDOR_ID_OFFSET          0x0
#define FXHCI_PCI_DEVICE_ID_OFFSET          0x2
#define FXHCI_PCI_COMMAND_OFFSET            0x4
#define FXHCI_PCI_STATUS_OFFSET             0x6
#define FXHCI_PCI_REVISION_ID_OFFSET        0x8
#define FXHCI_PCI_CLASS_CODE_OFFSET         0x9
#define FXHCI_PCI_BAR0_OFFSET               0x10
#define FXHCI_PCI_BAR1_OFFSET               0x14

#define FXHCI_PCI_CLASS_CODE_PI_GET(x)      FUSB_REG32_GET_BITS(x, 7, 0)
    #define FXHCI_PCI_CLASS_CODE_USB3       0x30
#define FXHCI_PCI_CLASS_CODE_SCC_GET(x)     FUSB_REG32_GET_BITS(x, 15, 8)
#define FXHCI_PCI_CLASS_CODE_BASEC_GET(x)   FUSB_REG32_GET_BITS(x, 23, 16)

/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/
#define FUSB_DEBUG_TAG "FUSB3_PCIE"
#define FUSB_ERROR(format, ...)   FT_DEBUG_PRINT_E(FUSB_DEBUG_TAG, format, ##__VA_ARGS__)
#define FUSB_WARN(format, ...)    FT_DEBUG_PRINT_W(FUSB_DEBUG_TAG, format, ##__VA_ARGS__)
#define FUSB_INFO(format, ...)    FT_DEBUG_PRINT_I(FUSB_DEBUG_TAG, format, ##__VA_ARGS__)
#define FUSB_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FUSB_DEBUG_TAG, format, ##__VA_ARGS__)

static inline u32 FUsbGetPcieClassCode(u32 pi, u32 scc, u32 basec)
{
    return FUSB_REG32_SET_BITS(pi, 7, 0) | FUSB_REG32_SET_BITS(scc, 15, 8) | FUSB_REG32_SET_BITS(basec, 23, 16);
}

#define FUSB_XHCI_CLASS_CODE    FUsbGetPcieClassCode(0x30, 0x03, 0x0c)

/************************** Function Prototypes ******************************/

/************************** Variable Definitions *****************************/

/*****************************************************************************/
static void FXhciSwitchPowerPorts(FUsb *instance, u32 pcie_dev)
{
    FT_ASSERTNONERETURN(instance);
    u32 reg_val;

    return;
}

FUsbHc *FXhciPcieCreate(FUsb *instance, u32 pcie_dev)
{
    FT_ASSERTNONERETURN(instance);
    FUsbHc *host = NULL;
    u32 reg_addr;

    reg_addr = FUsbPcieReadConfig32(instance, pcie_dev, FXHCI_PCI_BAR0_OFFSET);
    if (FUsbPcieReadConfig32(instance, pcie_dev, FXHCI_PCI_BAR1_OFFSET) > 0)
    {
        FUSB_ERROR("64 bit addressing is not support BAR0: 0x%lx, BAR1: 0x%lx !!!", 
                  FUsbPcieReadConfig32(instance, pcie_dev, FXHCI_PCI_BAR0_OFFSET),
                  FUsbPcieReadConfig32(instance, pcie_dev, FXHCI_PCI_BAR1_OFFSET));
        return host;
    }

    FUSB_INFO("Bar address: 0x%lx", FUsbGetPcieBarAddr(instance, pcie_dev));
    host = FXhciHcInit(instance, FUsbGetPcieBarAddr(instance, pcie_dev));

    if (NULL != host)
    {
        FXhciSwitchPowerPorts(instance, pcie_dev);
    }

    return host;
}

FError FUsbEnumPcieDevice(FUsb *instance)
{
    FT_ASSERTNONERETURN(instance);
    FError ret = FUSB_SUCCESS;
    u32 vendor_id = 0x1912;
    u32 device_id = 0x0014;
    u32 bus_id = FUSB_XHCI_PCIE_BUS_ID;
    u32 bus_num = 0;
    u32 bar_num = FUSB_XHCI_PCIE_BAR_NUM;
    u32 dev_num = 0;
    u32 device = 0;
    u32 function = 0;
    uintptr bar_addr = 0;

    FPcie *pcie = instance->pcie_instance;
    FUsbPcieInfo *pcie_info;

    ret = FPcieCfgInitialize(pcie, FPcieLookupConfig(FT_PCIE0_ID));
    if (FT_SUCCESS != ret)
    {
        return ret;
    }

    FPcieFetchDeviceInBus(pcie, bus_num);

    dev_num = FPcieFindDeviceNum(pcie, bus_num, vendor_id, device_id);
    FUSB_INFO("Device num: %d", dev_num);

    ret = FPcieGetBusDeviceBarInfo(pcie, bus_id, vendor_id, device_id, bar_num,
                                   &device, &function, &bar_addr);
    if (FT_SUCCESS != ret)
    {
        return ret;
    }

    pcie_info = (FUsbPcieInfo *)instance->pcie_info[0];
    pcie_info->device = device;
    pcie_info->function = function;
    pcie_info->bar_addr = bar_addr;
    return ret;
}

FError FUsbScanPcieBus(FUsb *instance)
{
    FT_ASSERTNONERETURN(instance);
    FError ret = FUSB_SUCCESS;
    const u32 class_code = FUSB_XHCI_CLASS_CODE;
    const u32 bus_id = FUSB_XHCI_PCIE_BUS_ID;
    const u32 bar_num = FUSB_XHCI_PCIE_BAR_NUM;
    FPcieSearchFunNode search_nodes[FUSB_MAX_CTRL_NUM] = {0};
    u32 dev_idx;
    u32 device = 0;
    u32 function = 0;
    uintptr bar_addr = 0;
    u16 pci_command;
    u32 prog_if = 0;
    u32 dev_num = 0;

    FPcie *pcie = instance->pcie_instance;
    FUsbPcieInfo *pcie_info;

    ret = FPcieCfgInitialize(pcie, FPcieLookupConfig(FT_PCIE0_ID));
    if (FT_SUCCESS != ret)
    {
        return ret;
    }

    FPcieFetchDeviceInBus(pcie, 0);

    dev_num = FPcieSearchFunByClass(pcie, class_code, search_nodes, FUSB_MAX_CTRL_NUM);
    for (dev_idx = 0; dev_idx < dev_num; dev_idx++)
    {
        FUSB_INFO("vender_id: 0x%x device_id: 0x%x, bus_num: 0x%x, dev_num: 0x%x, fun_num: 0x%x, class_code: 0x%x",
                  search_nodes[dev_idx].vender_id,
                  search_nodes[dev_idx].device_id,
                  search_nodes[dev_idx].bus_num,
                  search_nodes[dev_idx].dev_num,
                  search_nodes[dev_idx].fun_num,
                  search_nodes[dev_idx].class_code);
        prog_if = FXHCI_PCI_CLASS_CODE_PI_GET(search_nodes[dev_idx].class_code);
        if (FXHCI_PCI_CLASS_CODE_USB3 == prog_if)
        {
            FUSB_INFO("USB 3.0(XHCI) found !!!");
            ret = FPcieGetBusDeviceBarInfo(pcie, bus_id, 
                                           search_nodes[dev_idx].vender_id, 
                                           search_nodes[dev_idx].device_id, 
                                           bar_num,
                                           &device, &function, &bar_addr); 
            
            if (0x0 == bar_addr)
            {
                ret = FUSB_ERR_NON_INSTANCE;
                FUSB_ERROR("Bar address: 0x%lx", bar_addr);
                break;
            }

            /* save pcie device info */
            pcie_info = (FUsbPcieInfo *)instance->pcie_info[dev_idx];
            pcie_info->device = device;
            pcie_info->function = function;
            pcie_info->bar_addr = bar_addr;
            pcie_info->dev_found = TRUE;
            FUSB_INFO("@%p, Device: %d, Function: %d Bar address: 0x%lx", 
                        pcie_info, pcie_info->device, pcie_info->function, pcie_info->bar_addr);

            pci_command = FUsbPcieReadConfig16(instance, dev_idx, FPCIE_COMMAND_REG);
            pci_command |= FPCIE_COMMAND_MASTER;
            FUsbPcieWriteConfig16(instance, dev_idx, FPCIE_COMMAND_REG, pci_command);

            /* create usb hc instance, which will be add as the head of hc list */
            if (NULL == FXhciPcieCreate(instance, dev_idx))
            {
                FUSB_ERROR("create Hc @0x%lx failed !!!", pcie_info->bar_addr);
            }
        }
    }

    return ret;    
}

u8 FUsbPcieReadConfig8(FUsb *instance, u32 pcie_dev_num, u16 reg)
{
    FT_ASSERTNONERETURN(instance && instance->pcie_instance);
    FPcie *pcie = instance->pcie_instance;
    FUsbPcieInfo *pcie_info = (FUsbPcieInfo *)instance->pcie_info[pcie_dev_num];
    if (FALSE == pcie_info->dev_found)
    {
        FUSB_ERROR("Device need to be enmurated first !!!");
        FT_ASSERTNONERETURN(0);
    }

    u32 pcie_bdf = FPCIE_BDF(FUSB_XHCI_PCIE_BUS_ID, 
                            pcie_info->device,
                            pcie_info->function);
    u8 reg_val = 0;
    FError ret;

    FPcieEcamReadConfig8bit(pcie->config.ecam, pcie_bdf, reg, &reg_val);
    return reg_val;
}

u16 FUsbPcieReadConfig16(FUsb *instance, u32 pcie_dev_num, u16 reg)
{
    FT_ASSERTNONERETURN(instance && instance->pcie_instance);
    FPcie *pcie = instance->pcie_instance;
    FUsbPcieInfo *pcie_info = (FUsbPcieInfo *)instance->pcie_info[pcie_dev_num];
    if (FALSE == pcie_info->dev_found)
    {
        FUSB_ERROR("Device need to be enmurated first !!!");
        FT_ASSERTNONERETURN(0);
    }
    u32 pcie_bdf = FPCIE_BDF(FUSB_XHCI_PCIE_BUS_ID, 
                            pcie_info->device,
                            pcie_info->function);
    u16 reg_val = 0;
    FError ret;

    FPcieEcamReadConfig16bit(pcie->config.ecam, pcie_bdf, reg, &reg_val);
    return reg_val;
}

u32 FUsbPcieReadConfig32(FUsb *instance, u32 pcie_dev_num, u16 reg)
{
    FT_ASSERTNONERETURN(instance && instance->pcie_instance);
    FPcie *pcie = instance->pcie_instance;
    FUsbPcieInfo *pcie_info = (FUsbPcieInfo *)instance->pcie_info[pcie_dev_num];
    if (FALSE == pcie_info->dev_found)
    {
        FUSB_ERROR("Device need to be enmurated first !!!");
        FT_ASSERTNONERETURN(0);
    }
    u32 pcie_bdf = FPCIE_BDF(FUSB_XHCI_PCIE_BUS_ID, 
                            pcie_info->device,
                            pcie_info->function);
    u32 reg_val = 0;
    FError ret;

    FPcieEcamReadConfig32bit(pcie->config.ecam, pcie_bdf, reg, &reg_val);
    return reg_val;
}

void FUsbPcieWriteConfig8(FUsb *instance, u32 pcie_dev_num, u16 reg, u8 val)
{
    FT_ASSERTNONERETURN(instance && instance->pcie_instance);
    FPcie *pcie = instance->pcie_instance;
    FUsbPcieInfo *pcie_info = (FUsbPcieInfo *)instance->pcie_info[pcie_dev_num];
    if (FALSE == pcie_info->dev_found)
    {
        FUSB_ERROR("Device need to be enmurated first !!!");
        FT_ASSERTNONERETURN(0);
    }
    u32 pcie_bdf = FPCIE_BDF(FUSB_XHCI_PCIE_BUS_ID, 
                            pcie_info->device,
                            pcie_info->function);    
    FPcieEcamWriteConfig8bit(pcie->config.ecam, pcie_bdf, reg, val);
}

void FUsbPcieWriteConfig16(FUsb *instance, u32 pcie_dev_num, u16 reg, u16 val)
{
    FT_ASSERTNONERETURN(instance && instance->pcie_instance);
    FPcie *pcie = instance->pcie_instance;
    FUsbPcieInfo *pcie_info = (FUsbPcieInfo *)instance->pcie_info[pcie_dev_num];
    if (FALSE == pcie_info->dev_found)
    {
        FUSB_ERROR("Device need to be enmurated first !!!");
        FT_ASSERTNONERETURN(0);
    }
    u32 pcie_bdf = FPCIE_BDF(FUSB_XHCI_PCIE_BUS_ID, 
                            pcie_info->device,
                            pcie_info->function);    
    FPcieEcamWriteConfig16bit(pcie->config.ecam, pcie_bdf, reg, val);
}

void FUsbPcieWriteConfig32(FUsb *instance, u32 pcie_dev_num, u16 reg, u32 val)
{
    FT_ASSERTNONERETURN(instance && instance->pcie_instance);
    FPcie *pcie = instance->pcie_instance;
    FUsbPcieInfo *pcie_info = (FUsbPcieInfo *)instance->pcie_info[pcie_dev_num];
    if (FALSE == pcie_info->dev_found)
    {
        FUSB_ERROR("Device need to be enmurated first !!!");
        FT_ASSERTNONERETURN(0);
    }
    u32 pcie_bdf = FPCIE_BDF(FUSB_XHCI_PCIE_BUS_ID, 
                             pcie_info->device,
                             pcie_info->function);    
    FPcieEcamWriteConfig32bit(pcie->config.ecam, pcie_bdf, reg, val);
}
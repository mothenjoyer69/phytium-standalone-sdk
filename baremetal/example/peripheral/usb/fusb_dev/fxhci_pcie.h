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
 * FilePath: fxhci_pcie.h
 * Date: 2022-02-11 13:33:09
 * LastEditTime: 2022-02-17 17:51:26
 * Description:  This files is for probe and use XHCI in PCIe bus
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   Zhugengyu  2022/2/7	init commit
 */

#ifndef  DRIVERS_FUSB_PCIE_H
#define  DRIVERS_FUSB_PCIE_H

#ifdef __cplusplus
extern "C"
{
#endif

/***************************** Include Files *********************************/

#include "fusb.h"
#include "fpcie.h"
#include "fpcie_common.h"

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/
typedef struct
{
    u32 device;
    u32 function;
    uintptr bar_addr;
    boolean dev_found;
} FUsbPcieInfo;

/************************** Variable Definitions *****************************/

/***************** Macros (Inline Functions) Definitions *********************/
static uintptr FUsbGetPcieBarAddr(const FUsb *instance, u32 pcie_dev_idx)
{
    FT_ASSERTNONERETURN(instance && instance->pcie_info[pcie_dev_idx]);
    const FUsbPcieInfo *pcie_info = (const FUsbPcieInfo *)instance->pcie_info[pcie_dev_idx];
    return pcie_info->bar_addr;
}

static void FUsbSetPcieBus(FUsb *instance, FPcie *pcie, FUsbPcieInfo *pcie_info, u32 pcie_dev_num)
{
    FT_ASSERTNONERETURN(instance && pcie && pcie_info);
    u32 loop;

    instance->pcie_instance = pcie;
    for (loop = 0; loop < pcie_dev_num; loop++)
    {
        instance->pcie_info[loop] = &pcie_info[loop];
    }
}

/************************** Function Prototypes ******************************/
FError FUsbEnumPcieDevice(FUsb *instance);
FError FUsbScanPcieBus(FUsb *instance);
u8 FUsbPcieReadConfig8(FUsb *instance, u32 pcie_dev_idx, u16 reg);
u16 FUsbPcieReadConfig16(FUsb *instance, u32 pcie_dev_idx, u16 reg);
u32 FUsbPcieReadConfig32(FUsb *instance, u32 pcie_dev_idx, u16 reg);
void FUsbPcieWriteConfig8(FUsb *instance, u32 pcie_dev_idx, u16 reg, u8 val);
void FUsbPcieWriteConfig16(FUsb *instance, u32 pcie_dev_idx, u16 reg, u16 val);
void FUsbPcieWriteConfig32(FUsb *instance, u32 pcie_dev_idx, u16 reg, u32 val);


#ifdef __cplusplus
}
#endif


#endif

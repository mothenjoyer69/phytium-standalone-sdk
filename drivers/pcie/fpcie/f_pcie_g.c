/*
 * @[H]:  Copyright (c) 2021 Phytium Information Technology, Inc. 
 * 
 *  SPDX-License-Identifier: Apache-2.0. 
 * 
 * @Date: 2021-08-05 17:02:59
 * @LastEditTime: 2021-08-11 18:52:42
 * @Description:  Description of file
 * @Modify History: 
 * * * Ver   Who        Date         Changes
 * * ----- ------     --------    --------------------------------------
 */

#include "f_pcie.h"
#include "f_pcie_hw.h"
#include "parameters.h"

FPcieConfig FPcieConfigTable[FT_PCIE_NUM] = {
    {
        FT_PCIE0_ID,
        FT_PCIE0_MISC_IRQ_NUM,
        FT_PCI_CONFIG_BASEADDR,
        FT_PCI_EU0_CONFIG_BASEADDR,
        FT_PCI_EU1_CONFIG_BASEADDR,
        FT_PCI_EU0_C0_CONTROL_BASEADDR,
        FT_PCI_EU0_C1_CONTROL_BASEADDR,
        FT_PCI_EU0_C2_CONTROL_BASEADDR,
        FT_PCI_EU1_C0_CONTROL_BASEADDR,
        FT_PCI_EU1_C1_CONTROL_BASEADDR,
        FT_PCI_EU1_C2_CONTROL_BASEADDR,
        FT_PCI_MEM32_BASEADDR,
        FT_PCI_MEM64_BASEADDR
     },
};

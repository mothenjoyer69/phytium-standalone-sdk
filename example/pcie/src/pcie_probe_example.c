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
 * FilePath: pcie_probe_example.c
 * Date: 2023-05-09 13:26:58
 * LastEditTime: 2023-05-09 17:23:07
 * Description:  This file is for PCIe probe and enumerate functions.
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

#include "pcie_probe_example.h"
/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/
static FPcie pcie_obj;
/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/************************** Function *****************************************/
/* function of PCIe probe and enumerate example */
int FPcieProbeExample(void)
{
    FPcieCfgInitialize(&pcie_obj, FPcieLookupConfig(FPCIE0_ID)); /* load base addr information of MMIO and IO space */
    printf("\n\tPCI enumeration info:\n");
    printf("\tB:D:F\t\t\tVID:PID\t\t\tparent_BDF\t\t\tclass_code\n");
    FPcieScanBus(&pcie_obj, 0, 0xffffffff); /* scan bus0, print basic information and resource allocation */

    /* print message on example run result */
    printf("\n%s@%d: PCIe probe example finish.\r\n", __func__, __LINE__);

    return 0;
}
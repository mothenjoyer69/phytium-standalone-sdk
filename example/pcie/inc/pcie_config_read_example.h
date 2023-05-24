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
 * FilePath: pcie_config_read_example.h
 * Date: 2023-05-09 13:26:58
 * LastEditTime: 2023-05-09 17:23:07
 * Description:  This file is for PCIe config space read function definition.
 *
 * Modify History:
 *  Ver       Who        Date         Changes
 * -----    ------     --------    --------------------------------------
 *  1.0   liqiaozhong  2023/5/9    add basic three examples, finish PCIe probe, config 
 *                                 space reading and writing function
 */

#ifndef  PCIE_CONFIG_READ_EXAMPLE_H
#define  PCIE_CONFIG_READ_EXAMPLE_H
/***************************** Include Files *********************************/
#include "ftypes.h"

#include "fpcie.h"
#include "fpcie_common.h"

#ifdef __cplusplus
extern "C"
{
#endif
/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/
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
/************************** Variable Definitions *****************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/
/* entry function of PCIe config space read example */
int FPcieConfigReadExample(void);

#ifdef __cplusplus
}
#endif

#endif
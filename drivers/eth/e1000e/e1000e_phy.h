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
 * FilePath: e1000e_phy.h
 * Date: 2025-01-13 14:46:52
 * LastEditTime: 2025-01-13 14:46:58
 * Description:  This file is for phy configuration.
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   huangjin   2025/01/13    first release
 */

#ifndef FE1000E_PHY_H
#define FE1000E_PHY_H

#include "ftypes.h"
#include "ferror_code.h"
#include "e1000e.h"

#ifdef __cplusplus
extern "C"
{
#endif

#define E1000E_PHY_RESET_ENABLE  1
#define E1000E_PHY_RESET_DISABLE 0

enum
{
    FE1000E_PHY_AUTONEGOTIATION_DISABLE = 0,
    FE1000E_PHY_AUTONEGOTIATION_ENABLE
};

enum
{
    FE1000E_PHY_MODE_HALFDUPLEX = 0,
    FE1000E_PHY_MODE_FULLDUPLEX
};

/* phy interface */
FError FE1000EPhyWrite(uintptr base_addr, unsigned int reg, uint16_t val);
uint16_t FE1000EPhyRead(uintptr base_addr, unsigned int reg);

#ifdef __cplusplus
}
#endif

#endif // !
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
 * FilePath: phy_yt.c
 * Date: 2022-04-06 14:46:52
 * LastEditTime: 2022-04-06 14:46:58
 * Description:  This file is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include "phy_yt.h"
#include "ft_debug.h"

#define PHY_YT_DEBUG_TAG "PHY_YT"
#define PHY_YT_ERROR(format, ...) FT_DEBUG_PRINT_E(PHY_YT_DEBUG_TAG, format, ##__VA_ARGS__)
#define PHY_YT_INFO(format, ...) FT_DEBUG_PRINT_I(PHY_YT_DEBUG_TAG, format, ##__VA_ARGS__)
#define PHY_YT_DEBUG(format, ...) FT_DEBUG_PRINT_D(PHY_YT_DEBUG_TAG, format, ##__VA_ARGS__)
#define PHY_YT_WARN(format, ...) FT_DEBUG_PRINT_W(PHY_YT_DEBUG_TAG, format, ##__VA_ARGS__)

#define PHY_YT_REG0_LOOPBACK 0x4000

FError PhyYtSetLoopBack(void *instance_p, EthPhyWrite write_p, EthPhyRead read_p)
{
    FError status;
    u16 phy_reg0 = 0;
    u32 phy_addr = 0;

    status = read_p(instance_p, phy_addr, 0, &phy_reg0);
    if (status != FT_SUCCESS)
    {
        PHY_YT_ERROR("Error setup phy loopback");
        return FETH_PHY_ERR_READ;
    }

    /*
     * Enable loopback
     */
    phy_reg0 |= PHY_YT_REG0_LOOPBACK;
    status = write_p(instance_p, phy_addr, 0, phy_reg0);

    status = read_p(instance_p, phy_addr, 0, &phy_reg0);
    if (status != FT_SUCCESS)
    {
        PHY_YT_ERROR("Error setup phy loopback");
        return FETH_PHY_ERR_READ;
    }

    return FT_SUCCESS;
}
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
 * FilePath: fxmac_phy.c
 * Date: 2022-04-06 14:46:52
 * LastEditTime: 2022-04-06 14:46:58
 * Description:  This file is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include "fxmac.h"
#include "eth_ieee_reg.h"
#include "ft_debug.h"

#define FXMAC_DEBUG_TAG "FXMAC_PHY"
#define FXMAC_ERROR(format, ...) FT_DEBUG_PRINT_E(FXMAC_DEBUG_TAG, format, ##__VA_ARGS__)
#define FXMAC_INFO(format, ...) FT_DEBUG_PRINT_I(FXMAC_DEBUG_TAG, format, ##__VA_ARGS__)
#define FXMAC_DEBUG(format, ...) FT_DEBUG_PRINT_D(FXMAC_DEBUG_TAG, format, ##__VA_ARGS__)
#define FXMAC_WARN(format, ...) FT_DEBUG_PRINT_W(FXMAC_DEBUG_TAG, format, ##__VA_ARGS__)

static FError FXmacDetect(FXmac *instance_p)
{
    u32 phy_addr = 0, i = 0, index;
    u16 phy_reg = 0, phy_id1_reg, phy_id2_reg;
    FError ret;

    for (phy_addr = 0; phy_addr < FT_XMAC_PHY_MAX_NUM; phy_addr++)
    {
        index = (phy_addr / sizeof(u32)) + (phy_addr % sizeof(u32)) ? 1 : 0;
        instance_p->phy_valid_mask[index] &= ~(1 << (phy_addr % (sizeof(u32) * 8)));

        ret = FXmacPhyRead(instance_p, phy_addr, PHY_STATUS_REG_OFFSET, &phy_reg);
        if (ret != FT_SUCCESS)
        {
            FXMAC_ERROR("%s,  PHY operation is busy", __func__);
            return ret;
        }

        if (phy_reg != 0xffff)
        {
            ret = FXmacPhyRead(instance_p, phy_addr, PHY_IDENTIFIER_1_REG, &phy_id1_reg);
            ret |= FXmacPhyRead(instance_p, phy_addr, PHY_IDENTIFIER_2_REG, &phy_id2_reg);

            if ((ret == FT_SUCCESS) && ((phy_id1_reg > 0x00) && (phy_id1_reg < 0xffff)) && ((phy_id2_reg > 0x00) && (phy_id2_reg < 0xffff)))
            {
                instance_p->phy_valid_mask[index] |= (1 << (phy_addr % (sizeof(u32) * 8)));
            }
        }
    }

    return FT_SUCCESS;
}

static u32 FXmacGetIeeePhySpeed(FXmac *instance_p, u32 phy_addr)
{
    u16 temp;
    u16 control;
    u16 status;
    u16 partner_capabilities;

    FXMAC_INFO("Start PHY autonegotiation ");

    FXmacPhyRead(instance_p, phy_addr, PHY_CONTROL_REG_OFFSET, &control);
    control |= PHY_CONTROL_AUTONEGOTIATE_ENABLE;
    control |= PHY_CONTROL_AUTONEGOTIATE_RESTART;
    FXmacPhyWrite(instance_p, phy_addr, PHY_CONTROL_REG_OFFSET, control);

    FXMAC_INFO("Waiting for PHY to complete autonegotiation.");

    FXmacPhyRead(instance_p, phy_addr, PHY_STATUS_REG_OFFSET, &status);
    while (!(status & PHY_STATUS_AUTONEGOTIATE_COMPLETE))
    {
        volatile s32 wait;
        for (wait = 0; wait < 100000; wait++)
            ;
        FXmacPhyRead(instance_p, phy_addr, PHY_STATUS_REG_OFFSET, &status);
    }
    FXMAC_INFO("autonegotiation complete  ");

    FXMAC_INFO("Waiting for Link to be up; Polling for SGMII core Reg ");
    FXmacPhyRead(instance_p, phy_addr, PHY_SPECIFIC_STATUS_REG, &temp);

    if ((temp & 0xC000) == PHY_SPECIFIC_STATUS_SPEED_1000M)
    {
        return 1000;
    }
    else if ((temp & 0xC000) == PHY_SPECIFIC_STATUS_SPEED_100M)
    {
        return 100;
    }
    else
    {
        return 10;
    }
}

static u32 FXmacConfigureIeeePhySpeed(FXmac *instance_p, u32 phy_addr, u32 speed)
{
    u16 control;
    u16 autonereg;

    FXmacPhyRead(instance_p, phy_addr, PHY_AUTONEGO_ADVERTISE_REG, &autonereg);
    autonereg |= PHY_AUTOADVERTISE_ASYMMETRIC_PAUSE_MASK;
    autonereg |= PHY_AUTOADVERTISE_PAUSE_MASK;
    FXmacPhyWrite(instance_p, phy_addr, PHY_AUTONEGO_ADVERTISE_REG, autonereg);

    FXmacPhyRead(instance_p, phy_addr, PHY_CONTROL_REG_OFFSET, &control);
    control &= ~PHY_CONTROL_LINKSPEED_1000M;
    control &= ~PHY_CONTROL_LINKSPEED_100M;
    control &= ~PHY_CONTROL_LINKSPEED_10M;

    if (speed == 1000)
    {
        control |= PHY_CONTROL_LINKSPEED_1000M;

        /* Don't advertise PHY speed of 100 Mbps */
        FXmacPhyRead(instance_p, phy_addr, PHY_AUTONEGO_ADVERTISE_REG, &autonereg);
        autonereg &= (~PHY_AUTOADVERTISE_100);
        FXmacPhyWrite(instance_p, phy_addr, PHY_AUTONEGO_ADVERTISE_REG, autonereg);

        /* Don't advertise PHY speed of 10 Mbps */
        FXmacPhyRead(instance_p, phy_addr, PHY_AUTONEGO_ADVERTISE_REG, &autonereg);
        autonereg &= (~PHY_AUTOADVERTISE_10);
        FXmacPhyWrite(instance_p, phy_addr, PHY_AUTONEGO_ADVERTISE_REG, autonereg);

        FXmacPhyRead(instance_p, phy_addr, PHY_AUTONEGO_ADVERTISE_REG, &autonereg);
        autonereg |= PHY_AUTOADVERTISE_1000;
        FXmacPhyWrite(instance_p, phy_addr, PHY_AUTONEGO_ADVERTISE_REG, autonereg);
    }
    else if (speed == 100)
    {
        control |= PHY_CONTROL_LINKSPEED_100M;

        /* Don't advertise PHY speed of 1000 Mbps */
        FXmacPhyRead(instance_p, phy_addr, PHY_AUTONEGO_ADVERTISE_REG, &autonereg);
        autonereg &= (~PHY_AUTOADVERTISE_1000);
        FXmacPhyWrite(instance_p, phy_addr, PHY_AUTONEGO_ADVERTISE_REG, autonereg);

        /* Don't advertise PHY speed of 10 Mbps */
        FXmacPhyRead(instance_p, phy_addr, PHY_AUTONEGO_ADVERTISE_REG, &autonereg);
        autonereg &= (~PHY_AUTOADVERTISE_10);
        FXmacPhyWrite(instance_p, phy_addr, PHY_AUTONEGO_ADVERTISE_REG, autonereg);

        FXmacPhyRead(instance_p, phy_addr, PHY_AUTONEGO_ADVERTISE_REG, &autonereg);
        autonereg |= PHY_AUTOADVERTISE_100;
        FXmacPhyWrite(instance_p, phy_addr, PHY_AUTONEGO_ADVERTISE_REG, autonereg);
    }
    else if (speed == 10)
    {
        control |= PHY_CONTROL_LINKSPEED_10M;

        /* Don't advertise PHY speed of 1000 Mbps */
        FXmacPhyRead(instance_p, phy_addr, PHY_AUTONEGO_ADVERTISE_REG, &autonereg);
        autonereg &= (~PHY_AUTOADVERTISE_1000);
        FXmacPhyWrite(instance_p, phy_addr, PHY_AUTONEGO_ADVERTISE_REG, autonereg);

        /* Don't advertise PHY speed of 100 Mbps */
        FXmacPhyRead(instance_p, phy_addr, PHY_AUTONEGO_ADVERTISE_REG, &autonereg);
        autonereg &= (~PHY_AUTOADVERTISE_100);
        FXmacPhyWrite(instance_p, phy_addr, PHY_AUTONEGO_ADVERTISE_REG, autonereg);

        FXmacPhyRead(instance_p, phy_addr, PHY_AUTONEGO_ADVERTISE_REG, &autonereg);
        autonereg |= PHY_AUTOADVERTISE_10;
        FXmacPhyWrite(instance_p, phy_addr, PHY_AUTONEGO_ADVERTISE_REG, autonereg);
    }

    FXmacPhyWrite(instance_p, phy_addr, PHY_AUTONEGO_ADVERTISE_REG, control); /* Technology Ability Field */

    {
        volatile s32 wait;
        for (wait = 0; wait < 100000; wait++)
            ;
    }

    return 0;
}

/**
 * @name: FXmacPhyInit
 * @msg:  setup the PHYs for proper speed setting.
 * @param {FXmac} *instance_p is a pointer to the instance to be worked on.
 * @param {u32} speed is phy operating speed
 * @param {u32} phy_addr is the address of the PHY to be read (supports multiple PHYs)
 * @param {u32} autonegotiation_en is an auto-negotiated flag . 1 is enable auto ,0 is manual
 * @return {FError}
 */
FError FXmacPhyInit(FXmac *instance_p, u32 speed, u32 phy_addr, u32 autonegotiation_en)
{
    u32 index = 0, phy_mask;
    u16 phy_identity;

    FXmacDetect(instance_p);
    /* 计算出当前位置 */
    index = (phy_addr / sizeof(u32)) + (phy_addr % sizeof(u32)) ? 1 : 0;
    phy_mask = phy_addr % (sizeof(u32) * 8);

    if (instance_p->phy_valid_mask[index] & phy_mask)
    {
        FXmacPhyRead(instance_p, phy_addr, PHY_IDENTIFIER_1_REG, &phy_identity);
        if (autonegotiation_en)
        {
            speed = FXmacGetIeeePhySpeed(instance_p, phy_addr);
        }

        FXmacConfigureIeeePhySpeed(instance_p, phy_addr, speed);

        instance_p->phy_speed = speed;

        return FT_SUCCESS;
    }

    return FXMAC_PHY_IS_NOT_FOUND;
}

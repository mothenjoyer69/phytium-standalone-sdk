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
 * FilePath: fgmac_phy.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 08:31:25
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */


/***************************** Include Files *********************************/

#include "ft_assert.h"
#include "ft_io.h"
#include "ft_error_code.h"
#include "ft_types.h"
#include "ft_debug.h"

#include "parameters.h"

#include "fgmac_hw.h"
#include "fgmac_phy.h"
#include "fgmac.h"

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/
#define FGMAC_DEBUG_TAG "FGMAC-PHY"
#define FGMAC_ERROR(format, ...)   FT_DEBUG_PRINT_E(FGMAC_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGMAC_WARN(format, ...)    FT_DEBUG_PRINT_W(FGMAC_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGMAC_INFO(format, ...)    FT_DEBUG_PRINT_I(FGMAC_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGMAC_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FGMAC_DEBUG_TAG, format, ##__VA_ARGS__)

/************************** Function Prototypes ******************************/
FError FGmacWritePhyReg(FGmacPhy *instance_p, u16 phy_reg, u32 phy_reg_val);
FError FGmacReadPhyReg(FGmacPhy *instance_p, u16 phy_reg, u32 *phy_reg_val_p);
u32 FGmacGetPhyAddr(FGmacPhy *instance_p);

/************************** Variable Definitions *****************************/

/*****************************************************************************/

/* 此文件主要为了完成用户对外接口，用户可以使用这些接口直接开始工作 */

/* - 包括用户API的定义和实现
   - 同时包含必要的OPTION方法，方便用户进行配置 
   - 如果驱动可以直接进行I/O操作，在此源文件下可以将API 进行实现 */

/* - 包括用户API的定义和实现
   - 同时包含必要的OPTION方法，方便用户进行配置 
   - 如果驱动可以直接进行I/O操作，在此源文件下可以将API 进行实现 */

/**
 * @name: FGmacPhyLookupConfig
 * @msg: 获取FGMAC PHY默认配置参数 
 * @return {*}
 * @param {u32} gmac_instance_id FGMAC 驱动控制数据
 * @param {FGmacPhy} *instance_p PHY 控制数据
 * @note 调用此函数前确保 FGMAC 驱动已经初始化成功
 */
void FGmacPhyLookupConfig(u32 gmac_instance_id, FGmacPhy *instance_p)
{
    if (GMAC_INSTANCE_0 == gmac_instance_id)
        instance_p->base_addr = GMAC_INSTANCE_0_BASE_ADDR;
    else if (GMAC_INSTANCE_1 == gmac_instance_id)
        instance_p->base_addr = GMAC_INSTANCE_1_BASE_ADDR;

    instance_p->is_ready = 0;
    instance_p->phy_addr = 0;
    instance_p->mdc_clk_hz = FGMAC_PHY_MII_ADDR_CR_250_300MHZ;
    instance_p->en_auto_negtiation = TRUE;
    instance_p->speed = FGMAC_PHY_SPEED_1000;
    instance_p->duplex_mode = FGMAC_PHY_MODE_FULLDUPLEX;

    return;
}

static FError FGmacWaitPhyAutoNegotiationEnd(FGmacPhy *instance_p, int timeout)
{
    u32 reg_val;
    FError ret = FGMAC_SUCCESS;

    do
    {
        reg_val = 0;
        ret = FGmacReadPhyReg(instance_p, FGMAC_PHY_MII_STATUS_REG, &reg_val);
        if (FGMAC_SUCCESS != ret)
            break;
    } while ((FGMAC_PHY_MII_SR_AUTO_NEGOT_COMPLETE != (FGMAC_PHY_MII_SR_AUTO_NEGOT_COMPLETE & reg_val)) &&
             (0 < --timeout));

    if (FGMAC_SUCCESS != ret)
        return ret;

    if (0 >= timeout)
    {
        FGMAC_ERROR("auto negotiation timeout");
        ret = FGMAC_ERR_TIMEOUT;
    }

    return ret;
}

static FError FGmacPhyAutoNegotiation(FGmacPhy *instance_p)
{
    FASSERT(instance_p);
    u32 reg_val;
    FError ret = FGMAC_SUCCESS;

    do
    {
        reg_val = 0;
        ret = FGmacReadPhyReg(instance_p, FGMAC_PHY_MII_STATUS_REG, &reg_val);
        if (FGMAC_SUCCESS != ret)
            break;
    } while (FGMAC_PHY_MII_SR_LSTATUS != (reg_val & FGMAC_PHY_MII_SR_LSTATUS));

    if (FGMAC_SUCCESS != ret)
        return ret;

    ret = FGmacWritePhyReg(instance_p, FGMAC_PHY_MII_CTRL_REG, FGMAC_PHY_MII_CR_AUTO_NEGOT | FGMAC_PHY_MII_CR_RESTART_AUTO_NEGO);
    if (FGMAC_SUCCESS != ret)
    {
        FGMAC_ERROR("auto negotiation failed");
        return ret;
    }

    ret = FGmacWaitPhyAutoNegotiationEnd(instance_p, FGMAC_RETRY_TIMES);
    if (FGMAC_SUCCESS != ret)
        return ret;

    /* configure the MAC with the Duplex Mode fixed by the auto-negotiation process */
    if (FGMAC_PHY_MII_SR_100HALF != (FGMAC_PHY_MII_SR_100HALF & reg_val))
        instance_p->duplex_mode = FGMAC_PHY_MODE_HALFDUPLEX;
    else
        instance_p->duplex_mode = FGMAC_PHY_MODE_FULLDUPLEX;

    return ret;
}

static FError FGmacPhyNoneNegotiation(FGmacPhy *instance_p)
{
    FASSERT(instance_p);
    u32 reg_val;
    FError ret = FGMAC_SUCCESS;

    if (FGMAC_PHY_MODE_FULLDUPLEX != instance_p->duplex_mode)
    {
        if (FGMAC_PHY_SPEED_1000 == instance_p->speed)
        {
            reg_val = FGMAC_PHY_MII_CR_FULLDUPLEX_1000M;
        }
        else if (FGMAC_PHY_SPEED_100 == instance_p->speed)
        {
            reg_val = FGMAC_PHY_MII_CR_FULLDUPLEX_100M;
        }
        else if (FGMAC_PHY_SPEED_10 == instance_p->speed)
        {
            reg_val = FGMAC_PHY_MII_CR_FULLDUPLEX_10M;
        }
        else
        {
            FASSERT(0);
        }
    }
    else
    {
        if (FGMAC_PHY_SPEED_1000 == instance_p->speed)
        {
            reg_val = FGMAC_PHY_MII_CR_HALFDUPLEX_1000M;
        }
        else if (FGMAC_PHY_SPEED_100 == instance_p->speed)
        {
            reg_val = FGMAC_PHY_MII_CR_HALFDUPLEX_100M;
        }
        else if (FGMAC_PHY_SPEED_10 == instance_p->speed)
        {
            reg_val = FGMAC_PHY_MII_CR_HALFDUPLEX_10M;
        }
        else
        {
            FASSERT(0);
        }        
    }

    /* disable auto-negotiation */
    ret = FGmacWritePhyReg(instance_p, FGMAC_PHY_MII_CTRL_REG, reg_val);
    if (FGMAC_SUCCESS != ret)
    {
        FGMAC_ERROR("disable auto-negotiation failed");
        return ret;
    }

    return ret;
}

/**
 * @name: FGmacPhyCfgInitialize
 * @msg: 完成FGMAC PHY驱动实例的初始化，使之可以使用
 * @return {FError} FGMAC_SUCCESS 表示PHY设置成功，其它返回值表示PHY设置失败
 * @param {FGmacPhy} *instance_p PHY控制数据
 * @note 调用此函数前确保 FGMAC 驱动初始化已经成功
 */
FError FGmacPhyCfgInitialize(FGmacPhy *instance_p)
{
    FASSERT(instance_p);
    uintptr base_addr = instance_p->base_addr;
    FError ret = FGMAC_SUCCESS;

    /* PHY initialization and configuration */
    ret = FGmacWritePhyReg(instance_p, FGMAC_PHY_MII_CTRL_REG, FGMAC_PHY_MII_CR_POWER_DOWN);
    if (FGMAC_SUCCESS != ret)
    {
        FGMAC_ERROR("power down phy failed");
        return ret;
    }

    ret = FGmacWritePhyReg(instance_p, FGMAC_PHY_MII_CTRL_REG, 0); /* Power-on */
    if (FGMAC_SUCCESS != ret)
    {
        FGMAC_ERROR("power on phy failed");
        return ret;
    }

    /* auto negotiation */
    if (instance_p->en_auto_negtiation)
    {
        ret = FGmacPhyAutoNegotiation(instance_p);
    }
    else
    {
        ret = FGmacPhyNoneNegotiation(instance_p);
    }

    /* set duplex mode after negotiation done */
    if (FGMAC_PHY_MODE_FULLDUPLEX == instance_p->duplex_mode)
        FGMAC_SET_REG32(base_addr, FGMAC_CONF_OFFSET, FGMAC_CONF_DUPLEX_MODE);
    else
        FGMAC_CLR_REG32(base_addr, FGMAC_CONF_OFFSET, FGMAC_CONF_DUPLEX_MODE);

    /* get phy addr */
    ret = FGmacGetPhyAddr(instance_p);
    if (FGMAC_SUCCESS != ret)
    {
        FGMAC_ERROR("get phy addr failed");
    }

    return ret;
}

static FError FGmacPhyWaitBusBusy(uintptr base_addr, int timeout)
{
    u32 reg_val;

    /* Check for the Busy flag */
    do
    {
        reg_val = FGMAC_READ_REG32(base_addr, FGMAC_GMII_ADDR_OFFSET);
    } while ((FGMAC_MII_ADDR_GB & reg_val) && (0 <= --timeout));

    if (0 >= timeout)
    {
        FGMAC_ERROR("timeout when wait GMII timeout");
        return FGMAC_ERR_TIMEOUT;
    }

    return FGMAC_SUCCESS;
}

FError FGmacWritePhyReg(FGmacPhy *instance_p, u16 phy_reg, u32 phy_reg_val)
{
    FASSERT(instance_p);
    u32 cmd_reg_val;
    uintptr base_addr = instance_p->base_addr;
    FError ret = FGMAC_SUCCESS;

    cmd_reg_val  = FGMAC_MII_ADDR_CR(instance_p->mdc_clk_hz);
    cmd_reg_val |= FGMAC_MII_ADDR_PA(instance_p->phy_addr);
    cmd_reg_val |= FGMAC_MII_ADDR_GR(phy_reg);
    cmd_reg_val |= FGMAC_MII_ADDR_GW;
    cmd_reg_val |= FGMAC_MII_ADDR_GB;

    FGMAC_WRITE_REG32(base_addr, FGMAC_GMII_DATA_OFFSET, phy_reg_val);
    FGMAC_WRITE_REG32(base_addr, FGMAC_GMII_ADDR_OFFSET, cmd_reg_val);

    ret = FGmacPhyWaitBusBusy(base_addr, FGMAC_RETRY_TIMES);
    return ret;
}

FError FGmacReadPhyReg(FGmacPhy *instance_p, u16 phy_reg, u32 *phy_reg_val_p)
{
    FASSERT(instance_p && phy_reg_val_p);
    u32 cmd_reg_val;
    uintptr base_addr = instance_p->base_addr;
    FError ret = FGMAC_SUCCESS;

    cmd_reg_val = FGMAC_MII_ADDR_CR(instance_p->mdc_clk_hz);
    cmd_reg_val |= FGMAC_MII_ADDR_PA(instance_p->phy_addr);
    cmd_reg_val |= FGMAC_MII_ADDR_GR(phy_reg);
    cmd_reg_val &= ~FGMAC_MII_ADDR_GW;
    cmd_reg_val |= FGMAC_MII_ADDR_GB;

    ret = FGmacPhyWaitBusBusy(base_addr, FGMAC_RETRY_TIMES);
    if (FGMAC_SUCCESS != ret)
        return ret;

    FGMAC_WRITE_REG32(base_addr, FGMAC_GMII_ADDR_OFFSET, cmd_reg_val);

    ret = FGmacPhyWaitBusBusy(base_addr, FGMAC_RETRY_TIMES);
    if (FGMAC_SUCCESS != ret)
        return ret;

    *phy_reg_val_p = FGMAC_MII_DATA_GD_MASK & FGMAC_READ_REG32(base_addr, FGMAC_GMII_DATA_OFFSET);
    return ret;
}

u32 FGmacGetPhyAddr(FGmacPhy *instance_p)
{
    FASSERT(instance_p);
    u32 i;
    u32 phy_id1 = 0, phy_id2 = 0;
    u32 ret = FGMAC_ERR_PHY_NOT_SUPPORT; 

    for (i = 0; i < FGMAC_PHY_MAX_NUM; i++)
    {
        ret  = FGmacReadPhyReg(instance_p, FGMAC_PHY_MII_PHYSID1_REG, &phy_id1);
        ret |= FGmacReadPhyReg(instance_p, FGMAC_PHY_MII_PHYSID2_REG, &phy_id2);

        if (FGMAC_SUCCESS != ret)
        {
            break;
        }

        if ((FGMAC_PHY_ID1 == phy_id1) && (FGMAC_PHY_ID2 == phy_id2))
        {        
            instance_p->phy_addr = i;
            ret = FGMAC_SUCCESS;
            FGMAC_INFO("phy id: [0x%08x][0x%08x], phy addr: [%d], ret: 0x%x",
                        phy_id1, phy_id2, i, ret);
            break;            
        }
    }

    return ret;
}
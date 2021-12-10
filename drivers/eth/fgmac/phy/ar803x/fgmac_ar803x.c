/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-10-20 18:03:25
 * @LastEditTime: 2021-11-15 10:55:32
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

/***************************** Include Files *********************************/

#include "ft_io.h"
#include "ft_error_code.h"
#include "ft_types.h"
#include "ft_debug.h"

#include "fgmac_hw.h"
#include "fgmac.h"
#include "fgmac_ar803x.h"

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/
#define FGMAC_DEBUG_TAG "FGMAC-AR803X"
#define FGMAC_ERROR(format, ...)   FT_DEBUG_PRINT_E(FGMAC_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGMAC_WARN(format, ...)    FT_DEBUG_PRINT_W(FGMAC_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGMAC_INFO(format, ...)    FT_DEBUG_PRINT_I(FGMAC_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGMAC_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FGMAC_DEBUG_TAG, format, ##__VA_ARGS__)

/************************** Function Prototypes ******************************/
extern FError FGmacWritePhyReg(FGmacPhy *instance_p, u16 phy_reg, u32 phy_reg_val);
extern FError FGmacReadPhyReg(FGmacPhy *instance_p, u16 phy_reg, u32 *phy_reg_val_p);
extern u32 FGmacGetPhyAddr(FGmacPhy *instance_p);

/************************** Variable Definitions *****************************/

/*****************************************************************************/

/* 此文件主要为了完成用户对外接口，用户可以使用这些接口直接开始工作 */

/* - 包括用户API的定义和实现
   - 同时包含必要的OPTION方法，方便用户进行配置 
   - 如果驱动可以直接进行I/O操作，在此源文件下可以将API 进行实现 */

static FError FGmacAr803xReadReg(FGmacPhy *instance_p, u16 reg, u32 *reg_data_p)
{
	FT_ASSERTZERONUM(instance_p && reg_data_p);
	FError ret = FGMAC_SUCCESS;

	ret = FGmacWritePhyReg(instance_p, FGMAC_AR803X_DEBUG_ADDR, reg);
    if (FGMAC_SUCCESS != ret)
        return ret;

	ret = FGmacReadPhyReg(instance_p, FGMAC_AR803X_DEBUG_DATA, reg_data_p);
	return ret;
}

static FError FGmacAr803xMaskReg(FGmacPhy *instance_p, u16 reg, u32 clear, u32 set)
{
	FT_ASSERTZERONUM(instance_p);
	FError ret = FGMAC_SUCCESS;
	u32 val = 0;

	ret = FGmacReadPhyReg(instance_p, reg, &val);
    if (FGMAC_SUCCESS != ret)
        return ret;

	val &= ~clear;
    val |= set;

    ret = FGmacWritePhyReg(instance_p, FGMAC_AR803X_DEBUG_DATA, val);
    return ret;
}

FError FGmacAr803xDisableHibernate(FGmacPhy *instance_p)
{
    FT_ASSERTZERONUM(instance_p);
    u32 ret = FGMAC_SUCCESS;
    u32 reg_val = 0;

    ret = FGmacAr803xReadReg(instance_p, FGMAC_AR803X_DEBUG_HIB_CTRL_REG, &reg_val);
    if (FGMAC_SUCCESS != ret)
        return ret;

    reg_val &= ~FGMAC_AR803X_PS_HIB_EN;
    ret = FGmacWritePhyReg(instance_p, FGMAC_AR803X_DEBUG_DATA, reg_val);

    reg_val = 0;
    FGmacAr803xReadReg(instance_p, FGMAC_AR803X_DEBUG_HIB_CTRL_REG, &reg_val);
    FGMAC_INFO("debug reg: 0x%lx, ret: 0x%lx", reg_val, ret);

    return ret;
}
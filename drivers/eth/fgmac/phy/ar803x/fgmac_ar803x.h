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
 * FilePath: fgmac_ar803x.h
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 08:31:18
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */



#ifndef  DRIVERS_FGMAC_PHY_AR803X_H
#define  DRIVERS_FGMAC_PHY_AR803X_H

#ifdef __cplusplus
extern "C"
{
#endif

/***************************** Include Files *********************************/

#include "ft_types.h"
#include "ft_assert.h"

#include "fgmac_phy.h"

/************************** Constant Definitions *****************************/

/* phy id */
#define FGMAC_AR803X_PHY_ID1             0x4D
#define FGMAC_AR803X_PHY_ID2             0x4D

/* address and data port */
#define FGMAC_AR803X_DEBUG_ADDR			0x1DU
#define FGMAC_AR803X_DEBUG_DATA			0x1EU

/* debug register offset */
#define FGMAC_AR803X_DEBUG_HIB_CTRL_REG  0xBU

/* hib ctrl and auto-negotiation register */
#define FGMAC_AR803X_PS_HIB_EN           BIT(15)

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/
FError FGmacAr803xDisableHibernate(FGmacPhy *instance_p);

#ifdef __cplusplus
}
#endif


#endif

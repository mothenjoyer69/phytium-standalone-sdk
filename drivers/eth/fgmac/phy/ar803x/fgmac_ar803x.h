/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-10-20 18:22:37
 * @LastEditTime: 2021-11-15 14:42:59
 * @Description:  This files is for 
 * 
 * @Modify History: 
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

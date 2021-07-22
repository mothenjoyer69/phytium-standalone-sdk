/*
 * @[H]:  Copyright (c) 2021 Phytium Information Technology, Inc. 
 * 
 *  SPDX-License-Identifier: Apache-2.0. 
 * 
 * @Date: 2021-07-19 21:48:50
 * @LastEditTime: 2021-07-20 21:35:14
 * @Description:  Description of file
 * @Modify History: 
 * * * Ver   Who        Date         Changes
 * * ----- ------     --------    --------------------------------------
 */

#ifndef DRIVERS_ETH_F_XMAC_H
#define DRIVERS_ETH_F_XMAC_H
#include "ft_types.h"
#include "ft_assert.h"

#define FXMAC_ERR_INVALID_PARAM FT_CODE_ERR(ErrModBsp, ErrBspEth, 0x1u)
#define FXMAC_ERR_SG_LIST FT_CODE_ERR(ErrModBsp, ErrBspEth, 0x2u)
#define FXMAC_STATUS_IS_STARTED FT_CODE_ERR(ErrModBsp, ErrBspEth, 0x2u)

#define FXMAC_DMA_SG_IS_STARTED 0
#define FXMAC_DMA_SG_IS_STOPED 1

#define FXMAC_SPEED_100 0U
#define FXMAC_SPEED_1000 1U
#define FXMAC_SPEED_2500 2U
#define FXMAC_SPEED_5000 3U
#define FXMAC_SPEED_10000 4U
#define FXMAC_SPEED_25000 5U

/* Interface Mode definitions */
typedef enum
{
    FXMAC_PHY_INTERFACE_MODE_SGMII,
    FXMAC_PHY_INTERFACE_MODE_RMII,
    FXMAC_PHY_INTERFACE_MODE_RGMII,
    FXMAC_PHY_INTERFACE_MODE_XGMII,
    FXMAC_PHY_INTERFACE_MODE_USXGMII,
} FXmacPhyInterface;

typedef struct
{
    u32 instance_id; /* Id of device*/
    volatile uintptr_t base_address;
    FXmacPhyInterface interface;
} FXmacConfig;

typedef struct
{
    u32 is_ready; /* Device is ininitialized and ready*/
    FXmacConfig config;

} FXmac;

#endif // !
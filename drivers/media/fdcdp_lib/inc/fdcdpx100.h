/*
 * Copyright : (C) 2022 Phytium Information Technology, Inc.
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
 * FilePath: FX100DcDp.h
 * Date: 2022-09-05 17:28:55
 * LastEditTime: 2022-09-05 17:28:55
 * Description:  This file is for providing the general config of dc and dp
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------  -------- --------------------------------------
 *  1.0  Wangzq     2022/12/20   Modify the format and establish the version
 */

#ifndef FX100DcDp_H
#define FX100DcDp_H

#include "fdc.h"
#include "fdp.h"
#include "ftypes.h"
#include "fparameters.h"
#include "fdcdp.h"

/************************** Constant Definitions *****************************/
#define FMEDIA_DEFAULT_PARAM_ERR FT_MAKE_ERRCODE(ErrModBsp, ErrBspMEDIA, 1)
#define FMEDIA_ERR_HPD_DISCONNECTED  FT_MAKE_ERRCODE(ErrModBsp, ErrBspMEDIA, 5)
#define FMEDIA_AUX_CONNECT_FAILED FT_MAKE_ERRCODE(ErrModBsp, ErrBspMEDIA, 7)
/************************** Constant Definitions *****************************/
#define FMEDIA_DCDP_SUCCESS FT_SUCCESS
#define FDCDP_PCIE_NUM  3

#ifdef __cplusplus
extern "C"
{
#endif

/**************************** Type Definitions *******************************/


/**************************** Type Definitions *******************************/
/*for x100 dc */

#define     FDCDP_ID0  0
#define     FDCDP_ID1  1
#define     FDCDP_ID2  2


#define     FDC_PCIE_CONTROL_ADDR_SHIFT              0x8000U    /*dc 控制器地址相对于BAR 基地址的偏移*/
#define     FDC_PCIE_CHANNEL_BASE_ADDR_SHIFT         0x1000U    /*dc 通道的基地址相对于dc 控制器基地址的偏移*/
#define     FDP_PCIE_CHANNEL_BASE_ADDR_SHIFT         0x3000U    /*dp 控制器的基地址相对于dc 控制器基地址的偏移*/
#define     FDP_PCIE_PHY_ADDR_SHIFT                  0x5000U    /*dp phy 地址相对于dc 控制器基地址的偏移*/

const FDcConfig *FtX100DcLookupConfig(u32 instance_id, uintptr pcie_alloc_addr);
const FDpConfig *FtX100DpLookupConfig(u32 instance_id, uintptr pcie_alloc_addr);

typedef struct
{
    /* fdc instace object */
    FDcCtrl dc_instance_p[FDCDP_PCIE_NUM];
    /* fdp instace object */
    FDpCtrl dp_instance_p[FDCDP_PCIE_NUM];
    /* u8 *fb_config[FDCDP_PCIE_NUM];*/
    FDcDpUserConfig  user_config[FDCDP_PCIE_NUM];
    /*the intr config of dcdp*/
    FMediaIntrConfig intr_event[FDCDP_INTR_MAX_NUM];
    /*connect status ,1 :connected,0:disconnected*/
    u32 connect_flg[FDCDP_PCIE_NUM];
    /* Device is ininitialized and ready*/
    u32 is_ready; 
} FX100DcDp;

/************************** Function Prototypes ******************************/
/*set the dcdp can use*/
FError FX100DcDpCfgInitialize(FX100DcDp *instance_p);

/*init the dcdp*/
FError FX100DcDpInitialize(FX100DcDp *instance_p, u32 channel);
/* deinit the DcDp */
FError FX100DcDpDeInitialize(FX100DcDp *instance_p, u32 id);

/*register the interrupt*/
void FX100DcDpRegisterHandler(FX100DcDp *instance_p, FDcDpIntrEventType type,FMediaIntrHandler  handler,void *param);

/*the interrupt handler*/
void FX100DcDpInterruptHandler(s32 vector, void *args);

/*enable the interrupt*/
void FX100DcDpIrqEnable(FX100DcDp *instance_p,u32 index, FDcDpIntrEventType intr_event_p);

/*the hotplug information*/
void FX100DcDpHotPlug(FX100DcDp *instance_p, u32 index, FDcDpConnectStatus connect_status);

/*the hotplug */
FError FX100DcDpHotPlugConnect(FX100DcDp *instance_p, u32 channel);
#ifdef __cplusplus
}
#endif

#endif

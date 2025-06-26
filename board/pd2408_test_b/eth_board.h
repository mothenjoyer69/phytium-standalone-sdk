/*
 * Copyright (C) 2025, Phytium Technology Co., Ltd.   All Rights Reserved.
 *
 * Licensed under the BSD 3-Clause License (the "License"); you may not use
 * this file except in compliance with the License. You may obtain a copy of
 * the License at
 *
 *     https://opensource.org/licenses/BSD-3-Clause
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 * 
 * 
 * FilePath: eth_board.h
 * Created Date: 2025-01-17 15:46:09
 * Last Modified: 2025-01-17 15:36:17
 * Description:  This file is for recording the mac config on the pd2301 test a board.
 * 
 * Modify History:
 *  Ver      Who         Date               Changes
 * -----  ----------   --------  ---------------------------------
 *  1.0   huangjin     2025/01/17          first release
 */
#ifndef  ETH_BOARD_H
#define  ETH_BOARD_H

#include "fparameters.h"
#include "lwip_port.h"

#ifdef __cplusplus
extern "C"
{
#endif

#define MAC_NUM 1

/* 网卡接口与实际控制器的对应关系 */
#define MAC_NUM0 0
#define MAC_NUM0_CONTROLLER         FXMAC0_MSG_ID

#ifdef CONFIG_ENABLE_FXMAC_V2
#define MAC_NUM0_LWIP_PORT_TYPE     LWIP_PORT_TYPE_XMAC_V2
#else
#define MAC_NUM0_LWIP_PORT_TYPE     LWIP_PORT_TYPE_XMAC
#endif

#define MAC_NUM0_MII_INTERFACE      LWIP_PORT_INTERFACE_SGMII

#ifdef __cplusplus
}
#endif

#endif   
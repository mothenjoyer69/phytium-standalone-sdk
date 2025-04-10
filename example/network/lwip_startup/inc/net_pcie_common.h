/*
 * Copyright : (C) 2023 Phytium Information Technology, Inc.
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
 * FilePath: net_pcie_common.h
 * Date: 2025-01-13 14:53:42
 * LastEditTime: 2025-01-13 17:46:03
 * Description:  This file is for net pcie example common definition
 *
 * Modify History:
 *  Ver      Who         Date                Changes
 * -----  ----------   --------   ---------------------------------
 *  1.0   huangjin     2025/01/13          first release
 */
#ifndef  NET_PCIE_COMMON_H
#define  NET_PCIE_COMMON_H

#include "fdebug.h"
#include "e1000e.h"
#include "fpcie_ecam.h"
#include "lwip_port.h"

#ifdef __cplusplus
extern "C"
{
#endif

#define FNET_DEBUG_TAG "NET_PCIE_TEST"
#define FNET_ERROR(format, ...)     FT_DEBUG_PRINT_E(FNET_DEBUG_TAG, format, ##__VA_ARGS__)
#define FNET_WARN(format, ...)      FT_DEBUG_PRINT_W(FNET_DEBUG_TAG, format, ##__VA_ARGS__)
#define FNET_INFO(format, ...)      FT_DEBUG_PRINT_I(FNET_DEBUG_TAG, format, ##__VA_ARGS__)
#define FNET_DEBUG(format, ...)     FT_DEBUG_PRINT_D(FNET_DEBUG_TAG, format, ##__VA_ARGS__)

#define PCI_CLASS_STORAGE_NET_AHCI 0x020000

#define ETH_NAME_PREFIX 'e'
#define PCIE_ETH_NAME_PREFIX 'p'

#define CONFIG_DEFAULT_INIT(config, driver_config, instance_id, interface_type)           \
		.config.magic_code = LWIP_PORT_CONFIG_MAGIC_CODE,  \
		.config.driver_type = driver_config,		  \
		.config.mac_instance = instance_id,                          \
		.config.mii_interface = interface_type, \
		.config.autonegotiation = 1,                       \
		.config.phy_speed = LWIP_PORT_SPEED_1000M,         \
		.config.phy_duplex = LWIP_PORT_FULL_DUPLEX, \
		.config.capability = LWIP_PORT_MODE_NAIVE, 

typedef struct
{
    UserConfig lwip_mac_config;
    u32 dhcp_en;
    char*  ipaddr;
    char*  netmask; 
    char*  gw;
    unsigned char mac_address[6];
    struct netif netif;
} BoardMacConfig;

/* 转化地址格式 */
void SetIP(ip_addr_t* ipaddr, ip_addr_t* gw, ip_addr_t* netmask, BoardMacConfig mac_config);

/*pcie and sata init function*/
FError FNetPcieInit(void);

#ifdef __cplusplus
}
#endif

#endif


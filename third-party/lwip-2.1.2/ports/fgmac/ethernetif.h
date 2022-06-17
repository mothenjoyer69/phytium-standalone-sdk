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
 * FilePath: ethernetif.h
 * Date: 2022-02-10 14:53:44
 * LastEditTime: 2022-02-25 11:46:18
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#ifndef __ETHERNETIF_H__
#define __ETHERNETIF_H__

#include "lwip/err.h"
#include "lwip/netif.h"
#include "fgmac.h"

struct ethernetif {
    struct eth_addr *ethaddr;
    FGmac *ethctrl;
};

err_t ethernetif_init(struct netif *netif);
void ethernetif_input(struct netif *netif);
struct pbuf *low_level_input(struct netif *netif);
void ethernetif_notify_conn_changed(struct netif *netif);

#endif
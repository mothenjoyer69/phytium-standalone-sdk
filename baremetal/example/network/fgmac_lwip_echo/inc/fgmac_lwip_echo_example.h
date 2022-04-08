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
 * FilePath: fgmac_lwip_echo_example.h
 * Date: 2022-02-10 14:53:41
 * LastEditTime: 2022-02-17 17:36:39
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */


#ifndef  EXAMPLE_FGMAC_LWIP_ECHO_EXAMPLE_H
#define  EXAMPLE_FGMAC_LWIP_ECHO_EXAMPLE_H

#ifdef __cplusplus
extern "C"
{
#endif

int FGmacLwipSetup(const char *ip, const char *netmask, const char *gateway, int exit_time);
int FGmacLwipRecv(int exit_time);
int FGmacLwipPing(const char *op_ip, int ping_times);

#ifdef __cplusplus
}
#endif

#endif
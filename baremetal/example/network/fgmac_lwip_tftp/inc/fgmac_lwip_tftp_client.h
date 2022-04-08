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
 * FilePath: fgmac_lwip_tftp_client.h
 * Date: 2022-02-10 14:53:41
 * LastEditTime: 2022-02-17 17:38:22
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#ifndef  EXAMPLE_FGMAC_LWIP_TFTP_CLIENT_H
#define  EXAMPLE_FGMAC_LWIP_TFTP_CLIENT_H

#ifdef __cplusplus
extern "C"
{
#endif

int FGmacTftpClientSetup(const char *ip, const char *srv_ip, const char *netmask, const char *gateway, 
                         const char* mount_point,
                         int exit_time);
int FGmacTftpClientGet(const char *file_name);

#ifdef __cplusplus
}
#endif

#endif
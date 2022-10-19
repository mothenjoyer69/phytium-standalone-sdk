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
 * FilePath: lwip_echo_example.h
 * Date: 2022-02-10 14:53:41
 * LastEditTime: 2022-02-17 17:36:39
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */


#ifndef  FMAC_LWIP_ECHO_EXAMPLE_H
#define  FMAC_LWIP_ECHO_EXAMPLE_H

#ifdef __cplusplus
extern "C"
{
#endif
    #include "lwip_port.h"
    int LwipEchoInit(UserConfig *UserConfig);
    int LwipEchoDeinit(void);
    void LwipEchoPing(int ping_times);

    void TimerInit(void);
    void TimerEnable(void);
    void TimerDisable(void);

#ifdef __cplusplus
}
#endif

#endif
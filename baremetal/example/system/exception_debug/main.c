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
 * FilePath: main.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:56:49
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
#warning "Please include sdkconfig.h"
#endif

#include "fprintk.h"
#include "fexception.h"
#include "fpsci.h"
#include "fsleep.h"

#include "shell_port.h"

#ifdef __aarch64__
void FExcSyncEndHandler(void)
{
    f_printk("reboot from Sync Error \r\n");
    fsleep_seconds(10);
    PsciCpuReset();
    return;
}
#else

void FExcDataAbortHandler(void)
{
    f_printk("reboot from Sync Error \r\n");
    fsleep_seconds(10);
    PsciCpuReset();
    return;    
}

#endif

int main()
{
#ifdef __aarch64__
    FExcRegisterSyncEndHandler(FExcSyncEndHandler);
#else
    FExcRegisterDataAbortEndHandler(FExcDataAbortHandler);
#endif
    LSUserShellLoop();
    return 0;
}
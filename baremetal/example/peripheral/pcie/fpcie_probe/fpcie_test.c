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
 * FilePath: fpcie_test.c
 * Date: 2022-02-10 14:55:11
 * LastEditTime: 2022-02-17 17:45:44
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */


#include "fpcie.h"
#include "fpcie_common.h"
#include "shell.h"
#include "string.h"
#include "stdio.h"
#include "strto.h"

FPcie pcie_obj;

static void FpcieInit()
{
    FPcieCfgInitialize(&pcie_obj, FPcieLookupConfig(FT_PCIE0_ID));
    FPcieFetchDeviceInBus(&pcie_obj, 0);
}

static void FPcieUsage()
{
	printf("usage:\r\n");
	printf("    pcie probe\r\n");
    printf("        -- probe pcie info\r\n");
    printf("    pcie getbar [bus] [vendor_id] [device_id] [bar_num]\r\n");
    printf("        -- get bar address\r\n");    
}

static int FPcieCmdEntry(int argc, char *argv[])
{
    int ret = 0;
    static int init_flg = 0; /* 初始化标志为 1 初始化完成 */
    if(argc < 2)
	{
		FPcieUsage();
        return -1;
	}


    if(!strcmp(argv[1], "probe"))
    {
        FpcieInit()  ;
        init_flg = 1 ;
    }
    else if(!strcmp(argv[1], "getbar"))
    {
        u32 bus = 0;
        u32 vendor_id = 0;
        u32 device_id = 0;
        u32 bar_num = 0;

        u32 device = 0;
        u32 function = 0;
        uintptr_t bar_addr ;
        
        if(init_flg == 0)
        {
            printf("Probe the pcie first \r\n") ;
            return -1;
        }

        if(argc < 6)
        {
            FPcieUsage();
            return -1;
        }

        bus = simple_strtoul(argv[2], NULL, 16);
        vendor_id = simple_strtoul(argv[3], NULL, 16);
        device_id = simple_strtoul(argv[4], NULL, 16);
        bar_num = simple_strtoul(argv[5], NULL, 16);

        if(bus>256)
        {
            printf("bus number is over 256 \r\n") ;
            return -1 ;
        }

        if(bar_num > 5)
        {
            printf("bar_num is over 5 \r\n") ;
            return -1 ;
        }

        ret = FPcieGetBusDeviceBarInfo(&pcie_obj, bus, vendor_id, device_id, \
                                bar_num, &device, &function, &bar_addr);
        if(ret == FT_SUCCESS)
        {
            printf("device %x ,function %x ,bar address %p \r\n",device,function,bar_addr) ;
        }
        else{
            printf("This function does not exist   \r\n") ;
        }
    }

    return ret ;
}


SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), pcie, FPcieCmdEntry, test pcie driver);
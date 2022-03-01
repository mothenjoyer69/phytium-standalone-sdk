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
 * LastEditTime: 2022-02-17 17:56:24
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */


#include "sys_init.h"
#include "ft_types.h"
#include "psci.h"
#include "shell.h"
#include "ft_debug.h"
#include "fsleep.h"
#include "f_printk.h"

#define LIBMETAL_MAIN_DEBUG_TAG "LIBMETAL_MAIN"
#define LIBMETAL_MAIN_DEBUG_I(format, ...) FT_DEBUG_PRINT_I(LIBMETAL_MAIN_DEBUG_TAG, format, ##__VA_ARGS__)
#define LIBMETAL_MAIN_DEBUG_W(format, ...) FT_DEBUG_PRINT_W(LIBMETAL_MAIN_DEBUG_TAG, format, ##__VA_ARGS__)
#define LIBMETAL_MAIN_DEBUG_E(format, ...) FT_DEBUG_PRINT_E(LIBMETAL_MAIN_DEBUG_TAG, format, ##__VA_ARGS__)

extern int shmem_demo() ;
extern int atomic_shmem_demo() ;
extern void TestLetterShell() ;


static int LibmetalApu(int argc, char *argv[])
{
    /* Wake up from a nuclear */
    if(PsciCpuOn(CONFIG_TARGET_CPU_ID,(uintptr)CONFIG_TARGET_CPU_FUNCATION_ADDR)!= 0)
    {
        LIBMETAL_MAIN_DEBUG_E("LibmetalApu test is failed") ;
        return -1 ;
    }
    
    fsleep_seconds(1);
    shmem_demo() ;
    atomic_shmem_demo() ;
    return 0 ;
} 

SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), LibmetalApu, LibmetalApu, LibmetalApu);




int main(void)
{
    s32 ret ;
    f_printk("hello world %p \r\n",&ret) ;
    ret = SysInit() ;
    if (ret)
    {
        LIBMETAL_MAIN_DEBUG_E("Failed to initialize system. \n");
		return ret;
    }
    TestLetterShell() ;
}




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
 * Date: 2023-09-25 14:53:41
 * LastEditTime: 2023-09-27 17:36:39
 * Description:  This file is for the template example functions
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   Huanghe    2023/12/29  first release
 */

#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif


#include <stdio.h>
#include "fcpu_info.h"
#include "fsleep.h"
#include "fcache.h"
#include "fspin.h"
#include "fatomic.h"

#define PRINT_CNT 10
#define FSPIN_LOCK_ADDR 0xC0000000 /* 锁地址 */

static FCpuLock *lock_private = (FCpuLock *)FSPIN_LOCK_ADDR;

int main()
{
    /* 按照混合异构部署的启动逻辑amp_config.json，此核心首先启动，所以对FSPIN_LOCK_ADDR的锁进行初始化操作 */
    FATOMIC_UNLOCK(lock_private->v);/* initialize, unlock the lock */
    u32 cpu_id ;
    u32 cnt = 0 ; 
    GetCpuId(&cpu_id);

    fsleep_millisec(10) ;/* 等待10ms，确保其他核心启动完毕,避免打印收到干扰 */

    while (cnt < PRINT_CNT)
    {
        while(FATOMIC_LOCK(lock_private->v,1));/* 等待锁空闲，再进行上锁操作 */
        printf("lock test core[%d] Hello %d, Phytium Standalone SDk!\r\n",cpu_id,cnt);
        cnt ++ ;
        FATOMIC_UNLOCK(lock_private->v);
    }
    
    fsleep_millisec(100) ;/* 等待100ms，确保其他核心自旋锁阶段打印完毕 */
    
    cnt = 0;
    while (cnt < PRINT_CNT)
    {
        printf("not lock test core[%d] Hello %d, Phytium Standalone SDk!\r\n",cpu_id,cnt);
        cnt ++ ;
    }
    printf("core[%d] test is over **********\n",cpu_id);
    
    return 0;
}
/*
 * Copyright (C) 2023, Phytium Technology Co., Ltd.   All Rights Reserved.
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
#include "fspin.h"
#include "fcpu_info.h"
#include "fsleep.h"
#include "fcache.h"
#include "fatomic.h"
#include "fdebug.h"
#include "fmmu.h"
#include "fgeneric_timer.h"
#include "fspin.h"

#define PRINT_CNT 10
#define FMCS_LOCK_ADDR 0xC0000000 /* mcs锁地址 */
#define FMCS_LOCK_SIZE 0x1000 /* mcs锁空间大小 */

#define FMCS_LOCK_NODE_ADDR 0xC0000A00 /* 当前核心的mcs锁node地址 */

#define FAMP_TEST_DEBUG_TAG "FAMP_TEST"
#define FAMP_TEST_ERROR(format, ...)     FT_DEBUG_PRINT_E(FAMP_TEST_DEBUG_TAG, format, ##__VA_ARGS__)

int main()
{
    /*Initialize spin lock in the startup core*/
    FMmuMap(FMCS_LOCK_ADDR,FMCS_LOCK_ADDR,FMCS_LOCK_SIZE,MT_NORMAL | MT_P_RW_U_RW | MT_NS) ;
    FMcsLockInit((mcs_lock_t *)FMCS_LOCK_ADDR);
    FDebugMcsLockNodeInit(FMCS_LOCK_NODE_ADDR);
    u32 cpu_id;
    u32 cnt = 0 ; 
    GetCpuId(&cpu_id);

    fsleep_millisec(15) ;/* 等待15ms，确保其他核心启动完毕,避免打印收到干扰 */

    while (cnt < PRINT_CNT)
    {
        LOG_SPIN_LOCK();/* 等待锁空闲，再进行上锁操作 */
        printf("lock printf test core[%d] Hello %d, Phytium Standalone SDk!\r\n",cpu_id,cnt);
        cnt ++ ;
        LOG_SPIN_UNLOCK();
    }
    
    fsleep_millisec(150) ;/* 等待其他核心自旋锁阶段打印完毕 */
    cnt = 0;
    while (cnt < PRINT_CNT)
    {
        FAMP_TEST_ERROR("lock FT_DEBUG_PRINT_I test core[%d] Hello %d, Phytium Standalone SDk!",cpu_id,cnt);
        cnt ++ ;
    }

    fsleep_millisec(550) ;/* 等待其他核心自旋锁阶段打印完毕 */
    
    cnt = 0;
    while (cnt < PRINT_CNT)
    {
        printf("not lock test core[%d] Hello %d, Phytium Standalone SDk!\r\n",cpu_id,cnt);
        cnt ++ ;
    }
    printf("core[%d] test is over **********\n",cpu_id);
    fsleep_millisec(1000) ;/* 等待1000ms，确保其他核心打印完毕 */
    printf("%s@%d: amp_tools_example example [success] !!! \r\n", __func__, __LINE__);
    return 0;
}
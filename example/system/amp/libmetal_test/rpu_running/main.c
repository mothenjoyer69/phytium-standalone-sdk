/*
 * Copyright (C) 2022, Phytium Technology Co., Ltd.   All Rights Reserved.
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
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:56:39
 * Description:  This file is for rpu running demo
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 
 */

#include "ftypes.h"
#include "../common/sys_init.h"
#include "./inc/rpu_running.h"
#include "fsleep.h"
#include "fdebug.h"

#define LIBMETAL_MAIN_DEBUG_TAG "LIBMETAL_MAIN"
#define LIBMETAL_MAIN_DEBUG_I(format, ...) FT_DEBUG_PRINT_I(LIBMETAL_MAIN_DEBUG_TAG, format, ##__VA_ARGS__)
#define LIBMETAL_MAIN_DEBUG_W(format, ...) FT_DEBUG_PRINT_W(LIBMETAL_MAIN_DEBUG_TAG, format, ##__VA_ARGS__)
#define LIBMETAL_MAIN_DEBUG_E(format, ...) FT_DEBUG_PRINT_E(LIBMETAL_MAIN_DEBUG_TAG, format, ##__VA_ARGS__)

int main(void)
{
    int ret = 0;
    ret = FLibmetalSysInit();
    if (ret)
    {
        LIBMETAL_MAIN_DEBUG_E("Failed to initialize system.\n");
        return ret;
    }

    ret = FRegisterMetalDevice();
    if (ret)
    {
        LIBMETAL_MAIN_DEBUG_E("Failed to register metal device. \n");
        return ret;
    }
    
    while (1)
    {
        LIBMETAL_MAIN_DEBUG_I("****************************************************\r\n");
        LIBMETAL_MAIN_DEBUG_I("****RPU waiting APU running waking_up_demo......****\r\n");
        LIBMETAL_MAIN_DEBUG_I("****************************************************\r\n");

        ret = ipi_waking_up_demod();/* Used to synchronize APU and RPU */
        if (ret < 0)
        {
            LIBMETAL_MAIN_DEBUG_E("ipi_waking_up_demod() failed.\n");
            goto out;
        }

        LIBMETAL_MAIN_DEBUG_I("\r\n******shmem_demod() running...\r\n");
        ret = shmem_demod();
        if (ret < 0)
        {
            LIBMETAL_MAIN_DEBUG_E("Shared memory demo failed.\n");
            goto out;
        }
        LIBMETAL_MAIN_DEBUG_I("\r\n      Shmem_demod() over.******\r\n");
        printf("\r\n\r\n");

        ret = ipi_waking_up_demod();/* Used to synchronize APU and RPU */
        if (ret < 0)
        {
            LIBMETAL_MAIN_DEBUG_E("ipi_waking_up_demod() failed.\n");
            goto out;
        }

        LIBMETAL_MAIN_DEBUG_I("\r\n******atomic_shmem_demod() running...\r\n");
        ret = atomic_shmem_demod();
        if (ret < 0)
        {
            LIBMETAL_MAIN_DEBUG_E("Shared memory atomic demo failed.\n");
            goto out;
        }
        LIBMETAL_MAIN_DEBUG_I("\r\n      atomic_shmem_demod() over.******\r\n");
        printf("\r\n\r\n");

        ret = ipi_waking_up_demod();/* Used to synchronize APU and RPU */
        if (ret < 0)
        {
            LIBMETAL_MAIN_DEBUG_E("ipi_waking_up_demod() failed.\n");
            goto out;
        }

        LIBMETAL_MAIN_DEBUG_I("\r\n******ipi_shmem_demod() running...\r\n");
        ret = ipi_shmem_demod();
        if (ret){
            LIBMETAL_MAIN_DEBUG_E("Shared memory ipi atomic demo failed.\n");
            goto out;
        }
        LIBMETAL_MAIN_DEBUG_I("\r\n      ipi_shmem_demod() over.******\r\n");
        printf("\r\n\r\n");

        ret = ipi_waking_up_demod();/* Used to synchronize APU and RPU */
        if (ret < 0)
        {
            LIBMETAL_MAIN_DEBUG_E("ipi_waking_up_demod() failed.\n");
            goto out;
        }

        LIBMETAL_MAIN_DEBUG_I("\r\n******ipi_latency_demod() running...\r\n");
        ret = ipi_latency_demod();
        if (ret){
            LIBMETAL_MAIN_DEBUG_E("IPI latency demo failed.\n");
            goto out;
        }
        LIBMETAL_MAIN_DEBUG_I("\r\n      ipi_latency_demod() over.******\r\n");
        printf("\r\n\r\n");

        ret = ipi_waking_up_demod();/* Used to synchronize APU and RPU */
        if (ret < 0)
        {
            LIBMETAL_MAIN_DEBUG_E("ipi_waking_up_demod() failed.\n");
            goto out;
        }

        LIBMETAL_MAIN_DEBUG_I("\r\n******shmem_latency_demod() running...\r\n");
        ret = shmem_latency_demod();
        if (ret){
            LIBMETAL_MAIN_DEBUG_E("Shared memory latency demo failed ret:%d.\n",ret);
            goto out;
        }
        LIBMETAL_MAIN_DEBUG_I("\r\n      shmem_latency_demod() over.******\r\n");
        printf("\r\n\r\n");

        ret = ipi_waking_up_demod();/* Used to synchronize APU and RPU */
        if (ret < 0)
        {
            LIBMETAL_MAIN_DEBUG_E("ipi_waking_up_demod() failed.\n");
            goto out;
        }
        
        LIBMETAL_MAIN_DEBUG_I("\r\n******shmem_throughput_demod() running...\r\n");
        ret = shmem_throughput_demod();
        if (ret){
            LIBMETAL_MAIN_DEBUG_E("Shared memory thoughput demo failed.\n");
            goto out;
        }
        fsleep_millisec(50);/*To printf() over*/
        LIBMETAL_MAIN_DEBUG_I("\r\n      shmem_throughput_demod() over...******\r\n");
        LIBMETAL_MAIN_DEBUG_I("\r\n");
    }
out:
    FLibmetalSysCleanup();
    return 0;
}
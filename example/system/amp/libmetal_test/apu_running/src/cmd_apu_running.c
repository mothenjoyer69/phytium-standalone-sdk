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
 * FilePath: cmd_apu_running.c
 * Date: 2023-03-06 14:40:46
 * LastEditTime: 2023-03-06 14:40:46
 * Description:  This file is for APU command of libmetal
 * 
 * Modify History: 
 *  Ver   Who           Date         Changes
 * ----- ------         --------    --------------------------------------
 * 1.0  liushengming    2023/03/06  init
 */

#include "strto.h"
#include "ftypes.h"
#include "fpsci.h"
#include "fdebug.h"
#include "fsleep.h"
#include "fprintk.h"
#include "../sdkconfig.h"
#include "../common/sys_init.h"
#include "../inc/apu_running.h"

#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#ifdef CONFIG_USE_LETTER_SHELL
#include "shell.h"
#endif

#define LIBMETAL_MAIN_DEBUG_TAG "LIBMETAL_MAIN"
#define LIBMETAL_MAIN_DEBUG_I(format, ...) FT_DEBUG_PRINT_I(LIBMETAL_MAIN_DEBUG_TAG, format, ##__VA_ARGS__)
#define LIBMETAL_MAIN_DEBUG_W(format, ...) FT_DEBUG_PRINT_W(LIBMETAL_MAIN_DEBUG_TAG, format, ##__VA_ARGS__)
#define LIBMETAL_MAIN_DEBUG_E(format, ...) FT_DEBUG_PRINT_E(LIBMETAL_MAIN_DEBUG_TAG, format, ##__VA_ARGS__)

static u32 core_mask = 0x0;

int FLibmetalExample(void)
{
    int ret ;

    ret = FLibmetalSysInit() ;
    if (ret)
    {
        LIBMETAL_MAIN_DEBUG_E("Failed to initialize system. \n");
        return ret;
    }

    ret = FRegisterMetalDevice();
    if (ret)
    {
        LIBMETAL_MAIN_DEBUG_E("Failed to register metal device. \n");
        return ret;
    }

    core_mask = 1 << CONFIG_TARGET_CPU_ID;

    ret = ipi_waking_up_demo(core_mask);/* Used to synchronize APU and RPU */
    if (ret < 0)
    {
        LIBMETAL_MAIN_DEBUG_E("ipi_waking_up_demod() failed.\n");
        goto out;
    }

    ret = shmem_demo();
    if (ret < 0)
    {
        LIBMETAL_MAIN_DEBUG_E("shmem_demo() failed.\n");
        goto out;
    }

    ret = ipi_waking_up_demo(core_mask);/* Used to synchronize APU and RPU */
    if (ret < 0)
    {
        LIBMETAL_MAIN_DEBUG_E("ipi_waking_up_demod() failed.\n");
        goto out;
    }

    ret = atomic_shmem_demo(core_mask);
    if (ret < 0)
    {
        LIBMETAL_MAIN_DEBUG_E("atomic_shmem_demo() failed.\n");
        goto out;
    }

    ret = ipi_waking_up_demo(core_mask);/* Used to synchronize APU and RPU */
    if (ret < 0)
    {
        LIBMETAL_MAIN_DEBUG_E("ipi_waking_up_demod() failed.\n");
        goto out;
    }

    ret = ipi_shmem_demo(core_mask);
    if (ret < 0)
    {
        LIBMETAL_MAIN_DEBUG_E("ipi_shmem_demo() failed.\n");
        goto out;
    }

    ret = ipi_waking_up_demo(core_mask);/* Used to synchronize APU and RPU */
    if (ret < 0)
    {
        LIBMETAL_MAIN_DEBUG_E("ipi_waking_up_demod() failed.\n");
        goto out;
    }

    ret = ipi_latency_demo(core_mask);
    if (ret < 0)
    {
        LIBMETAL_MAIN_DEBUG_E("ipi_latency_demo() failed.\n");
        goto out;
    }

    ret = ipi_waking_up_demo(core_mask);/* Used to synchronize APU and RPU */
    if (ret < 0)
    {
        LIBMETAL_MAIN_DEBUG_E("ipi_waking_up_demod() failed.\n");
        goto out;
    }

    ret = shmem_latency_demo(core_mask);
    if (ret < 0)
    {
        LIBMETAL_MAIN_DEBUG_E("shmem_latency_demo() failed.\n");
        goto out;
    }

    ret = ipi_waking_up_demo(core_mask);/* Used to synchronize APU and RPU */
    if (ret < 0)
    {
        LIBMETAL_MAIN_DEBUG_E("ipi_waking_up_demod() failed.\n");
        goto out;
    }

    ret = shmem_throughput_demo(core_mask);
    if (ret < 0)
    {
        LIBMETAL_MAIN_DEBUG_E("shmem_throughput_demo() failed.\n");
        goto out;
    }
out:
    FLibmetalSysCleanup();
    fsleep_millisec(500);
    if (ret != 0)
    {
        printf("%s@%d: libmetal example [failure] !!! \r\n", __func__, __LINE__);
    }
    else
    {
        printf("%s@%d: libmetal example [success] !!! \r\n", __func__, __LINE__);
    }
    return ret;
}

#ifdef CONFIG_USE_LETTER_SHELL

static void FLibmetalCmdUsage(void)
{
    printf("Usage:\r\n");
    printf("    libmetalapu \r\n");
    printf("        -- Running libmetal test.\r\n");
}

static int FLibmetalApu(int argc, char *argv[])
{
    int ret ;

    if (argc > 1)
    {
        FLibmetalCmdUsage();
        return -1;
    }

    ret = FLibmetalExample();
    
    return ret;
}

SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), libmetalapu, FLibmetalApu,test libmetalapu);

#endif

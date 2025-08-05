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
 * FilePath: psci_test.c
 * Created Date: 2023-06-25 09:27:28
 * Last Modified: 2025-08-05 10:44:59
 * Description:  This file is for
 *
 * Modify History:
 *  Ver      Who        Date               Changes
 * -----  ----------  --------  ---------------------------------
 * 1.0     huanghe   2023-06-27         first release
 * 1.1   kangkaiping 2025-08-05       add get cpuinfo
 */



#include "fpsci.h"
#include "psci_test.h"
#include "stdio.h"
#include "fcpu_info.h"
#include "../psci_slave/sdkconfig.h"//此处采用从核的sdkconfig.h文件中获取配置信息

#define CONFIG_IMAGE_CORE 1 /* 与amp_config.h中配置的core编号保持一致 */

int FPsciFeatureTest(void)
{
    int psci_version = 0;
    u32 cpu_id;
    unsigned long cpu_affinity ;
    int affinity_power_state = 0;
    GetCpuId(&cpu_id);
    GetCpuAffinity(cpu_id, (u64 *)&cpu_affinity) ;
    /* psci version */
    psci_version = FPsciVersion() ;
    printf("major is 0x%x,minor is 0x%x \r\n", FPSCI_MAJOR_VERSION(psci_version), FPSCI_MINOR_VERSION(psci_version)) ;
    /* psci affinity info */
    affinity_power_state = FPsciAffinityInfo(cpu_affinity, 0) ;
    printf("current core power state is 0x%x \r\n", affinity_power_state) ;
    printf("\n%s@%d: FPsciFeatureTest example [success].\r\n", __func__, __LINE__);

    return 0;
}


int FPsciHotplugTest(void)
{
    printf("core %d is hotunplugged , load address is 0x%x \r\n", CONFIG_IMAGE_CORE, CONFIG_IMAGE_LOAD_ADDRESS) ;
    return FPsciCpuMaskOn(1 << CONFIG_IMAGE_CORE, CONFIG_IMAGE_LOAD_ADDRESS) ;
}

#if defined(FAARCH64_USE)
int FPsciGetCpuInfo(void)
{
    struct FSmcccRes res;
    if(FPsciCpuVersion(&res,0) == 0)
    {
        printf("not support psci cpu version \r\n") ;
        return -1 ;
    }
    else
    {
        printf("psci cpu type is 0x%x \r\n", res.a1) ;
        printf("psci cpu id is  high_id: 0x%llx low_id: 0x%llx \r\n", res.a3,res.a2) ;
        return 0 ;
    }
}
#endif
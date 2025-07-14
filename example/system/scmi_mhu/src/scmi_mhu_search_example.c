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
 * FilePath: scmi_mhu_search_example.c
 * Date: 2023-07-27 14:53:42
 * LastEditTime: 2023-07-27 18:55:74
 * Description:  This file is for scmi mhu search example function implementation.
 *
 * Modify History:
 *  Ver     Who          Date             Changes
 * -----   ------      --------    --------------------------------------
 *  1.0   liqiaozhong  2023/7/27   add scmi mhu search example
 *  1.1   liusm        2023/12/01  Change the performance domain
 *  1.2   liusm        2025/02/25  Add function of clock and power domain
 */

/***************************** Include Files *********************************/
#include <string.h>
#include <stdio.h>
#include <stdbool.h>

#include "fsleep.h"
#include "fdebug.h"
#include "fmmu.h"
#include "fkernel.h"
#include "fprintk.h"
#include "fgeneric_timer.h"

#include "fmhu.h"
#include "fscmi.h"
#include "fparameters.h"
#include "sdkconfig.h"
#include "ferror_code.h"
#include "fscmi_base.h"
#include "fscmi_sensors.h"
#include "fscmi_perf.h"
#include "fscmi_power.h"

#include "scmi_mhu_search_example.h"
#include "fdebug.h"

#define SCMI_MHU_FCHAN_ID   0U
#define KHZ_TO_HZ   1000
#define MHZ_TO_HZ   1000000

static FScmi scmi;
static struct FScmiConfig scmi_config;

#define     SCMI_EXP_DEBUG_TAG "    SCMI_EXP"
#define     SCMI_EXP_DEBUG_I(format, ...) FT_DEBUG_PRINT_I( SCMI_EXP_DEBUG_TAG, format, ##__VA_ARGS__)
#define     SCMI_EXP_DEBUG_W(format, ...) FT_DEBUG_PRINT_W( SCMI_EXP_DEBUG_TAG, format, ##__VA_ARGS__)
#define     SCMI_EXP_DEBUG_E(format, ...) FT_DEBUG_PRINT_E( SCMI_EXP_DEBUG_TAG, format, ##__VA_ARGS__)
/************************** Function Prototypes ******************************/

/************************** Function *****************************************/
/* function of AP search SE by SCMI-MHU example */
int FScmiMhuSearchExample(void)
{
    FError ret;
    s64 temp;
    u32 i;
    u32 opp_num = 0; /* opp_num 0-3 ,You can get frequency from scmi.perf->dom_info->opp when you init first. Open menuconfig debug opp_num on INFO */
    u64 freq = 0; /* Save CPU frequency to printf */
    struct FScmiPerfInfo *pinfo;
    pinfo = &scmi.perf;
    u32 cpu_id = 0;

    GetCpuId(&cpu_id);
    printf("cpu_id:%d.\r\n",cpu_id);
    memset(&scmi, 0, sizeof(FScmi));
    scmi_config.mbox_type = FSCMI_MBOX_MHU_TYPE;
    scmi_config.share_mem = FSCMI_SHR_MEM_ADDR;

    FMhuGetDefConfig(&scmi.scmi_mhu.mhu.config, SCMI_MHU_FCHAN_ID);
    
    ret = FScmiCfgInitialize(&scmi, &scmi_config,TRUE);
    printf("SCMI share_mem:%p,base_addr:%p.\r\n",scmi.config.share_mem,scmi.scmi_mhu.mhu.config.base_addr);
    if (ret != FT_SUCCESS)
    {
        SCMI_EXP_DEBUG_E("FScmiCfgInitialize failed,ret:%x.\r\n",ret);
        return -2;
    }
    
    printf("SCMI Protocol v%d.%d '%s:%s' Firmware version 0x%x\n", scmi.revision.major_ver,
                                                                    scmi.revision.minor_ver,
                                                                    scmi.revision.vendor_id,
                                                                    scmi.revision.sub_vendor_id,
                                                                    scmi.revision.impl_ver);
    printf("Sensor Version %d.%d\n",scmi.sensors.major_ver, scmi.sensors.minor_ver);
    printf("Found sensors num:%d.\r\n", scmi.sensors.num_sensors);
    for ( i = 0; i < scmi.sensors.num_sensors; i++)
    {
        printf("FScmiSensorGet:id:%d,type:%d,name:%s.\r\n", scmi.sensors.sensor_info[i].id, scmi.sensors.sensor_info[i].type, scmi.sensors.sensor_info[i].name);
        ret = FScmiSensorGetTemp(&scmi, i, &temp);
        u32 zero_mark = 0;
        zero_mark = (temp >> 32) & 0x1;
        if (pinfo->major_ver == 2 && pinfo->minor_ver < 1)
        {
            if(!zero_mark)
                printf("Get temperature value:: %d °C.",temp & BIT_MASK(32));
            else
                printf("Get temperature value:: - %d °C.",temp & BIT_MASK(32));
        }
        else
        {
            /* 单位0.001摄氏度，需要除以1000转换为摄氏度 */
            if(!zero_mark)
                printf("Get temperature value:: %d °C.",(temp & BIT_MASK(32)) / 1000);
            else
                printf("Get temperature value:: - %d °C.",(temp & BIT_MASK(32)) / 1000);
        }
        if (ret != FT_SUCCESS)
        {
            return -2;
        }
    }

    printf("Perf Version %d.%d\n",scmi.perf.major_ver, scmi.perf.minor_ver);
    printf("Found perf num_domains:%d,power_scale_mw:%d.\r\n",scmi.perf.num_domains,scmi.perf.power_scale_mw);
    for (i = 0; i < scmi.perf.num_domains; i++)
    {
        struct FPerfDomInfo *dom = pinfo->dom_info + i;
        if (dom->mult_factor == KHZ_TO_HZ)
            printf("SCMI Perf opp_count:%d,sustained_freq:%u KHz,sustained_perf_level:%u KHz,mult_factor:%d Hz,name:%s.\n", dom->opp_count,
                                                                                                                            dom->sustained_freq,
                                                                                                                            dom->sustained_perf_level,
                                                                                                                            dom->mult_factor,
                                                                                                                            dom->name);
        else
            printf("SCMI Perf opp_count:%d,sustained_freq:%u Hz,sustained_perf_level:%u Hz,mult_factor:%d Hz,name:%s.\n", dom->opp_count,
                                                                                                                            dom->sustained_freq,
                                                                                                                            dom->sustained_perf_level,
                                                                                                                            dom->mult_factor,
                                                                                                                            dom->name);
        for (opp_num = 0; opp_num < dom->opp_count ; opp_num++)
        {
            FScmiDvfsFreqGet(&scmi, i, &freq);
            printf("FreqNow domains_id:%u,frep:%llu MHz.\r\n",i,freq/MHZ_TO_HZ);
            FScmiDvfsFreqSet(&scmi, i, FScmiPerfGetOppFreq(&scmi,i,opp_num));
            if (ret != FT_SUCCESS)
            {
                return -2;
            }
            else
            {
                fsleep_millisec(2);/*等待频率设置生效,延时量参考opp[opp_num].trans_latency_us*/
                printf("FreqSet domains_id:%u,frep:%llu MHz.\r\n",i,FScmiPerfGetOppFreq(&scmi,i,opp_num)/MHZ_TO_HZ);
                FScmiDvfsFreqGet(&scmi, i, &freq);
                if (ret != FT_SUCCESS)
                {
                    return -2;
                }
                else/* 运行性能检测程序 */
                {
                    if (i == 2)/*E2000平台，两个小核心属于CLUSTER2 */
                    {
                        /*code*/
                    }
                    printf("FreqGet domains_id:%d,frep:%llu MHz.\r\n", i , freq/MHZ_TO_HZ);
                }
            }
            printf("\r\n");
        }
    }
    printf("Power Version:%d.%d\r\n",scmi.power.major_ver, scmi.power.minor_ver);
    printf("Power domains_num:%d.\r\n",scmi.power.num_domains);
    for (i = 0; i < scmi.power.num_domains; i++)
    {
        u32 power_state = 0;
        
        if (i < FSCMI_MAX_PERF_DOMAINS)
            continue;
        ret = FScmiPowerStateGet(&scmi, i, &power_state);
        if (ret != FT_SUCCESS)
        {
            return -2;
        }
        printf("SCMI Power domain_id:%d,name:%s.\n", i,scmi.power.dom_info[i].name);
        printf("PowerStateGet power_state:0x%x.\r\n", power_state);
    }

    u64 clock_get;
    printf("Clock Version 0x%x\n",scmi.clock.version);
    printf("Found clock num_domains:%d.\r\n",scmi.clock.num_clocks);
    for (i = 0; i < scmi.clock.num_clocks; i++)
    {
        struct FClockDomainInfo *dom = &scmi.clock.clock_info[i];
        printf("SCMI Clock domain_id:%d,name:%s.\n", i,dom->name);

        ret = FScmiClockRateGet(&scmi, i, &clock_get);
        if (ret != FT_SUCCESS)
        {
            return -2;
        }
        printf("ClockRateGet domain_id:%d,rate:%lld Hz.\r\n", i, clock_get);
    }
    printf("Reset Version 0x%x\n",scmi.reset.version);
    printf("Reset domains_num:%d.\r\n",scmi.reset.num_domains);
    
    printf("SCMI MHU example test [success].\r\n");
    return ret;
}

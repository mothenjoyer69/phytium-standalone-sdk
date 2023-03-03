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
 * FilePath: scmi_mhu_example.c
 * Date: 2023-01-04 13:49:27
 * LastEditTime: 2023-01-04 13:49:28
 * Description:  This file is for runing scmi init、sersor、performance functions
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0 liushengming 2023/01/31 init
 */

#include "string.h"
#include "stdio.h"
#include "fsleep.h"
#include "fdebug.h"
#include "fmhu.h"
#include "fscmi.h"
#include "fparameters.h"
#include "sdkconfig.h"
#include "ferror_code.h"
#include "fscmi_base.h"
#include "fscmi_sensors.h"
#include "fscmi_perf.h"
#include "fmmu.h"
#include "fsleep.h"
#include "fprintk.h"

static FScmi scmi;

static struct FScmiConfig scmi_config;

/**
 * @name: FScmiRun
 * @msg:initialization and get sensor information
 * @return {*}
 * @param {u32} chan_id
 * @param {boolean} pollmode
 */
int FScmiRun(u32 chan_id,boolean pollmode)
{
    FError ret;
    s64 temp;
    u32 i;
    u32 max_perf = 0;
    u32 min_perf = 0;
    u32 opp_num = 0;/* opp_num 0-3 ,You can get frequency from scmi.perf->dom_info->opp when you init first. Open menuconfig debug opp_num on INFO */
    u64 freq=0;/* Save CPU frequency to printf */

    memset(&scmi, 0, sizeof(FScmi));
    scmi_config.mbox_type = FSCMI_MBOX_MHU_TYPE;
    scmi_config.share_mem = FSCMI_SHR_MEM_ADDR;

    FMhuGetDefConfig(&scmi.scmi_mhu.mhu.config, chan_id);
    
    ret = FScmiCfgInitialize(&scmi, &scmi_config);
    if (ret != FT_SUCCESS)
    {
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
        f_printk("Get temperature value:%lld `C.\r\n",temp);
        if (ret != FT_SUCCESS)
        {
            return -2;
        }
    }

    printf("Perf Version %d.%d\n",scmi.perf.major_ver, scmi.perf.minor_ver);
    printf("Found perf num_domains:%d,power_scale_mw:%d.\r\n",scmi.perf.num_domains,scmi.perf.power_scale_mw);
    for (i = 0; i < scmi.perf.num_domains; i++)
    {
        FScmiDvfsFreqSet(&scmi, i, FScmiPerfGetOppFreq(&scmi,i,opp_num), TRUE);
        if (ret != FT_SUCCESS)
        {
            return -2;
        }
        printf("FScmiDvfsFreqSet domains_id:%d,frep:%dHz.\r\n",i,FScmiPerfGetOppFreq(&scmi,i,opp_num));
    }
    fsleep_millisec(2);/*等待频率设置生效,延时量参考opp[opp_num].trans_latency_us*/
    for (i = 0; i < scmi.perf.num_domains; i++)
    {
        FScmiDvfsFreqGet(&scmi, i, &freq, TRUE);
        if (ret != FT_SUCCESS)
        {
            return -2;
        }
        f_printk("FScmiDvfsFreqGet domains_id:%d,frep:%lldhz.\r\n",i,freq);
    }
    return ret;
}
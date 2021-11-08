/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-08-25 13:28:18
 * @LastEditTime: 2021-08-25 17:17:55
 * @Description:  This files is for static config of rtc ctrl 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   Wangxiaodong   2021/8/25   init
 */
#include "parameters.h"
#include "frtc.h"

/* default configs of rtc ctrl */
const FRtcConfig FRtcConfigTbl =
{      
         .control_base_addr = RTC_CONTROL_BASE,
         .instance_name = "RTC"
};


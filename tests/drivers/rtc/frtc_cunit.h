/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-11-05 11:27:42
 * @LastEditTime: 2021-11-05 16:45:20
 * @Description:  This files is for ctrl of rtc functions
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   wangxiaodong 2021/11/5   init
 */
#ifndef BSP_FRTC_CUNIT_H
#define BSP_FRTC_CUNIT_H

#ifdef __cplusplus
extern "C"
{
#endif

#include "kernel.h"
#include "ft_types.h"
#include "ft_error_code.h"


/* Rtc register definitions */
FError FRtcCunitRegisterFun(void); 

#ifdef __cplusplus
}
#endif

#endif
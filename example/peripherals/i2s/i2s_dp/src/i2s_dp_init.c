/*
 * Copyright : (C) 2023 Phytium Information Technology, Inc.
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
 * FilePath: i2s_dp_init.c
 * Created Date: 2023-10-07 16:48:37
 * Last Modified: 2023-10-08 16:42:41
 * Description:  This file is for enable the dp for i2s
 *
 * Modify History:
 *   Ver      Who        Date               Changes
 * -----  ----------  --------  ---------------------------------
 */

#include <string.h>
#include <stdio.h>
#include "strto.h"

#include "fio.h"
#include "fparameters.h"
#include "fdebug.h"
#include "fkernel.h"
#include "fparameters_comm.h"
#include "fassert.h"

#include "finterrupt.h"
#include "fsleep.h"
#include "fcache.h"
#include "fmemory_pool.h"
#include "fcpu_info.h"

#include "fdcdp.h"
#include "fdc.h"
#include "fdp_hw.h"
#include "fdc_hw.h"
#include "fdc_common_hw.h"
#include "fdcdp_multi_display.h"

#include "i2s_dp_init.h"

/***************** Macros (Inline Functions) Definitions *********************/
static FDcDp dcdp_config;

/***************** functions*************************************************/


/**
 * @name: FMediaCtrlProbe
 * @msg:  init the media control
 * @return ret,FMEDIA_DP_SUCCESS means success
 */

FError FMediaInit(void)
{
    FError ret = FMEDIA_DCDP_SUCCESS;
    u32 mode_id;
    /*设置基本参数*/
    u32 channel = 1;
    u32 width = 640;
    u32 height = 480;
    u32 multi_mode = 0;
    u32 color_depth = 32;
    u32 refresh_rate = 60;

    FDcDpCfgInitialize(&dcdp_config);
    ret = FDcDpGetDefaultConfig(&dcdp_config);
    mode_id = FDcResToModeNum(width, height);
    ret = FDcDpSetBasicParam(&dcdp_config, width, height, color_depth, refresh_rate);
    ret = FDcDpInitial(&dcdp_config, channel, width, height, color_depth, multi_mode);

    return ret;
}

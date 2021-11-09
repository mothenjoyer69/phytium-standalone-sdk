/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-11-03 17:32:22
 * @LastEditTime: 2021-11-09 10:17:15
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#include "generic_timer.h"

#define SYS_TICKRATE_HZ 100
#define SYS_TICKINTR_PRIORITY  ((0x8 << 4) + 3 * 16)

void FSpimSetupSystick()
{
    /* 初始化system tick */
    GenericTimerSetupSystick(SYS_TICKRATE_HZ, NULL, SYS_TICKINTR_PRIORITY);    
}

u32 FSpimGetTick()
{
    return GenericGetTick();
}

u32 FSpimTickCastSeconds(u32 tick)
{
    return (u32)(tick / (u32)SYS_TICKRATE_HZ);
}

u32 FSpimTickCastMilliSec(u32 tick)
{
    return (u32)(tick % (u32) SYS_TICKRATE_HZ / (((u32)SYS_TICKRATE_HZ * 1 + 999) / 1000));
}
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
 * FilePath: timer_tacho_g.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 09:09:07
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include <string.h>
#include "parameters.h"
#include "ft_assert.h"
#include "timer_tacho_hw.h"
#include "timer_tacho.h"

void TimerGetDefConfig(u32 TimerID, TimerTachoConfig *pConfig)
{
    FASSERT((TimerID < TIMER_TACHO_NUM) && (NULL != pConfig));

    memset(pConfig, 0, sizeof(TimerTachoConfig));
    pConfig->Id = TimerID;
    pConfig->WorkMode  = TIMER_REG_TACHO_MODE_TIMER;
    pConfig->TimerMode = TIMER_REG_CNT_RESTART;
    pConfig->TimerBits = TIMER_REG_CNT_SERIES_32BIT;
    pConfig->CmpType = TIMER_REG_MODE_CYC;
    pConfig->ClearCnt  = FALSE;
    pConfig->ForceLoad = FALSE;
}

void TachoGetDefConfig(u32 TachoID, TimerTachoConfig *pConfig)
{
    FASSERT((TachoID < TIMER_TACHO_NUM) && (NULL != pConfig));

    memset(pConfig, 0, sizeof(TimerTachoConfig));
    pConfig->Id = TachoID;
    pConfig->WorkMode = TIMER_WORK_MODE_TACHO;
    pConfig->TimerMode = TIMER_REG_CNT_RESTART;
    pConfig->EdgeMode = TACHO_RISING_EDGE;
    pConfig->Debounce = 0;
    pConfig->ClearCnt  = FALSE;
    pConfig->ForceLoad = FALSE;    
}
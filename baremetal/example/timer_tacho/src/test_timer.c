/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-07-12 15:30:31
 * @LastEditTime: 2021-07-23 15:41:42
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include <string.h>
#include "ft_types.h"
#include "kernel.h"
#include "parameters.h"
#include "timer_tacho.h"
#include "timer_tacho_hw.h"
#include "generic_timer.h"

#if 0
#define MAX_32_VAL ((u32)0xffffffff)

static TimerTachoCtrl timer; 
static const u32 timerId = 0;

void CycCmpHandler(void *pPara)
{
    TimerTachoCtrl *pCtrl = (TimerTachoCtrl *)pPara;
    TIMER_DEBUG_I("cyc cmp intr, timer id: ", pCtrl->Config.Id);
}

void OnceCmpHandler(void *pPara)
{
    TimerTachoCtrl *pCtrl = (TimerTachoCtrl *)pPara;
    TIMER_DEBUG_I("once cmp intr, timer id: ", pCtrl->Config.Id);    
}

void RolloverHandler(void *pPara)
{
    TimerTachoCtrl *pCtrl = (TimerTachoCtrl *)pPara;
    TIMER_DEBUG_I("roll over cmp intr, timer id: ", pCtrl->Config.Id);      
}

#define TEST_RESTART_MODE //FREE_RUN
#define TEST_64_BIT_TIMER //32_BIT
#define TEST_CYC_CMP      //ONCE_RUN
#ifdef TEST_CYC_CMP
    #define TEST_CLEAR_CNT
#endif
#define TEST_REGISTER_INTR_HANDER
void TimerTest()
{
    u32 Ret = TIMER_SUCCESS;
#ifdef TEST_64_BIT_TIMER
    u64 CmpTick = (u64)(MAX_32_VAL - 0x1ffff);
#else
    u32 CmpTick = MAX_32_VAL - 0x1ffff;
#endif

    u32 StartTick = MAX_32_VAL - 0x2ffff;

    TimerTachoConfig *pConfig = &timer.Config;

    memset(&timer, 0, sizeof(timer));
    TimerGetDefConfig(timerId, pConfig);
    pConfig->WorkMode = TIMER_WORK_MODE_TIMER;

#ifdef TEST_RESTART_MODE
    pConfig->TimerMode = TIMER_RESTART;
#else
    pConfig->TimerMode = TIMER_FREE_RUN;
#endif

#ifdef TEST_64_BIT_TIMER
    pConfig->TimerBits = TIMER_64_BITS;
#else
    pConfig->TimerBits = TIMER_32_BITS;
#endif

#ifdef TEST_CYC_CMP
    pConfig->CmpType = TIMER_CYC_CMP;
#else
    pConfig->CmpType = TIMER_ONCE_CMP;
#endif

#ifdef TEST_CLEAR_CNT
    pConfig->ClearCnt = TRUE;
#else
    pConfig->ClearCnt  = FALSE;
#endif

    pConfig->ForceLoad = TRUE;    
    Ret  = TimerInit(&timer, pConfig);
#ifdef TEST_REGISTER_INTR_HANDER

#ifdef TEST_CYC_CMP
    TimerRegisterEvtCallback(&timer, TIMER_EVENT_CYC_CMP, CycCmpHandler);
#else
    TimerRegisterEvtCallback(&timer, TIMER_EVENT_ONCE_CMP, OnceCmpHandler);
#endif

    TimerRegisterEvtCallback(&timer, TIMER_EVENT_ROLL_OVER, RolloverHandler);
#endif

#ifdef TEST_64_BIT_TIMER
    Ret |= TimerSetPeriod64(&timer, CmpTick);
#else
    Ret |= TimerSetPeriod32(&timer, CmpTick);
#endif

    TimerSetStartVal(&timer, StartTick);

    if (TIMER_SUCCESS == Ret)
    {
        TimerStart(&timer);
    }
    
    TIMER_DEBUG_I("intr mask: 0x%x", TIMER_INTR_M_READ(&timer));    

    while (1)
    {
//         fsleep_millisec(100);
// #ifdef TEST_64_BIT_TIMER
//         TIMER_DEBUG_I("cur 64cnt: 0x%x", TimerGetCurCnt64(&timer));
// #else
//         TIMER_DEBUG_I("cur 32cnt: 0x%x", TimerGetCurCnt32(&timer));
// #endif
    }
}

void TachoTest()
{
    u32 Ret = TIMER_SUCCESS;

    TimerTachoConfig *pConfig = &timer.Config;
    memset(&timer, 0, sizeof(timer));
    TachoGetDefConfig(timerId, pConfig);

    pConfig->WorkMode = TIMER_WORK_MODE_TACHO;
    pConfig->TimerMode = TIMER_FREE_RUN;
    pConfig->TimerBits = TIMER_32_BITS;
    pConfig->EdgeMode = TACHO_FALLING_EDGE;
    pConfig->Debounce = 0x1;
    Ret  = TachoInit(&timer, pConfig);
    TachoSetCntPeriod(&timer, 0xfff);

    if (TIMER_SUCCESS == Ret)
    {
        TimerStart(&timer);
    }    

    while (1)
    {
        fsleep_millisec(100);
        TIMER_DEBUG_I("rpm: 0x%x", TachoGetFanRPM(&timer));
    }
}

void CaptureTest()
{
    u32 Ret = TIMER_SUCCESS;

    TimerTachoConfig *pConfig = &timer.Config;
    memset(&timer, 0, sizeof(timer));
    TachoGetDefConfig(timerId, pConfig); 

    pConfig->WorkMode = TIMER_WORK_MODE_CAPTURE;
    pConfig->TimerMode = TIMER_FREE_RUN;
    pConfig->TimerBits = TIMER_32_BITS;
    pConfig->EdgeMode = TACHO_FALLING_EDGE;
    pConfig->Debounce = 0x1; 
    Ret  = TachoInit(&timer, pConfig);   

    if (TIMER_SUCCESS == Ret)
    {
        TimerStart(&timer);
    }    

    while (1)
    {
        fsleep_millisec(100);
        TIMER_DEBUG_I("capture cnt: 0x%x", TachoGetCaptureCnt(&timer));
    }       
}

void SwitchModeTest()
{
    
}
#endif
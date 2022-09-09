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
 * FilePath: timer_tacho_example.h
 * Date: 2022-05-10 16:12:22
 * LastEditTime: 2022-05-10 17:08:32
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#ifndef  FTIMER_TACHO_H
#define  FTIMER_TACHO_H

#ifdef __cplusplus
extern "C"
{
#endif
/***************************** Include Files *********************************/

#include "ft_types.h"
#include "ftimer_tacho.h"
/************************** Constant Definitions *****************************/


/**************************** Type Definitions *******************************/

typedef struct
{
    u32     id;             /* id of timer */
    boolean bits32;         /*otherwise 64 bit*/
    boolean restartmode;    /*otherwise free-run*/
    boolean cyc_cmp;         /*otherwise once cmp*/
    boolean clear_cnt;       /*otherwise not clear*/
    boolean forceload;      /*otherwise not force-load*/
    u32 startcnt;           /*start cnt num*/
    u32 cmptick32;          /*32bit cnt num*/
    u64 cmptick64;          /*64bit cnt num*/
} TimerTestConfigs;

typedef struct 
{
    u32     id;             /* id of tacho */
    boolean work_mode;      /*tacho or capture*/
    boolean bits32;         /*otherwise 64 bit*/
    boolean restart_mode;    /*otherwise free-run*/
    u32     plus_num;  /* plus_num of period to calculate rpm */
	u8      edge_mode;      /* rising falling or double edge*/
	u8      jitter_level;       /* anti_jitter_number 0~3 */
    u8      captue_cnt;     /* capture mode,set the number of pulses to trigger interrupt */
} TachoTestConfigs;
/************************** Variable Definitions *****************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/
/* Timer API */
FError FTimerFunctionInit(u8 id,boolean time_mode,u64 times);
FError FTimerStartTest(u64 times, boolean ForceLoad);
void TimerEnableIntr(FTimerTachoCtrl *instance_p);
void TimerDisableIntr(FTimerTachoCtrl *instance_p);
void FTimerStopTest(void);
void FTimerDeInitTest(void);
void FTimerDebug(void);

/* Tacho API */
FError FTachoFunctionInit(u8 id, boolean tacho_mode);
static void FTachoSetMaxMin(u32 over_limt,u32 under_limt);
void TachoDisableIntr(FTimerTachoCtrl *instance_p);
void TachoEnableIntr(FTimerTachoCtrl *instance_p);
FError FTachoGetRPM(void);
void FTachoDeinitTest(void);
void FTachoPrintCaptureCnt(void);

#ifdef __cplusplus
}
#endif

#endif
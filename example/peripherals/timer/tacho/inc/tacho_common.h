/*
 * Copyright (C) 2022, Phytium Technology Co., Ltd.   All Rights Reserved.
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
 * FilePath: tacho_common.h
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:46:03
 * Description:  This file is for tacho common definition
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhangyan   2023/5/22   first release
 */

#include "fkernel.h"
#include "ferror_code.h"
#include "ftypes.h"
#include "fparameters.h"
#ifndef  TACHO_COMMON_H
#define  TACHO_COMMON_H


#if defined(CONFIG_PHYTIUMPI_FIREFLY_BOARD) || defined(CONFIG_PD2308_DEMO_BOARD)
#define TIMER_TACHO_ID FTACHO1_ID
#else
#error "Please select target platform"
#endif

#ifdef __cplusplus
extern "C"
{
#endif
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

#define MAX_32_VAL GENMASK(31, 0)
#define MAX_64_VAL GENMASK_ULL(63, 0)

#define TACHO_MAX   10000
#define TACHO_MIN   10
#define TACHO_PERIOD 1000000 /* 1000000/50000000 = 0.02s  20ms ticks period at 50Mhz pclk*/
#define CAPTURE_MAX 0x7f

/*init tacho */
FError FTachoFunctionInit(u8 id, u32 tacho_mode);
/*get the rpm*/
FError FTachoGetRPM(void);
/*deinit tacho*/
void FTachoDeinitTest(void);
/*get the capture count*/
void FTachoPrintCaptureCnt(void);

#ifdef __cplusplus
}
#endif

#endif
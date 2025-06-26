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
 * FilePath: sdio_tf_detect_example.h
 * Date: 2023-04-05 15:22:56
 * LastEditTime: 2023-04-07 13:49:25
 * Description:  This file is for sdio TF card detect example function definition.
 *
 * Modify History:
 *  Ver      Who        Date         Changes
 * -----    ------     --------    --------------------------------------
 *  1.0   liqiaozhong  2023/4/7    first commit with init and RW examples
 *  1.1   zhugengyu    2025/4/10   update for pd2408
 */

#ifndef  SDIF_TF_DETECT_EXAMPLE_H
#define  SDIF_TF_DETECT_EXAMPLE_H

/***************************** Include Files *********************************/
#include "ftypes.h"
#include "fkernel.h"
#include "sdkconfig.h"
#include "fparameters.h"
#include "fgeneric_timer.h"

#if defined(CONFIG_ENABLE_FSDIF)
#include "fsdif.h"
#elif defined(CONFIG_ENABLE_FSDIF_V2)
#include "fsdif_msg.h"
#endif

#ifdef __cplusplus
extern "C"
{
#endif

/************************** Constant Definitions *****************************/
#define SYS_TICKRATE_HZ        100
#define SD_WORK_IRQ            TRUE /* 0 for POLL mode, 1 for IRQ mode */
#define SD_WORK_DMA            TRUE /* 0 for PIO mode, 1 for DMA mode */
#ifdef CONFIG_PHYTIUMPI_FIREFLY_BOARD
#define SD_CONTROLLER_ID       FSDIO0_ID
#else
#define SD_CONTROLLER_ID       FSDIO1_ID
#endif

#if SD_WORK_DMA
#define SD_MAX_RW_BLK          1024U
#else
#define SD_MAX_RW_BLK          4U
#endif

#define SD_BENCH_TIMES         5U
#define SD_BENCH_SIZE          (u64)SZ_1M * 200ULL          
#define SD_BLOCK_SIZE          512UL /* most tested sd memory cards have 512 block size by default */
#define SDIO_BLOCK_SIZE        256UL /* most tested sdio cards have 256 block size by default */
#define SD_START_BLOCK         0 /* assing start block index \
                                    at least start from 500M address to protect firmware */
#define SD_USE_BLOCK           10
#define SD_TOTAL_BLOCKS        (SD_BENCH_SIZE / SD_BLOCK_SIZE)

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/
/* share buffer in different examples because they are space-consuming */
extern u8 rw_buf[SD_MAX_RW_BLK * SD_BLOCK_SIZE];
/***************** Macros (Inline Functions) Definitions *********************/
static inline u32 FSdifGetTick(void)
{
    return GenericTimerRead(GENERIC_TIMER_ID0);
}

static inline u32 FSdifTickCastSeconds(u32 tick)
{
    return (u32)(tick / (u32)GenericTimerFrequecy());
}

static inline u32 FSdifTickCastMilliSec(u32 tick)
{
    return (u32)(tick % (u32) GenericTimerFrequecy() / (((u32)GenericTimerFrequecy() * 1 + 999) / 1000));
}

/************************** Function Prototypes ******************************/


#ifdef __cplusplus
}
#endif

#endif

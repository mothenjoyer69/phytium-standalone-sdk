/*
 * Copyright : (C) 2023 Phytium Information Technology, Inc.
 * All Rights Reserved.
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
 * FilePath: sdif_emmc_cyclic_bench_example.c
 * Date: 2023-04-05 15:22:56
 * LastEditTime: 2023-04-07 13:49:25
 * Description:  This file is for eMMC bench example function implmentation.
 *
 * Modify History:
 *  Ver      Who        Date         Changes
 * -----    ------     --------    --------------------------------------
 *  1.0   zhugengyu   2025/03/15    first commit
 */

/***************************** Include Files *********************************/
#include <stdio.h>
#include <string.h>

#include "ftypes.h"
#include "fdebug.h"
#include "fassert.h"
#include "fparameters.h"
#include "fsleep.h"
#include "fio.h"
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#include "fsdif_timing.h"
#include "fsl_sdmmc.h"
#include "sdif_common.h"
#include "sdif_tf_detect_example.h"
/************************** Constant Definitions *****************************/
enum
{
    FSD_EXAMPLE_OK = 0,
    FSD_EXAMPLE_NOT_YET_INIT,
    FSD_EXAMPLE_INIT_FAILED,
    FSD_EXAMPLE_INVALID_PARAM,
    FSD_EXAMPLE_READ_WRITE_FAILED,
};

#define SDIF_BENCH_WRITE 1
#define SDIF_BENCH_READ  0
#define SD_CYCLIC_BENCH_SIZE          (u64)(SZ_1K * 64ULL)
#define SD_CYCLIC_BENCH_TIMES          3000
#define SD_CYCLIC_TOTAL_BLOCKS        (SD_CYCLIC_BENCH_SIZE / SD_BLOCK_SIZE)
#define SD_CYCLIC_LIMIT                15000
#define SD_CYCLIC_WARN                 10000
#define SD_PATTERN(x)                  ((x & 0xff) ^ 0x53)
/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/
static sdmmchost_config_t s_inst_config;
static sdmmc_mmc_t s_inst;
/***************** Macros (Inline Functions) Definitions *********************/
#define FSD_EXAMPLE_TAG "FSD_EXAMPLE"
#define FSD_ERROR(format, ...)   FT_DEBUG_PRINT_E(FSD_EXAMPLE_TAG, format, ##__VA_ARGS__)
#define FSD_WARN(format, ...)    FT_DEBUG_PRINT_W(FSD_EXAMPLE_TAG, format, ##__VA_ARGS__)
#define FSD_INFO(format, ...)    FT_DEBUG_PRINT_I(FSD_EXAMPLE_TAG, format, ##__VA_ARGS__)
#define FSD_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FSD_EXAMPLE_TAG, format, ##__VA_ARGS__)
/************************** Function Prototypes ******************************/

/************************** Function *****************************************/
/* function of eMMC detect example */
int FSdifEmmcCyclicBenchExample(u64 start_mb)
{
    status_t err = 0;
    s64 bench_rw = 0;
    u64 bench_blk = 0;
    u64 start_blk = (start_mb * SZ_1M) / SD_BLOCK_SIZE;
    u32 start_time;
    int run_times = SD_CYCLIC_BENCH_TIMES;
    u32 time_cast;
    int trans_time;
#if SDIF_BENCH_READ
    u32 read_warn = 0, read_timeout = 0, max_read_time = 0;
#endif
#if SDIF_BENCH_WRITE
    u32 write_warn = 0, write_timeout = 0, max_write_time = 0;
#endif

    FSdifTimingInit();
    SDMMC_OSAInit();

    memset(&s_inst_config, 0, sizeof(s_inst_config));
    memset(&s_inst, 0, sizeof(s_inst));

    s_inst_config.hostId = FSDIF0_ID;
#if defined(CONFIG_FSL_SDMMC_USE_FSDIF)
    s_inst_config.hostType = kSDMMCHOST_TYPE_FSDIF;
#elif defined(CONFIG_FSL_SDMMC_USE_FSDIF_V2)
    s_inst_config.hostType = kSDMMCHOST_TYPE_FSDIF_V2;
#endif
    s_inst_config.cardType = kSDMMCHOST_CARD_TYPE_EMMC;
    s_inst_config.enableDMA = SD_WORK_DMA;
    s_inst_config.enableIrq = SD_WORK_IRQ;
    s_inst_config.endianMode = kSDMMCHOST_EndianModeLittle;
    s_inst_config.maxTransSize = SD_MAX_RW_BLK * SD_BLOCK_SIZE;
    s_inst_config.defBlockSize = SD_BLOCK_SIZE;
    s_inst_config.cardClock = SD_CLOCK_100MHZ; /* clock <= 100MHz for this controller */

    err = MMC_CfgInitialize(&s_inst, &s_inst_config);
    if (kStatus_Success != err)
    {
        FSD_ERROR("Config SD failed, err = %d !!!", err);
        goto err_exit;
    }

    printf("eMMC card init success.\n");
    printf("Gtimer = %dHz\n", GenericTimerFrequecy());

#if SDIF_BENCH_WRITE
    start_blk = (start_mb * SZ_1M) / SD_BLOCK_SIZE;
    run_times = SD_CYCLIC_BENCH_TIMES;

    (void)MMC_WriteBlocks(&s_inst.card, rw_buf, 0, 10);

    while (run_times-- > 0)
    {
       if ((start_blk + SD_MAX_RW_BLK) > s_inst.card.userPartitionBlocks)
        {
            start_blk = 0; /* disk read finished, restart */
        }

        /* do write bench */
        {
            printf("[%d/%d] Writing the  %c%c%c%c %"PRId64" KB data (Blocks: %"PRId64" ~ %"PRId64"), waiting...\r\n", 
                    (SD_CYCLIC_BENCH_TIMES - run_times), SD_CYCLIC_BENCH_TIMES,
                    s_inst.card.cid.productName[0], s_inst.card.cid.productName[1],
                    s_inst.card.cid.productName[2], s_inst.card.cid.productName[3],
                    SD_CYCLIC_BENCH_SIZE / SZ_1K, 
                    start_blk,
                    start_blk + SD_CYCLIC_TOTAL_BLOCKS);
            start_time = FSdifGetTick();
            
            bench_blk = start_blk;

            while (bench_blk < (start_blk + SD_CYCLIC_TOTAL_BLOCKS))
            {
                /* how many blocks to be wrote this time */
                bench_rw = (bench_blk + SD_MAX_RW_BLK) <= (start_blk + SD_CYCLIC_TOTAL_BLOCKS) ?
                            SD_MAX_RW_BLK : (start_blk + SD_CYCLIC_TOTAL_BLOCKS - bench_blk);

                memset(rw_buf, SD_PATTERN(run_times), SD_BLOCK_SIZE * bench_rw);
                err = MMC_WriteBlocks(&s_inst.card, rw_buf, bench_blk, bench_rw);
                if (kStatus_Success != err)
                {
                    FSD_ERROR("eMMC write fail.");
                    err = FSD_EXAMPLE_READ_WRITE_FAILED;
                    goto err_exit;
                }

                bench_blk += bench_rw;
            }

            time_cast = FSdifGetTick() - start_time;
            trans_time = time_cast / 50; /* us */

            if (trans_time > SD_CYCLIC_LIMIT)
            {
                write_timeout++;
                FSD_ERROR("ERR %dus \r\n", trans_time);
            }
            else if (trans_time > SD_CYCLIC_WARN)
            {
                write_warn++;
                printf("WARN %dus \r\n", trans_time);
            }
            else
            {
                printf("OK %dus \r\n", trans_time);
            }

            max_write_time = (max_write_time < trans_time) ? trans_time : max_write_time;
        }

        fsleep_millisec(60);
        start_blk += SD_CYCLIC_TOTAL_BLOCKS; /* move to read and write next group of blocks */
    }
#endif

#if SDIF_BENCH_READ
    start_blk = (start_mb * SZ_1M) / SD_BLOCK_SIZE;
    run_times = SD_CYCLIC_BENCH_TIMES;
    while (run_times-- > 0)
    {
       if ((start_blk + SD_MAX_RW_BLK) > s_inst.card.userPartitionBlocks)
        {
            start_blk = 0; /* disk read finished, restart */
        }

        /* do read bench */
        {
            printf("Reading the %c%c%c%c %"PRId64" KB data (Blocks: %"PRId64" ~ %"PRId64"), waiting...\r\n", 
                    s_inst.card.cid.productName[0], s_inst.card.cid.productName[1],
                    s_inst.card.cid.productName[2], s_inst.card.cid.productName[3],
                    SD_CYCLIC_BENCH_SIZE / SZ_1K,
                    start_blk,
                    start_blk + SD_CYCLIC_TOTAL_BLOCKS);
            start_time = FSdifGetTick();

            bench_blk = start_blk;

            while (bench_blk < (start_blk + SD_CYCLIC_TOTAL_BLOCKS))
            {
                /* how many blocks to be wrote this time */
                bench_rw = (bench_blk + SD_MAX_RW_BLK) <= (start_blk + SD_CYCLIC_TOTAL_BLOCKS) ?
                            SD_MAX_RW_BLK : (start_blk + SD_CYCLIC_TOTAL_BLOCKS - bench_blk);

                memset(rw_buf, 0U, SD_BLOCK_SIZE * bench_rw);
                err = MMC_ReadBlocks(&s_inst.card, rw_buf, bench_blk, bench_rw);
#if SDIF_BENCH_WRITE
                if ((kStatus_Success != err) || 
                    (rw_buf[0] != SD_PATTERN(run_times)) || 
                    (rw_buf[bench_rw * SD_BLOCK_SIZE - 1] != SD_PATTERN(run_times)))
#else
                if (kStatus_Success != err)
#endif
                {
                    FSD_ERROR("eMMC read fail. 0x%x != 0x%x, 0x%x != 0x%x",
                            rw_buf[0], SD_PATTERN(run_times),
                            rw_buf[bench_rw * SD_BLOCK_SIZE - 1], SD_PATTERN(run_times));
                    err = FSD_EXAMPLE_READ_WRITE_FAILED;
                    goto err_exit;
                }

                bench_blk += bench_rw;
            }

            time_cast = FSdifGetTick() - start_time;
            trans_time = (double)time_cast / 50; /* us */

            if (trans_time > SD_CYCLIC_LIMIT)
            {
                write_timeout++;
                FSD_ERROR("ERR %dus", trans_time, SD_CYCLIC_LIMIT);
            }
            else if (trans_time > SD_CYCLIC_WARN)
            {
                read_warn++;
                printf("WARN %dus \r\n", trans_time);
            }
            else
            {
                printf("OK %dus [0x%x ~ 0x%x]\r\n", trans_time, rw_buf[0], rw_buf[bench_rw * SD_BLOCK_SIZE - 1]);
            }

            max_read_time = (max_read_time < trans_time) ? trans_time : max_read_time;
        }

        fsleep_millisec(60);
        start_blk += SD_CYCLIC_TOTAL_BLOCKS; /* move to read and write next group of blocks */
    }
#endif

    printf("%s@%d: SD eMMC bench example [success].\r\n", __func__, __LINE__);
    printf("    Times: %d IRQ: %d DMA: %d freq: %dMHz blocks: %d\r\n", 
            SD_CYCLIC_BENCH_TIMES, SD_WORK_IRQ, SD_WORK_DMA, s_inst_config.cardClock / 1000000,
            SD_MAX_RW_BLK);
#if SDIF_BENCH_WRITE
    printf("    Write: OK: %d, max: %d warn: %d (> %dus), timeout: %d(> %dus) \r\n", 
            (SD_CYCLIC_BENCH_TIMES - write_warn - write_timeout),
            max_write_time,
            write_warn,
            SD_CYCLIC_WARN,
            write_timeout,
            SD_CYCLIC_LIMIT);
#endif
#if SDIF_BENCH_READ
    printf("    Read: OK: %d, max: %d warn: %d(> %dus), timeout: %d(> %dus) \r\n",
            (SD_CYCLIC_BENCH_TIMES - read_warn - read_timeout),
            max_read_time,
            read_warn,
            SD_CYCLIC_WARN,
            read_timeout,
            SD_CYCLIC_LIMIT);
#endif

err_exit:
    if (kStatus_Success != err)
    {
        FSD_ERROR("eMMC bench fail.");
        printf("%s@%d: SD eMMC bench example [failure].\r\n", __func__, __LINE__);
    }

    MMC_Deinit(&s_inst.card);
    SDMMC_OSADeInit();
    FSdifTimingDeinit();

    return err;
}
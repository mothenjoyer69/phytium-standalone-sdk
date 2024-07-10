/*
 * Copyright : (C) 2023 Phytium Information Technology, Inc.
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
 * FilePath: sdif_emmc_bench_example.c
 * Date: 2023-04-05 15:22:56
 * LastEditTime: 2023-04-07 13:49:25
 * Description:  This file is for eMMC bench example function implmentation.
 *
 * Modify History:
 *  Ver      Who        Date         Changes
 * -----    ------     --------    --------------------------------------
 *  1.0   zhugengyu   2023/10/10    first commit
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
#define SDIF_BENCH_READ  1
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
int FSdifEmmcBenchExample(u64 start_mb)
{
    int ret = 0;
    status_t err = 0;
    s64 bench_rw = 0;
    u64 bench_blk = 0;
    u64 start_blk = (start_mb * SZ_1M) / SD_BLOCK_SIZE;
    u32 start_time;
    int run_times = SD_BENCH_TIMES;
    u32 time_cast;
    double trans_time, trans_speed;

    FSdifTimingInit();
    SDMMC_OSAInit();

    memset(&s_inst_config, 0, sizeof(s_inst_config));
    memset(&s_inst, 0, sizeof(s_inst));

    s_inst_config.hostId = FSDIF0_ID;
    s_inst_config.hostType = kSDMMCHOST_TYPE_FSDIF;
    s_inst_config.cardType = kSDMMCHOST_CARD_TYPE_EMMC;
    s_inst_config.enableDMA = SD_WORK_DMA;
    s_inst_config.enableIrq = SD_WORK_IRQ;
    s_inst_config.timeTuner = FSdifGetTimingSetting;
    s_inst_config.endianMode = kSDMMCHOST_EndianModeLittle;
    s_inst_config.maxTransSize = SD_MAX_RW_BLK * SD_BLOCK_SIZE;
    s_inst_config.defBlockSize = SD_BLOCK_SIZE;
    s_inst_config.cardClock = FSDIF_CLK_SPEED_100_MHZ; /* clock <= 100MHz for this controller */

    err = MMC_CfgInitialize(&s_inst, &s_inst_config);
    if (kStatus_Success != err)
    {
        FSD_ERROR("Config SD failed, err = %d !!!", err);
        goto err_exit;
    }

    printf("eMMC card init success.\n");

    while (run_times-- > 0)
    {
       if ((start_blk + SD_MAX_RW_BLK) > s_inst.card.userPartitionBlocks)
        {
            start_blk = 0; /* disk read finished, restart */
        }

#if SDIF_BENCH_WRITE
        /* do write bench */
        {
            for (u32 i = 0; i < SD_MAX_RW_BLK; i++) /* copy string to write buffer as each block */
            {
                memset(rw_buf + i * SD_BLOCK_SIZE, ((start_blk + i) & 0xff), SD_BLOCK_SIZE);
            }

            printf("Writing the %s %"PRId64" MB data (Blocks: %"PRId64" ~ %"PRId64"), waiting...\r\n", 
                    s_inst.card.cid.productName, 
                    SD_BENCH_SIZE / SZ_1M, 
                    start_blk,
                    start_blk + SD_TOTAL_BLOCKS);
            start_time = FSdifGetTick();
            
            bench_blk = start_blk;

            while (bench_blk < (start_blk + SD_TOTAL_BLOCKS))
            {
                /* how many blocks to be wrote this time */
                bench_rw = (bench_blk + SD_MAX_RW_BLK) <= (start_blk + SD_TOTAL_BLOCKS) ?
                            SD_MAX_RW_BLK : (start_blk + SD_TOTAL_BLOCKS - bench_blk);

                err = MMC_WriteBlocks(&s_inst.card, rw_buf, bench_blk, bench_rw);
                if (kStatus_Success != err)
                {
                    FSD_ERROR("eMMC write fail.");
                    ret = FSD_EXAMPLE_READ_WRITE_FAILED;
                    goto err_exit;
                }

                bench_blk += bench_rw;
            }

            time_cast = FSdifGetTick() - start_time;
            trans_time = (double)time_cast / GenericTimerFrequecy();
            trans_speed = (double)SD_BENCH_SIZE / SZ_1M / trans_time;
            printf("Write benchmark success, total time: %d.%03dSec, total size: %d MB, speed: %d MB/sec\r\n",
                    FSdifTickCastSeconds(time_cast),
                    FSdifTickCastMilliSec(time_cast),
                    (int)(SD_BENCH_SIZE / SZ_1M),
                    (int)trans_speed); /* this forced type casting is to avoid floating-point printing error */
        }
#endif

#if SDIF_BENCH_READ
        /* do read bench */
        {
            printf("Reading the %s %"PRId64" MB data (Blocks: %"PRId64" ~ %"PRId64"), waiting...\r\n", 
                    s_inst.card.cid.productName, 
                    SD_BENCH_SIZE / SZ_1M,
                    start_blk,
                    start_blk + SD_TOTAL_BLOCKS);
            start_time = FSdifGetTick();

            bench_blk = start_blk;

            while (bench_blk < (start_blk + SD_TOTAL_BLOCKS))
            {
                /* how many blocks to be wrote this time */
                bench_rw = (bench_blk + SD_MAX_RW_BLK) <= (start_blk + SD_TOTAL_BLOCKS) ?
                            SD_MAX_RW_BLK : (start_blk + SD_TOTAL_BLOCKS - bench_blk);

                err = MMC_ReadBlocks(&s_inst.card, rw_buf, bench_blk, bench_rw);
                if ((kStatus_Success != err) /*|| 
                    (rw_buf[0] != (bench_blk & 0xff)) || 
                    (rw_buf[bench_rw * SD_BLOCK_SIZE - 1] != ((bench_blk + bench_rw - 1) & 0xff))*/)
                {
                    FSD_ERROR("eMMC read fail. 0x%x != 0x%x, 0x%x != 0x%x",
                            rw_buf[0], (bench_blk & 0xff),
                            rw_buf[bench_rw * SD_BLOCK_SIZE - 1], ((bench_blk + bench_rw) & 0xff));
                    ret = FSD_EXAMPLE_READ_WRITE_FAILED;
                    goto err_exit;
                }

                bench_blk += bench_rw;
            }

            time_cast = FSdifGetTick() - start_time;
            trans_time = (double)time_cast / GenericTimerFrequecy();
            trans_speed = (double)SD_BENCH_SIZE / SZ_1M / trans_time;
            printf("Read benchmark success, total time: %d.%03dSec, total size: %d MB, speed: %d MB/sec\r\n",
                    FSdifTickCastSeconds(time_cast),
                    FSdifTickCastMilliSec(time_cast),
                    (int)(SD_BENCH_SIZE / SZ_1M),
                    (int)trans_speed); /* this forced type casting is to avoid floating-point printing error */
        }
#endif

        start_blk += SD_TOTAL_BLOCKS; /* move to read and write next group of blocks */
    }

    printf("%s@%d: SD eMMC bench example [success].\r\n", __func__, __LINE__);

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
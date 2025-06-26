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
 * FilePath: sdif_emmc_read_write_example.c
 * Date: 2023-04-05 15:22:56
 * LastEditTime: 2023-04-07 13:49:25
 * Description:  This file is for eMMC read write example function implmentation.
 *
 * Modify History:
 *  Ver      Who        Date         Changes
 * -----    ------     --------    --------------------------------------
 *  1.0   zhugengyu   2023/10/10    first commit
 *  1.1   zhugengyu   2025/4/10     update for pd2408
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

#define SD_RW_BLK_NUM       1U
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
int FSdifEmmcReadWriteExample(void)
{
    status_t err = 0;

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
        FSD_ERROR("Init SD failed, err = %d !!!", err);
        goto err_exit;
    }

    /* do read and write operation */
    {
        printf("eMMC init success.\n");
        for (u32 i = 0; i < 2; i++) /* copy string to write buffer as each block */
        {
            memset(rw_buf + i * SD_BLOCK_SIZE, (SD_START_BLOCK + i + 1), SD_BLOCK_SIZE);
        }

        err = MMC_WriteBlocks(&s_inst.card, rw_buf, SD_START_BLOCK, SD_RW_BLK_NUM);
        if (kStatus_Success != err)
        {
            FSD_ERROR("TF card write fail.");
            err = FSD_EXAMPLE_READ_WRITE_FAILED;
            goto err_exit;
        }

        err = MMC_ReadBlocks(&s_inst.card, rw_buf, SD_START_BLOCK, SD_RW_BLK_NUM);
        if ((kStatus_Success == err))
        {
            FtDumpHexByte(rw_buf, SD_BLOCK_SIZE * min((u32)2, (u32)3));
            printf("%s@%d: SD eMMC read and write example [success].\r\n", __func__, __LINE__);
        }
        else
        {
            FSD_ERROR("eMMC read fail.");
            err = FSD_EXAMPLE_READ_WRITE_FAILED;
            goto err_exit;
        }
    }

err_exit:
    if (err)
    {
        printf("%s@%d: SD eMMC read and write example [failure].\r\n", __func__, __LINE__);
    }

    MMC_Deinit(&s_inst.card);
    SDMMC_OSADeInit();
    FSdifTimingDeinit();

    return err;
}
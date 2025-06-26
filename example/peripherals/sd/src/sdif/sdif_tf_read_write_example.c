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
 * FilePath: sdif_tf_read_write_example.c
 * Date: 2023-04-05 15:22:56
 * LastEditTime: 2023-04-07 13:49:25
 * Description:  This file is for sdio TF card read and write example function implmentation.
 *
 * Modify History:
 *  Ver      Who        Date         Changes
 * -----    ------     --------    --------------------------------------
 *  1.0   liqiaozhong  2023/4/7    first commit with init and RW examples
 *  1.1   liqiaozhong  2023/8/11   update according to phytiumpi
 *  2.0   zhugengyu    2023/10/10  replace sdmmc component as fsl_sdmmc
 *  2.1   huangjin     2023/12/22  update according to pd2308
 *  2.2   zhugengyu    2025/4/10     update for pd2408
 */

/***************************** Include Files *********************************/
#include <stdio.h>
#include <string.h>

#include "ftypes.h"
#include "fdebug.h"
#include "fassert.h"
#include "fio.h"
#include "fparameters.h"
#include "fkernel.h"

#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#include "fsdif_timing.h"
#include "fsl_sdmmc.h"
#include "sdif_common.h"
#include "sdif_tf_read_write_example.h"
/************************** Constant Definitions *****************************/
enum
{
    FSD_EXAMPLE_OK = 0,
    FSD_EXAMPLE_NOT_YET_INIT,
    FSD_EXAMPLE_INIT_FAILED,
    FSD_EXAMPLE_INVALID_PARAM,
    FSD_EXAMPLE_READ_WRITE_FAILED,
};

                               
/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/
static sdmmchost_config_t s_inst_config;
static sdmmc_sd_t s_inst;   
/***************** Macros (Inline Functions) Definitions *********************/
#define FSD_EXAMPLE_TAG "FSD_EXAMPLE"
#define FSD_ERROR(format, ...)   FT_DEBUG_PRINT_E(FSD_EXAMPLE_TAG, format, ##__VA_ARGS__)
#define FSD_WARN(format, ...)    FT_DEBUG_PRINT_W(FSD_EXAMPLE_TAG, format, ##__VA_ARGS__)
#define FSD_INFO(format, ...)    FT_DEBUG_PRINT_I(FSD_EXAMPLE_TAG, format, ##__VA_ARGS__)
#define FSD_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FSD_EXAMPLE_TAG, format, ##__VA_ARGS__)
/************************** Function Prototypes ******************************/
#ifdef CONFIG_PHYTIUMPI_FIREFLY_BOARD
#error "Do not use this example in PhytiumPI, firmware in SD card might be damaged !!!"
#endif
/************************** Function *****************************************/
/* function of TF card read and write example */
int FSdifTfCardReadWriteExample(boolean is_uhs_card, uint32_t card_clock)
{
    status_t err = 0;

    FSdifTimingInit();
    SDMMC_OSAInit();

    memset(&s_inst_config, 0, sizeof(s_inst_config));
    memset(&s_inst, 0, sizeof(s_inst));

#if defined(CONFIG_E2000D_DEMO_BOARD) || defined(CONFIG_E2000Q_DEMO_BOARD)
    s_inst_config.hostId = FSDIF1_ID;
#else
    s_inst_config.hostId = FSDIF0_ID;
#endif
#if defined(CONFIG_FSL_SDMMC_USE_FSDIF)
    s_inst_config.hostType = kSDMMCHOST_TYPE_FSDIF;
#elif defined(CONFIG_FSL_SDMMC_USE_FSDIF_V2)
    s_inst_config.hostType = kSDMMCHOST_TYPE_FSDIF_V2;
#endif
    s_inst_config.cardType = kSDMMCHOST_CARD_TYPE_MICRO_SD;
    s_inst_config.enableDMA = SD_WORK_DMA;
    s_inst_config.enableIrq = SD_WORK_IRQ;
    s_inst_config.endianMode = kSDMMCHOST_EndianModeLittle;
    s_inst_config.maxTransSize = SD_MAX_RW_BLK * SD_BLOCK_SIZE;
    s_inst_config.defBlockSize = SD_BLOCK_SIZE;
    s_inst_config.cardClock = card_clock;
    s_inst_config.isUHSCard = is_uhs_card;

    err = SD_CfgInitialize(&s_inst, &s_inst_config);
    if (kStatus_Success != err)
    {
        FSD_ERROR("Init SD failed, err = %d !!!", err);
        goto err_exit;
    }
    
    /* do read and write operation */
    {
        printf("TF card init success.\n");

        for (u32 i = 0; i < SD_USE_BLOCK; i++) /* copy string to write buffer as each block */
        {
            memset(rw_buf + i * SD_BLOCK_SIZE, (SD_START_BLOCK + i + 1), SD_BLOCK_SIZE);
        }

        err = SD_WriteBlocks(&s_inst.card, rw_buf, SD_START_BLOCK, SD_USE_BLOCK);
        if (kStatus_Success != err)
        {
            FSD_ERROR("TF card write fail.");
            err = FSD_EXAMPLE_READ_WRITE_FAILED;
            goto err_exit;
        }

        memset(rw_buf, 0, sizeof(rw_buf));

        err = SD_ReadBlocks(&s_inst.card, rw_buf, SD_START_BLOCK, SD_USE_BLOCK);
        if ((kStatus_Success == err))
        {
            FtDumpHexByte(rw_buf, SD_BLOCK_SIZE * min((u32)2, (u32)SD_USE_BLOCK));
            printf("%s@%d: SD TF card read and write example [success].\r\n", __func__, __LINE__);
        }
        else
        {
            FSD_ERROR("TF card read fail.");
            err = FSD_EXAMPLE_READ_WRITE_FAILED;
            goto err_exit;
        }
    }

err_exit:
    if (kStatus_Success != err)
    {
        FSD_ERROR("TF card read/write failed.");
        printf("%s@%d: SD TF card read and write example [failure].err = %d\r\n", __func__, __LINE__, err);
    }

    SD_Deinit(&s_inst.card);
    SDMMC_OSADeInit();
    FSdifTimingDeinit();

    return err;
}

int FSdifSDHCCardReadWriteExample(void)
{
    return FSdifTfCardReadWriteExample(FALSE, SD_CLOCK_50MHZ);
}

int FSdifUHSICardReadWriteExample(void)
{
#if defined(CONFIG_PD2308_DEMO_BOARD) || defined(CONFIG_PD2408_TEST_A_BOARD)
    return FSdifTfCardReadWriteExample(TRUE, SD_CLOCK_100MHZ);
#else
    return -1; /* uhs mode is not supported in E2000/D2000/FT2004 demo board */
#endif
}
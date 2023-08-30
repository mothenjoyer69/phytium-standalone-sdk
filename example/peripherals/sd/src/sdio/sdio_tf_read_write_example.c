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
 * FilePath: sdio_tf_read_write_example.c
 * Date: 2023-04-05 15:22:56
 * LastEditTime: 2023-04-07 13:49:25
 * Description:  This file is for sdio TF card read and write example function implmentation.
 *
 * Modify History:
 *  Ver      Who        Date         Changes
 * -----    ------     --------    --------------------------------------
 *  1.0   liqiaozhong  2023/4/7    first commit with init and RW examples
 *  1.1   liqiaozhong  2023/8/11   update according to phytiumpi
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

#include "sdmmc_host.h"
#include "sdio_tf_read_write_example.h"
/************************** Constant Definitions *****************************/
enum
{
    FSD_EXAMPLE_OK = 0,
    FSD_EXAMPLE_NOT_YET_INIT,
    FSD_EXAMPLE_INIT_FAILED,
    FSD_EXAMPLE_INVALID_PARAM,
    FSD_EXAMPLE_READ_WRITE_FAILED,
};

#define TF_WORK_IRQ            1 /* 0 for POLL mode, 1 for IRQ mode */
#define TF_WORK_DMA            1 /* 0 for PIO mode, 1 for DMA mode */
#ifdef CONFIG_TARGET_PHYTIUMPI
#define SD_CONTROLLER_ID       FSDIO0_ID
#else
#define SD_CONTROLLER_ID       FSDIO1_ID
#endif
#define SD_BUS_SPEED_MODE      SDMMC_SDR_25
#define SD_MAX_RW_BLK          100
#define SD_BLOCK_SIZE          512
#define SD_START_BLOCK         2 * 1000 * 500 /* assing start block index, 
                                               * at least start from 500M address to protect firmware */
#define SD_USE_BLOCK           4 /* assing num of block */                                    
/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/
static sdmmc_host_instance_t tf_card;
static sdmmc_host_config_t tf_card_config;

static u8 read_buf[SD_MAX_RW_BLK * SD_BLOCK_SIZE] = {0};
static u8 write_buf[SD_MAX_RW_BLK * SD_BLOCK_SIZE] = {0};
/***************** Macros (Inline Functions) Definitions *********************/
#define FSD_EXAMPLE_TAG "FSD_EXAMPLE"
#define FSD_ERROR(format, ...)   FT_DEBUG_PRINT_E(FSD_EXAMPLE_TAG, format, ##__VA_ARGS__)
#define FSD_WARN(format, ...)    FT_DEBUG_PRINT_W(FSD_EXAMPLE_TAG, format, ##__VA_ARGS__)
#define FSD_INFO(format, ...)    FT_DEBUG_PRINT_I(FSD_EXAMPLE_TAG, format, ##__VA_ARGS__)
#define FSD_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FSD_EXAMPLE_TAG, format, ##__VA_ARGS__)
/************************** Function Prototypes ******************************/

/************************** Function *****************************************/
/* function of TF card read and write example */
int FSdioTfCardReadWriteExample(void)
{
    int ret = 0;
    int err = 0;

    /* init TF card */
    memset(&tf_card_config, 0, sizeof(tf_card_config));

    tf_card_config.slot = SD_CONTROLLER_ID;
    tf_card_config.type = SDMMC_HOST_TYPE_FSDIO;
    tf_card_config.flags = SDMMC_HOST_REMOVABLE_CARD; /* TF card is removable on board */
    tf_card_config.bus_speed_mode = SD_BUS_SPEED_MODE;

    FtOut16((uintptr)0x32b31178, 0x001f); /* set delay of SDIO-1 on E2000 Demo otherwise detect may fail */

    if (TF_WORK_DMA) /* data transfer type, by fifo wr or DMA */
    {
        tf_card_config.flags |= SDMMC_HOST_WORK_MODE_DMA;
    }
    else
    {
        tf_card_config.flags &= ~SDMMC_HOST_WORK_MODE_DMA;
    }

    if (TF_WORK_IRQ) /* work mode, by poll or interrupt */
    {
        tf_card_config.flags |= SDMMC_HOST_WORK_MODE_IRQ;
    }
    else
    {
        tf_card_config.flags &= ~SDMMC_HOST_WORK_MODE_IRQ;
    }

    printf("init %s-%d in %s-%s mode, flags = 0x%x \r\n",
            tf_card_config.flags & SDMMC_HOST_REMOVABLE_CARD ? "TF" : "eMMC",
            tf_card_config.slot,
            tf_card_config.flags & SDMMC_HOST_WORK_MODE_DMA ? "DMA" : "PIO",
            tf_card_config.flags & SDMMC_HOST_WORK_MODE_IRQ ? "IRQ" : "POLL",
            tf_card_config.flags);

    ret = sdmmc_host_init(&tf_card, &tf_card_config);
    if (ret != 0)
    {
        err = FSD_EXAMPLE_INIT_FAILED;
        FSD_ERROR("TF card init fail.");
    }
    else /* do read and write operation */
    {
        printf("TF card init success.\n");

        for (u32 i = 0; i < SD_USE_BLOCK; i++) /* copy string to write buffer as each block */
        {
            memset(write_buf + i * SD_BLOCK_SIZE, (SD_START_BLOCK + i + 1), SD_BLOCK_SIZE);
        }

        ret = sdmmc_write_sectors(&tf_card.card, write_buf, SD_START_BLOCK, SD_USE_BLOCK);
        if(ret != 0)
        {
            FSD_ERROR("TF card write fail.");
            err = FSD_EXAMPLE_READ_WRITE_FAILED;
        }

        ret = sdmmc_read_sectors(&tf_card.card, read_buf, SD_START_BLOCK, SD_USE_BLOCK);
        if ((0 == ret) && (0 == memcmp(write_buf, read_buf, SD_USE_BLOCK * SD_BLOCK_SIZE)))
        {
            FtDumpHexByte(read_buf, SD_BLOCK_SIZE * min((u32)SD_USE_BLOCK, (u32)2));
            printf("%s@%d: TF card read and write example success !!! \r\n", __func__, __LINE__);
        }
        else
        {
            err = FSD_EXAMPLE_READ_WRITE_FAILED;
            FSD_ERROR("TF card read/write failed.");
            printf("%s@%d: TF card read and write example failed !!!, err = %d \r\n", __func__, __LINE__, err);
        }
    }

    sdmmc_host_deinit(&tf_card);

    return err;
}
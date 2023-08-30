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
 * FilePath: emmc_detect_example.c
 * Date: 2023-04-05 15:22:56
 * LastEditTime: 2023-04-07 13:49:25
 * Description:  This file is for eMMC detect example function implmentation.
 *
 * Modify History:
 *  Ver      Who        Date         Changes
 * -----    ------     --------    --------------------------------------
 *  1.0   liqiaozhong  2023/4/7    first commit with init and RW examples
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

#include "sdmmc_host.h"
#include "emmc_detect_example.h"
/************************** Constant Definitions *****************************/
enum
{
    FSD_EXAMPLE_OK = 0,
    FSD_EXAMPLE_NOT_YET_INIT,
    FSD_EXAMPLE_INIT_FAILED,
    FSD_EXAMPLE_INVALID_PARAM,
    FSD_EXAMPLE_READ_WRITE_FAILED,
};

#define SD_WORK_IRQ      1 /* 0 for POLL mode, 1 for IRQ mode */
#define SD_WORK_DMA      1 /* 0 for PIO mode, 1 for DMA mode */
/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/
static sdmmc_host_instance_t emmc_card;
static sdmmc_host_config_t emmc_card_config;
/***************** Macros (Inline Functions) Definitions *********************/
#define FSD_EXAMPLE_TAG "FSD_EXAMPLE"
#define FSD_ERROR(format, ...)   FT_DEBUG_PRINT_E(FSD_EXAMPLE_TAG, format, ##__VA_ARGS__)
#define FSD_WARN(format, ...)    FT_DEBUG_PRINT_W(FSD_EXAMPLE_TAG, format, ##__VA_ARGS__)
#define FSD_INFO(format, ...)    FT_DEBUG_PRINT_I(FSD_EXAMPLE_TAG, format, ##__VA_ARGS__)
#define FSD_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FSD_EXAMPLE_TAG, format, ##__VA_ARGS__)
/************************** Function Prototypes ******************************/

/************************** Function *****************************************/
/* function of eMMC detect example */
int FEmmcDetectExample(void)
{
    int ret = 0;
    int err = 0;

    emmc_card_config.slot = FSDIO0_ID;
    emmc_card_config.type = SDMMC_HOST_TYPE_FSDIO;
    emmc_card_config.bus_speed_mode = SDMMC_SDR_25;
   

    if (SD_WORK_DMA) /* data transfer type, by fifo wr or DMA */
    {
        emmc_card_config.flags |= SDMMC_HOST_WORK_MODE_DMA;
    }
    else
    {
        emmc_card_config.flags &= ~SDMMC_HOST_WORK_MODE_DMA;
    }

    if (SD_WORK_IRQ) /* work mode, by poll or interrupt */
    {
        emmc_card_config.flags |= SDMMC_HOST_WORK_MODE_IRQ;
    }
    else
    {
        emmc_card_config.flags &= ~SDMMC_HOST_WORK_MODE_IRQ;
    }

    printf("Init %s-%d in %s-%s mode, flags = 0x%x \r\n",
            emmc_card_config.flags & SDMMC_HOST_REMOVABLE_CARD ? "TF" : "eMMC",
            emmc_card_config.slot,
            emmc_card_config.flags & SDMMC_HOST_WORK_MODE_DMA ? "DMA" : "PIO",
            emmc_card_config.flags & SDMMC_HOST_WORK_MODE_IRQ ? "IRQ" : "POLL",
            emmc_card_config.flags);

    ret = sdmmc_host_init(&emmc_card, &emmc_card_config);
    if (ret != 0)
    {
        FSD_ERROR("eMMC init fail for the first time and we will try again 100ms later.");
        fsleep_millisec(100);
        ret = sdmmc_host_init(&emmc_card, &emmc_card_config); /* eMMC may init fail due to CRC ERROR, try again if fail */
        if (ret != 0)
        {
            err = FSD_EXAMPLE_INIT_FAILED;
            FSD_ERROR("eMMC init fail.");
        }
    }

    if (0 == err)
    {
        printf("%s@%d: eMMC detect example success !!! \r\n", __func__, __LINE__);
    }
    else
    {
        printf("%s@%d: eMMC detect example failed !!!, ret = %d \r\n", __func__, __LINE__, err);
    }

    sdmmc_host_deinit(&emmc_card);

    return err;
}
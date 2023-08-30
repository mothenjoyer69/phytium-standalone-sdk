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
 * FilePath: sdio_tf_detect_example.c
 * Date: 2023-04-05 15:22:56
 * LastEditTime: 2023-04-07 13:49:25
 * Description:  This file is for sdio TF card detect example function implmentation.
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

#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#include "sdmmc_host.h"
#include "sdio_tf_detect_example.h"
/************************** Constant Definitions *****************************/
enum
{
    FSD_EXAMPLE_OK = 0,
    FSD_EXAMPLE_NOT_YET_INIT,
    FSD_EXAMPLE_INIT_FAILED,
    FSD_EXAMPLE_INVALID_PARAM,
    FSD_EXAMPLE_READ_WRITE_FAILED,
};

#define SD_WORK_IRQ            1 /* 0 for POLL mode, 1 for IRQ mode */
#define SD_WORK_DMA            1 /* 0 for PIO mode, 1 for DMA mode */
#ifdef CONFIG_TARGET_PHYTIUMPI
#define SD_CONTROLLER_ID       FSDIO0_ID
#else
#define SD_CONTROLLER_ID       FSDIO1_ID
#endif
#define SD_BUS_SPEED_MODE      SDMMC_SDR_25         
/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/
static sdmmc_host_instance_t tf_card;
static sdmmc_host_config_t tf_card_config;
/***************** Macros (Inline Functions) Definitions *********************/
#define FSD_EXAMPLE_TAG "FSD_EXAMPLE"
#define FSD_ERROR(format, ...)   FT_DEBUG_PRINT_E(FSD_EXAMPLE_TAG, format, ##__VA_ARGS__)
#define FSD_WARN(format, ...)    FT_DEBUG_PRINT_W(FSD_EXAMPLE_TAG, format, ##__VA_ARGS__)
#define FSD_INFO(format, ...)    FT_DEBUG_PRINT_I(FSD_EXAMPLE_TAG, format, ##__VA_ARGS__)
#define FSD_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FSD_EXAMPLE_TAG, format, ##__VA_ARGS__)
/************************** Function Prototypes ******************************/

/************************** Function *****************************************/
/* function of TF card detect example */
int FSdioTfCardDetectExample(void)
{
    int ret = 0;
    int err = 0;

    memset(&tf_card_config, 0, sizeof(tf_card_config));

    tf_card_config.slot = SD_CONTROLLER_ID;
    tf_card_config.type = SDMMC_HOST_TYPE_FSDIO;
    tf_card_config.flags = SDMMC_HOST_REMOVABLE_CARD; /* TF card is removable on board */
    tf_card_config.bus_speed_mode = SD_BUS_SPEED_MODE;

    FtOut32((uintptr)0x32b31178, 0x1f); /* set delay of SDIO-1 on E2000 Demo otherwise detect may fail */

    if (SD_WORK_DMA) /* data transfer type, by fifo wr or DMA */
    {
        tf_card_config.flags |= SDMMC_HOST_WORK_MODE_DMA;
    }
    else
    {
        tf_card_config.flags &= ~SDMMC_HOST_WORK_MODE_DMA;
    }

    if (SD_WORK_IRQ) /* work mode, by poll or interrupt */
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

    if (0 == err)
    {
        printf("%s@%d: TF card detect example success !!! \r\n", __func__, __LINE__);
    }
    else
    {
        printf("%s@%d: TF card detect example failed !!!, err = %d \r\n", __func__, __LINE__, err);
    }

    sdmmc_host_deinit(&tf_card);
   
    return err;
}
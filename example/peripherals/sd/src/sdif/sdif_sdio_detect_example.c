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
 * FilePath: sdif_sdio_detect_example.c
 * Date: 2023-04-05 15:22:56
 * LastEditTime: 2023-04-07 13:49:25
 * Description:  This file is for sdio sdio card detect example function implmentation.
 *
 * Modify History:
 *  Ver      Who        Date         Changes
 * -----    ------     --------    --------------------------------------
 *  1.0     zhugengyu  2023/10/23    first commit with detect examples
 *  1.1     huangjin   2023/12/22    update according to pd2308
 *  1.2     zhugengyu   2025/4/10     update for pd2408
 */

/***************************** Include Files *********************************/
#include <stdio.h>
#include <string.h>

#include "ftypes.h"
#include "fdebug.h"
#include "fassert.h"
#include "fio.h"
#include "fkernel.h"
#include "fparameters.h"

#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#include "fio_mux.h"
#include "fgpio.h"

#include "fsdif_timing.h"
#include "fsl_sdmmc.h"
#include "sdif_common.h"
#include "sdif_sdio_detect_example.h"
/************************** Constant Definitions *****************************/
#define MARVELL_VENDOR_ID 	0x02df

/** Device ID for SD8797 */
#define SD_DEVICE_ID_8797   (0x9129)
/** Device ID for SD8782 */
#define SD_DEVICE_ID_8782   (0x9121)
/** Device ID for SD8801 */
#define SD_DEVICE_ID_8801   (0x9139)

#if defined(CONFIG_E2000D_DEMO_BOARD) || defined(CONFIG_E2000Q_DEMO_BOARD)
#define SDIO_HOST_ID FSDIF1_ID;
#else
#define SDIO_HOST_ID FSDIF0_ID;
#endif

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/
static sdmmchost_config_t s_inst_config;
static sdmmc_sdio_t s_inst;
static FGpio gpio_power;
#ifdef CONFIG_PD2308_DEMO_BOARD
static u32 gpio_power_index = FGPIO_ID(FGPIO_CTRL_0, FGPIO_PIN_8);
#else
static u32 gpio_power_index = FGPIO_ID(FGPIO_CTRL_4, FGPIO_PIN_11);
#endif
static FGpioConfig gpio_config;
/***************** Macros (Inline Functions) Definitions *********************/
#define FSD_EXAMPLE_TAG "FSD_EXAMPLE"
#define FSD_ERROR(format, ...)   FT_DEBUG_PRINT_E(FSD_EXAMPLE_TAG, format, ##__VA_ARGS__)
#define FSD_WARN(format, ...)    FT_DEBUG_PRINT_W(FSD_EXAMPLE_TAG, format, ##__VA_ARGS__)
#define FSD_INFO(format, ...)    FT_DEBUG_PRINT_I(FSD_EXAMPLE_TAG, format, ##__VA_ARGS__)
#define FSD_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FSD_EXAMPLE_TAG, format, ##__VA_ARGS__)
/************************** Function Prototypes ******************************/

/************************** Function *****************************************/

/* according to mw8801 tech manual, extern PDn assertion is a way to reset the module */
static void FSdifSdioMW8801PowerUp(void)
{
    gpio_config = *FGpioLookupConfig(gpio_power_index);

    (void)FGpioCfgInitialize(&gpio_power, &gpio_config);

    FIOPadSetGpioMux(gpio_config.ctrl, (u32)gpio_config.pin);

    (void)FGpioSetDirection(&gpio_power, FGPIO_DIR_OUTPUT);

    /* transitions from low to high for PDn pin to reset sdio card */
    FGpioSetOutputValue(&gpio_power, FGPIO_PIN_LOW);
    SDMMC_OSADelay(50);
    FGpioSetOutputValue(&gpio_power, FGPIO_PIN_HIGH);
    SDMMC_OSADelay(50);

    FGpioDeInitialize(&gpio_power);
}

void FSdifSdioCardIntCallback(void *data)
{
    printf("SDIO Card interrupt \r\n");
}

int FSdifSdioCardDetectExample(void)
{
    status_t err = 0;
    
    FSdifTimingInit();
#ifndef CONFIG_PHYTIUMPI_FIREFLY_BOARD /* phytium pi embedded rtl8821cs sdio instead */
    FSdifSdioMW8801PowerUp();
#endif
    SDMMC_OSAInit();

    memset(&s_inst_config, 0, sizeof(s_inst_config));
    memset(&s_inst, 0, sizeof(s_inst));

    s_inst_config.hostId = SDIO_HOST_ID;
#if defined(CONFIG_FSL_SDMMC_USE_FSDIF)
    s_inst_config.hostType = kSDMMCHOST_TYPE_FSDIF;
#elif defined(CONFIG_FSL_SDMMC_USE_FSDIF_V2)
    s_inst_config.hostType = kSDMMCHOST_TYPE_FSDIF_V2;
#endif
    s_inst_config.cardType = kSDMMCHOST_CARD_TYPE_SDIO;
    s_inst_config.enableDMA = SD_WORK_DMA;
    s_inst_config.enableIrq = SD_WORK_IRQ;
    s_inst_config.endianMode = kSDMMCHOST_EndianModeLittle;
    s_inst_config.maxTransSize = SD_MAX_RW_BLK * SDIO_BLOCK_SIZE;
    s_inst_config.defBlockSize = SD_BLOCK_SIZE;
    s_inst_config.cardClock = SD_CLOCK_25MHZ;
    s_inst_config.isUHSCard = FALSE;
    s_inst_config.sdioCardInt = FSdifSdioCardIntCallback;
    s_inst_config.sdioCardIntArg = NULL;
    /* set SDIO interrupt pin mux */
    FIOPadSetSdMux(s_inst_config.hostId);

    err = SDIO_CfgInitialize(&s_inst, &s_inst_config);
    if (kStatus_Success != err)
    {
        FSD_ERROR("Init SDIO failed, err = %d !!!", err);
        goto err_exit;
    }
    
err_exit:
    if (0 == err)
    {
        printf("%s@%d: SDIO card detect example [success].\r\n", __func__, __LINE__);
    }
    else
    {
        printf("%s@%d: SDIO card detect example [failure].\r\n", __func__, __LINE__);
    }

    SDIO_Deinit(&s_inst.card);
    SDMMC_OSADeInit();
    FSdifTimingDeinit();

    return err;
}

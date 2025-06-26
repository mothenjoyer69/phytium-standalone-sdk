/*
 * Copyright (C) 2024, Phytium Technology Co., Ltd.   All Rights Reserved.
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
 * FilePath: ddma sfud_probe_example.c
 * Date: 2024-02-20 10:32:41
 * LastEditTime: 2024-03-13 17:36:17
 * Description:  This file is for ddma sfud probe example function implementation
 *
 * Modify History:
 *  Ver     Who          Date             Changes
 * -----   ------      --------    --------------------------------------
 *  1.0   liyilun   2024/2/20      first release
 */

/***************************** Include Files *********************************/
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#include <string.h>
#include <stdio.h>

#include "sfud.h"

#include "ftypes.h"
#include "fdebug.h"
#include "fkernel.h"
#include "fparameters.h"

#include "ddma_sfud_probe_example.h"

/***************** Macros (Inline Functions) Definitions *********************/
#if defined CONFIG_E2000Q_DEMO_BOARD || defined CONFIG_E2000D_DEMO_BOARD
#define SFUD_CONTROLLER_ID  SFUD_FSPIM2_INDEX /* E2000 Default Use SPI2 id  */
#else
#define SFUD_CONTROLLER_ID  SFUD_FSPIM0_INDEX /* Default Use SPI0 id */
#endif

/* FT-defined print form */
#define FDDMA_DEBUG_TAG "FDDMA_SFUD_PROBE_EXAMPLE"
#define FDDMA_ERROR(format, ...) FT_DEBUG_PRINT_E(FDDMA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FDDMA_WARRN(format, ...) FT_DEBUG_PRINT_W(FDDMA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FDDMA_INFO(format, ...) FT_DEBUG_PRINT_I(FDDMA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FDDMA_DEBUG(format, ...) FT_DEBUG_PRINT_D(FDDMA_DEBUG_TAG, format, ##__VA_ARGS__)
/************************** Variable Definitions *****************************/
static const sfud_flash *flash = NULL;
/************************** Function Prototypes ******************************/

/******************************* Function ************************************/
static int SfudInfo(void)
{
    flash = sfud_get_device(SFUD_CONTROLLER_ID);
    if (flash == NULL || !flash->init_ok)
    {
        FDDMA_ERROR("Flash on spi is not found!");
        return 1;
    }

    printf("Flash info on spi:\r\n");
    printf("manufacturer id: 0x%x\r\n", flash->chip.mf_id);
    printf("memory-type id: 0x%x\r\n", flash->chip.type_id);
    printf("capacity id: 0x%x\r\n", flash->chip.capacity_id);
    if (flash->chip.capacity < SZ_1M)
    {
        printf("capacity: %d KB\r\n", flash->chip.capacity / SZ_1K);
    }
    else
    {
        printf("capacity: %d MB\r\n", flash->chip.capacity / SZ_1M);
    }
    printf("Erase granularity: %d Bytes\r\n", flash->chip.erase_gran);

    return 0;
}

/* function of sfud probe example */
int FDdmaSfudProbeExample(void)
{
    FError ret = FT_SUCCESS;

    /* this function will probe all spi and qspi controllers on board */
    printf("Sfud is probing...\r\n");
    ret = sfud_init();
    if (ret)
    {   
        FDDMA_ERROR("SFUD init error.");
        goto exit;
    }
    printf("Sfud finish probe, start to print sfud info.\r\n");
    ret = SfudInfo();
    if (ret)
    {   
        FDDMA_ERROR("Get flash info error.");
        goto exit;
    }

exit:
    if (ret == 0)
    {	
        printf("%s@%d: DDMA SFUD probe example [success].\r\n\r\n", __func__, __LINE__);
    }
    else
    {
	    printf("%s@%d: DDMA SFUD probe example [failure].\r\n\r\n", __func__, __LINE__);
    }

    return ret;
}
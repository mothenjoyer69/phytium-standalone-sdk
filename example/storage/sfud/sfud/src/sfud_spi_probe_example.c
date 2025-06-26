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
 * FilePath: sfud_spi_probe_example.c
 * Date: 2023-07-31 11:23:42
 * LastEditTime: 2023-08-1 18:47:54
 * Description:  This file is for sfud spi probe example function implementation.
 *
 * Modify History:
 *  Ver       Who         Date           Changes
 * -----     ------     --------     --------------------------------------
 *  1.0    liqiaozhong  2023/8/1     add sfud probe example
 *  1.1    zhangyan     2023/8/8     modify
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

#include "sfud_spi_probe_example.h"
/***************** Macros (Inline Functions) Definitions *********************/
#if defined CONFIG_E2000Q_DEMO_BOARD || defined CONFIG_E2000D_DEMO_BOARD
#define SFUD_CONTROLLER_ID  SFUD_FSPIM2_INDEX /* E2000 Default Use SPI2 id  */
#else
#define SFUD_CONTROLLER_ID  SFUD_FSPIM0_INDEX /* Default Use SPI0 id */
#endif

#define FSFUD_DEBUG_TAG "FSFUD_EXAMPLE"
#define FSFUD_ERROR(format, ...) FT_DEBUG_PRINT_E(FSFUD_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSFUD_WARRN(format, ...) FT_DEBUG_PRINT_W(FSFUD_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSFUD_INFO(format, ...) FT_DEBUG_PRINT_I(FSFUD_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSFUD_DEBUG(format, ...) FT_DEBUG_PRINT_D(FSFUD_DEBUG_TAG, format, ##__VA_ARGS__)
/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/
static const sfud_flash *flash = NULL;
/************************** Function Prototypes ******************************/

/******************************* Function ************************************/
static int SfudInfo(void)
{
    flash = sfud_get_device(SFUD_CONTROLLER_ID);
    if (flash == NULL || !flash->init_ok)
    {
        FSFUD_WARRN("Flash on spi-%d is not found!", SFUD_CONTROLLER_ID);
        return 1;
    }

    printf("Flash info on spi-%d:\r\n", SFUD_CONTROLLER_ID);
    printf("manufacturer id: 0x%x \r\n", flash->chip.mf_id);
    printf("memory-type id: 0x%x \r\n", flash->chip.type_id);
    printf("capacity id: 0x%x \r\n", flash->chip.capacity_id);
    if (flash->chip.capacity < SZ_1M)
    {
        printf("capacity: %d KB \r\n", flash->chip.capacity / SZ_1K);
    }
    else
    {
        printf("capacity: %d MB\r\n", flash->chip.capacity / SZ_1M);
    }
    printf("Erase granularity: %d Bytes\r\n", flash->chip.erase_gran);

    return 0;
}

/* function of sfud probe example */
int FSfudSpiProbeExample(void)
{
    FError ret = FT_SUCCESS;
    
    /* this function will probe all spi and qspi controllers on board */
    if (sfud_init())
    {
        printf("Sfud init fail!");
        ret = SFUD_ERR_INIT_FAILED;
        goto exit;
    }

    ret = SfudInfo();

exit:
    if (ret == 0)
    {
        printf("%s@%d: SFUD spi probe example [success].\r\n", __func__, __LINE__);
    }
    else
    {
        printf("%s@%d: SFUD spi probe example [failure].\r\n", __func__, __LINE__);
    }

    return ret;
}
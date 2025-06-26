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
 * FilePath: sfud_spi_multi_slave_example.c
 * Created Date: 2024-05-21 14:20:22
 * Last Modified: 2024-05-27 14:50:59
 * Description:  This file is for sfud spi multi slave example function implementation.
 * 
 * Modify History:
 *  Ver       Who         Date           Changes
 * -----     ------     --------     --------------------------------------
 *  1.0    liqiaozhong  2024/5/21    add sfud multi cs example
 *
 */

/***************************** Include Files *********************************/
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#include <string.h>
#include <stdio.h>

#include "ftypes.h"
#include "fdebug.h"
#include "fparameters.h"

#include "sfud.h"
#include "fspim.h"
#if defined(CONFIG_D2000_TEST_BOARD) || defined(CONFIG_FT2004_DSK_BOARD)
#include "fgpio.h"
#endif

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

/* user-define */
#define FLASH_WR_OFFSET     0x100 /* Flash write address offset */
#define SFUD_FLASH_LEN      20
#define SLAVE_DEV_NUM       FSPIM_SLAVE_DEV_1 /* 表示测试从slave device 0开始到第几个slave device为止 */
/**************************** Type Definitions *******************************/
typedef struct 
{
    FSpim spim;
#if defined(CONFIG_D2000_TEST_BOARD) || defined(CONFIG_FT2004_DSK_BOARD)
    FGpio gpio;
#endif
} FSpimCore;
/************************** Variable Definitions *****************************/
static sfud_flash *flash = NULL;
static u8 write_buf[SFUD_FLASH_LEN + 1] = {0};
static u8 read_buf[SFUD_FLASH_LEN + 1] = {0};
/************************** Function Prototypes ******************************/

/******************************* Function ************************************/
/* function of sfud probe example */
int FSfudSpiMultiSlaveExample(void)
{
    FError ret = FT_SUCCESS;
    
    /* this function will probe all spi and qspi controllers on board */
    if (sfud_init())
    {
        printf("Sfud init fail!");
        ret = SFUD_ERR_INIT_FAILED;
        goto exit;
    }

    flash = sfud_get_device(SFUD_CONTROLLER_ID);
    if (flash == NULL || !flash->init_ok)
    {
        FSFUD_WARRN("Flash on spi-%d is not found!", SFUD_CONTROLLER_ID);
        goto exit;
    }
    sfud_spi *spi = &flash->spi;
    FSpimCore *spi_core_p = (FSpimCore *)spi->user_data;
    FSpim *instance_p = &spi_core_p->spim;
    u32 rw_start_addr = flash->chip.capacity - FLASH_WR_OFFSET;

    
    for (int cs_id = 0; cs_id <= SLAVE_DEV_NUM; cs_id++)
    {
        /* set different spi slave device id */
        FSpimSetOption(instance_p, FSPIM_SLAVE_ID_OPTION, cs_id);
        printf("\r\nslave dev id now is: %d\r\n", instance_p->config.slave_dev_id);

        /* erase before read */
        ret = sfud_erase(flash, rw_start_addr, SFUD_FLASH_LEN);
        if (ret)
        {
            FSFUD_ERROR("Sfud erase fail.");
            goto exit;
        }

        ret = sfud_read(flash, rw_start_addr, SFUD_FLASH_LEN, read_buf);
        if (ret == 0)
        {
            printf("Before sfud write:\r\n");
            FtDumpHexByte(read_buf, SFUD_FLASH_LEN);
        }
        else
        {
            FSFUD_ERROR("Sfud read fail.");
            goto exit;
        }

        sprintf((char *)write_buf, "write whatever u like to 0x%x", rw_start_addr);
        printf("%s\r\n", write_buf);
        ret = sfud_erase_write(flash, rw_start_addr, SFUD_FLASH_LEN, write_buf);
        if (ret)
        {
            FSFUD_ERROR("Sfud write fail.");
            goto exit;
        }

        ret = sfud_read(flash, rw_start_addr, SFUD_FLASH_LEN, read_buf);
        if (ret == 0)
        {
            printf("After sfud write:\r\n");
            FtDumpHexByte(read_buf, SFUD_FLASH_LEN);
        }
        else
        {
            FSFUD_ERROR("Sfud read fail.");
            goto exit;
        }

        if (memcmp((void *)read_buf, (void *)write_buf, SFUD_FLASH_LEN) == 0)
        {
            FSFUD_INFO("Sfud wr examle result is correct.");
        }
        else
        {
            ret = SFUD_ERR_WRITE;
            FSFUD_ERROR("Sfud wr examle result is wrong.");
        }
    }
exit:
    if (ret == 0)
    {
        printf("%s@%d: SFUD spi multiple example [success].\r\n", __func__, __LINE__);
    }
    else
    {
        printf("%s@%d: SFUD spi multiple example [failure].\r\n", __func__, __LINE__);
    }

    return ret;
}
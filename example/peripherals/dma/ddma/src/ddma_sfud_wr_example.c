/*
 * Copyright : (C) 2024 Phytium Information Technology, Inc.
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
 * FilePath: ddma_sfud_wr_example.c
 * Date: 2024-02-20 10:32:41
 * LastEditTime: 2024-03-13 17:36:17
 * Description:  This file is for ddma sfud wr example function implementation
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

#include "ddma_sfud_wr_example.h"
/***************** Macros (Inline Functions) Definitions *********************/
#if defined CONFIG_TARGET_E2000Q || defined CONFIG_TARGET_E2000D
#define SFUD_CONTROLLER_ID  SFUD_FSPIM2_INDEX /* E2000 Default Use SPI2 id  */
#else
#define SFUD_CONTROLLER_ID  SFUD_FSPIM0_INDEX /* Default Use SPI0 id */
#endif

#define FLASH_WR_OFFSET     0x100 /* Flash write address offset */
#define SFUD_FLASH_LEN      20

#define FDDMA_DEBUG_TAG "FDDMA_SFUD_WR_EXAMPLE"
#define FDDMA_ERROR(format, ...) FT_DEBUG_PRINT_E(FDDMA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FDDMA_WARRN(format, ...) FT_DEBUG_PRINT_W(FDDMA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FDDMA_INFO(format, ...) FT_DEBUG_PRINT_I(FDDMA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FDDMA_DEBUG(format, ...) FT_DEBUG_PRINT_D(FDDMA_DEBUG_TAG, format, ##__VA_ARGS__)
/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/
static u8 write_buf[SFUD_FLASH_LEN + 1] = {0};
static u8 read_buf[SFUD_FLASH_LEN + 1] = {0};
static sfud_flash *flash = NULL;

/******************************* Function ************************************/
/* example function used in cmd */
int FDdmaSfudWRExample(void)
{
    FError ret = FT_SUCCESS;
    u32 rw_start_addr;

    /* this function will probe all spi and qspi controllers on board */
    printf("Sfud is initing, please wait.\r\n");
    if (sfud_init())
    {
        FDDMA_ERROR("Sfud init fail!");
        goto exit;
    }

    flash = sfud_get_device(SFUD_CONTROLLER_ID);
    if (flash == NULL || !flash->init_ok)
    {
        FDDMA_ERROR("Flash on spi controller %d is not found!", SFUD_CONTROLLER_ID);
        goto exit;
    }

    printf("Sfud start to read and write in ddma way...\r\n");
    rw_start_addr = flash->chip.capacity - FLASH_WR_OFFSET;
	
    memset(read_buf, 0x0, SFUD_FLASH_LEN+1);
    memset(write_buf, 0x0, SFUD_FLASH_LEN+1);
    /* erase before read */
    ret = sfud_erase(flash, rw_start_addr, SFUD_FLASH_LEN);
    if (ret)
    {
        FDDMA_ERROR("Sfud erase fail.");
        goto exit;
    }
    printf("Before sfud read:\r\n");
    FtDumpHexByte(read_buf,SFUD_FLASH_LEN);
    ret = sfud_read(flash, rw_start_addr, SFUD_FLASH_LEN, read_buf);
    if (ret == 0)
    {
        printf("Before sfud write:\r\n");
        FtDumpHexByte(read_buf, SFUD_FLASH_LEN);
    }
    else
    {
        FDDMA_ERROR("Sfud read fail.");
        goto exit;
    }

    sprintf((char *)write_buf, "write whatever u like to 0x%x", rw_start_addr);
    printf("%s\r\n", write_buf);
    ret = sfud_erase_write(flash, rw_start_addr, SFUD_FLASH_LEN, write_buf);
    if (ret)
    {
        FDDMA_ERROR("Sfud write fail.");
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
        FDDMA_ERROR("Sfud read fail.");
        goto exit;
    }

    for(int i = 0; i < SFUD_FLASH_LEN; i++)
    {
        if(write_buf[i] != read_buf[i])
        {
            printf("write buf != read buf\r\n");
            ret = 1;
            goto exit;
        }
    }

    
exit:
    if (ret == 0)
    {
        printf("%s@%d: Ddma sfud read write example [success].\r\n\r\n", __func__, __LINE__);
    }
    else
    {
        printf("%s@%d: Ddma sfud read write example [failed].\r\n\r\n", __func__, __LINE__);
    }

    return ret;
}


/*
 * Copyright : (C) 2022 Phytium Information Technology, Inc. 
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
 * FilePath: fsdio_app.h
 * Date: 2022-05-26 17:19:49
 * LastEditTime: 2022-05-26 17:19:50
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#ifndef THIRD_PARTY_SDMMC_F_SDIO_POLL_APP_H
#define THIRD_PARTY_SDMMC_F_SDIO_POLL_APP_H

#ifdef __cplusplus
extern "C"
{
#endif

/***************************** Include Files *********************************/

#include "../port_sdmmc.h"
#include "fsdio.h"
#include "include/sdmmc_types.h"

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/
typedef struct
{
    FSdio           ctrl; /* instance of sdio controller */
    sdmmc_card_t    card; /* instance of card in sdmmc */
    sdmmc_host_t    host; /* instance of host in sdmmc */
    boolean         speed_50_mhz;
    boolean         voltage_1_8;
} sdmmc_instance_t; /* instance of sdmmc driver */

/************************** Variable Definitions *****************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

void sdio_host_config(int slot, sdmmc_instance_t *host_p);
sdmmc_err_t sdio_host_init(void);
sdmmc_err_t sdio_host_deinit(void);
sdmmc_err_t sdio_host_write_sectors(sdmmc_instance_t *host_p, u32 start_sector, u32 sector_num, const u8 *buf_p);
sdmmc_err_t sdio_host_read_sectors(sdmmc_instance_t *host_p, u32 start_sector, u32 sector_num, u8 *buf_p);

#ifdef __cplusplus
}
#endif

#endif

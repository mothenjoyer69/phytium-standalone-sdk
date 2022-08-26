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
 * FilePath: fsdmmc_app.h
 * Date: 2022-08-17 10:11:55
 * LastEditTime: 2022-08-17 10:11:55
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#ifndef THIRD_PARTY_FSDMMC_APP_H
#define THIRD_PARTY_FSDMMC_APP_H

#ifdef __cplusplus
extern "C"
{
#endif

/***************************** Include Files *********************************/
#include "port_sdmmc.h"
#include "fsdmmc.h"
#include "include/sdmmc_types.h"

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/
typedef struct
{
    FSdmmc          ctrl;
    sdmmc_card_t    card;
    sdmmc_host_t    host;
    u32             flags; /* config bits of instance */
#define FSDMMC_POLL_MODE     (0x1 << 0)
} sdmmc_instance_t;

/************************** Variable Definitions *****************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/* config sdmmc instance before init */
sdmmc_err_t sdmmc_host_config(sdmmc_instance_t *instance_p, u32 instance_id);

/* init sdmmc ctrl and send int commands */
sdmmc_err_t sdmmc_host_init();

/* write card sectors  */
sdmmc_err_t sdmmc_host_write_sectors(sdmmc_instance_t *instance_p, u32 start_sector, u32 sector_num, const u8 *buf_p);

/* read card sectors */
sdmmc_err_t sdmmc_host_read_sectors(sdmmc_instance_t *instance_p, u32 start_sector, u32 sector_num, u8 *buf_p);

#ifdef __cplusplus
}
#endif

#endif

/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-09-14 10:54:49
 * @LastEditTime: 2021-12-03 09:09:07
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#ifndef THIRD_PARTY_FSDMMC_APP_H
#define THIRD_PARTY_FSDMMC_APP_H

#ifdef __cplusplus
extern "C"
{
#endif

#include "port_sdmmc.h"
#include "fsdmmc.h"
#include "include/sdmmc_types.h"

typedef struct
{
    FSdmmc          ctrl;
    sdmmc_card_t    card;
    sdmmc_host_t    host;
    u32             is_ready;
} sdmmc_instance_t;

sdmmc_err_t sdmmc_host_config(sdmmc_instance_t *instance_p, u32 instance_id);
sdmmc_err_t sdmmc_host_init();
sdmmc_err_t sdmmc_host_write_sectors(sdmmc_instance_t *instance_p, u32 start_sector, u32 sector_num, const u8 *buf_p);
sdmmc_err_t sdmmc_host_read_sectors(sdmmc_instance_t *instance_p, u32 start_sector, u32 sector_num, u8 *buf_p);
boolean sdmmmc_host_is_aligned_memory(const void *buf_p);

#ifdef __cplusplus
}
#endif

#endif
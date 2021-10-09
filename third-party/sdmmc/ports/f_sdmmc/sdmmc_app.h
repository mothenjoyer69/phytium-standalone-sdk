/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-09-14 10:54:49
 * @LastEditTime: 2021-09-14 13:58:26
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#ifndef THIRD_PARTY_SDMMC_F_SDCI_APP_H
#define THIRD_PARTY_SDMMC_F_SDCI_APP_H

#ifdef __cplusplus
extern "C"
{
#endif

#include "port_sdmmc.h"
#include "f_sdmmc.h"
#include "include/sdmmc_types.h"

void sdmmc_host_config(int slot, sdmmc_host_t *host_p, sdmmc_card_t *card_p, FSdmmcCtrl *ctrl_p);
sdmmc_err_t sdmmc_host_init();
sdmmc_err_t sdmmc_host_write_sectors(sdmmc_host_t *host_p, u32 start_sector, u32 sector_num, const u8 *buf_p);
sdmmc_err_t sdmmc_host_read_sectors(sdmmc_host_t *host_p, u32 start_sector, u32 sector_num, u8 *buf_p);


#ifdef __cplusplus
}
#endif

#endif
/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-09-24 14:57:36
 * @LastEditTime: 2021-09-26 09:25:19
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#ifndef THIRD_PARTY_SDMMC_F_SDIO_POLL_APP_H
#define THIRD_PARTY_SDMMC_F_SDIO_POLL_APP_H

#ifdef __cplusplus
extern "C"
{
#endif

#include "../port_sdmmc.h"
#include "f_sdio.h"
#include "include/sdmmc_types.h"

#define SDIO_MAX_BLK_TRANS   1
#define SDIO_BUF_MAX_SIZE   (FSDIO_DEF_BLK_SIZE * SDIO_MAX_BLK_TRANS)

sdmmc_err_t sdio_host_init();
void sdio_host_config(int slot, sdmmc_host_t *host_p, sdmmc_card_t *card_p, FSdioCtrl *ctrl_p);
sdmmc_err_t sdio_host_write_sectors(sdmmc_host_t *host_p, u32 start_sector, u32 sector_num, const u8 *buf_p);
sdmmc_err_t sdio_host_read_sectors(sdmmc_host_t *host_p, u32 start_sector, u32 sector_num, u8 *buf_p);

#ifdef __cplusplus
}
#endif

#endif
/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-09-15 19:47:42
 * @LastEditTime: 2021-09-24 13:26:21
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#ifndef THIRD_PARTY_SDMMC_F_SDIO_APP_H
#define THIRD_PARTY_SDMMC_F_SDIO_APP_H

#ifdef __cplusplus
extern "C"
{
#endif

#include "port_sdmmc.h"
#include "f_sdio.h"
#include "include/sdmmc_types.h"

typedef struct {
    uint32_t sdmmc_status;      ///< masked SDMMC interrupt status
    uint32_t dma_status;        ///< masked DMA interrupt status
} sdmmc_event_t;

enum
{
    SDMMC_NO_EVENT_OCCURS = 0,
    SDMMC_EVENT_OCCURS
};

typedef struct
{
    int wait_status;
    sdmmc_event_t evt_status;
} sdmmc_wait_event_t;
extern sdmmc_wait_event_t s_wait_evt;

void sdio_host_config(int slot, sdmmc_host_t *host_p, sdmmc_card_t *card_p, FSdioCtrl *ctrl_p);
sdmmc_err_t sdio_host_init();
sdmmc_err_t sdio_host_read_sectors(sdmmc_host_t *host_p, u32 start_sector, u32 sector_num, u8 *buf_p);
sdmmc_err_t sdio_host_write_sectors(sdmmc_host_t *host_p, u32 start_sector, u32 sector_num, const u8 *buf_p);


#ifdef __cplusplus
}
#endif

#endif
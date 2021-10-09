/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-09-24 14:57:46
 * @LastEditTime: 2021-09-26 15:43:42
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#include <string.h>
#include "parameters.h"
#include "ft_assert.h"
#include "cache.h"
#include "interrupt.h"
#include "sdio_poll_app.h"
#include "include/sdmmc_cmd.h"
#include "f_sdio_hw.h"

extern sdmmc_err_t sdio_host_do_transaction(int slot, sdmmc_command_t *cmdinfo);

static const char* TAG = "sdio_poll_app";

static u32 s_slot_id = FSDIO_HOST_INSTANCE_0;
static sdmmc_host_t *s_host_p[FSDIO_HOST_INSTANCE_NUM];

sdmmc_host_t *sdio_host_get_ctrl()
{
    FT_ASSERTNONERETURN(s_host_p[s_slot_id]);
    return s_host_p[s_slot_id];
}

void sdio_host_set_ctrl(sdmmc_host_t *host_p)
{
    s_host_p[s_slot_id] = host_p;    
}

FSdioCtrl *sdio_drv_get_ctrl()
{
    FT_ASSERTNONERETURN(sdio_host_get_ctrl()->ctrl);
    return (FSdioCtrl *)sdio_host_get_ctrl()->ctrl;
}

sdmmc_card_t *sdio_card_get_ctrl()
{
    FT_ASSERTNONERETURN(sdio_host_get_ctrl()->card);
    return (sdmmc_card_t *)sdio_host_get_ctrl()->card;
}

static sdmmc_err_t sdio_host_set_bus_width(int slot, size_t width)
{
    FT_ASSERTNONERETURN((slot >= 0) && (slot < FSDIO_HOST_INSTANCE_NUM));
    FSdioSetBusWidth(sdio_drv_get_ctrl(), width);
    return SDMMC_OK;
}

static size_t sdio_host_get_slot_width(int slot)
{
    FT_ASSERTNONERETURN((slot >= 0) && (slot < FSDIO_HOST_INSTANCE_NUM));
    return (size_t)FSdioGetBusWidth(sdio_drv_get_ctrl());
}

static sdmmc_err_t sdio_host_set_bus_ddr_mode(int slot, bool ddr_enabled)
{
    FT_ASSERTNONERETURN((slot >= 0) && (slot < FSDIO_HOST_INSTANCE_NUM));
    FSdioSetDdrMode(sdio_drv_get_ctrl(), ddr_enabled);
    return SDMMC_OK;
}

static sdmmc_err_t sdio_host_set_card_clk(int slot, uint32_t freq_khz)
{
    FT_ASSERTNONERETURN((slot >= 0) && (slot < FSDIO_HOST_INSTANCE_NUM));

    if (FSDIO_SUCCESS != FSdioSetCardClk(sdio_drv_get_ctrl(), freq_khz * 1000))
    {
        SDMMC_LOGE(TAG, "sdmmc ctrl set probe clk failed");
        return SDMMC_FAIL;
    }

    return SDMMC_OK;
}

static sdmmc_err_t sdio_host_deinit(void)
{
    int slot = FSDIO_HOST_INSTANCE_0;
    FSdioDeInitialize(sdio_drv_get_ctrl());
    return SDMMC_OK;
}

static sdmmc_err_t sdio_host_io_int_enable(int slot)
{
    FT_ASSERTNONERETURN((slot >= 0) && (slot < FSDIO_HOST_INSTANCE_NUM));

    return SDMMC_OK;
}

static sdmmc_err_t sdio_host_io_int_wait(int slot, TickType_t timeout_ticks)
{
    FT_ASSERTNONERETURN((slot >= 0) && (slot < FSDIO_HOST_INSTANCE_NUM));

    return SDMMC_OK;
}

sdmmc_err_t sdio_host_init()
{
    sdmmc_err_t ret = SDMMC_OK;
    int slot = s_slot_id;
    sdmmc_host_t *host_p = sdio_host_get_ctrl();
    FSdioCtrl *ctrl_p = sdio_drv_get_ctrl();
    sdmmc_card_t *card_p = sdio_card_get_ctrl();    

    /* init sdio ctrl */
    if (FSDIO_SUCCESS != FSdioInitialize(ctrl_p, FSdioLookupConfig((u32)slot)))
    {
        SDMMC_LOGE(TAG, "sdio ctrl init failed");
        return SDMMC_FAIL;
    }

    /* setup probing freq 400kHz */
    ret = sdio_host_set_card_clk(slot, SDMMC_FREQ_PROBING);
    if (SDMMC_OK != ret)
        return ret;

    /* set as 1-bit during init */
    ret = sdio_host_set_bus_width(slot, 1); 
    if (SDMMC_OK != ret)
        return ret;

    /* init card */
    SDMMC_LOGI(TAG, "before init card");
    ret = sdmmc_card_init(host_p, card_p);
    if (SDMMC_OK != ret)
    {
        SDMMC_LOGE(TAG, "card init failed: 0x%x", ret);
        return ret;        
    }   

    /* print card info */
    sdmmc_card_print_info(stdout, card_p);

    return ret;
}

void sdio_host_config(int slot, sdmmc_host_t *host_p, sdmmc_card_t *card_p, FSdioCtrl *ctrl_p)
{
    FT_ASSERTVOID(host_p && ctrl_p);
    FT_ASSERTVOID(slot < FSDIO_HOST_INSTANCE_NUM);

    s_slot_id = slot;

    /* attach ctrl && card block to host */
    host_p->ctrl = (void *)ctrl_p;
    host_p->card = (void *)card_p;
    sdio_host_set_ctrl(host_p);

    /* init sdmmc host */
    /* host_p->flags = SDMMC_HOST_FLAG_8BIT | 
             SDMMC_HOST_FLAG_4BIT | 
             SDMMC_HOST_FLAG_1BIT | 
             SDMMC_HOST_FLAG_DDR  |  
             SDMMC_HOST_FLAG_SDIO;
    host_p->slot = s_slot_id; 
    host_p->max_freq_khz = SDMMC_FREQ_DEFAULT; 
    host_p->io_voltage = 3.3f; 
    host_p->command_timeout_ms = 0; */  
    host_p->flags |= SDMMC_HOST_FLAG_1BIT;
    host_p->flags &= ~SDMMC_HOST_FLAG_DDR;
    host_p->slot = s_slot_id;
    host_p->max_freq_khz = SDMMC_FREQ_PROBING;
    host_p->io_voltage = 3.3f;
    host_p->command_timeout_ms = 0;

    /* register sdio host ops */
    host_p->init = &sdio_host_init; 
    host_p->set_bus_width = &sdio_host_set_bus_width; 
    host_p->get_bus_width = &sdio_host_get_slot_width; 
    host_p->set_bus_ddr_mode = &sdio_host_set_bus_ddr_mode; 
    host_p->set_card_clk = &sdio_host_set_card_clk; 
    host_p->do_transaction = &sdio_host_do_transaction; 
    host_p->deinit = &sdio_host_deinit; 
    host_p->io_int_enable = sdio_host_io_int_enable; 
    host_p->io_int_wait = sdio_host_io_int_wait;

    return;
}

/**
 * @name: sdio_host_write_sectors
 * @msg: write sectors 
 * @return {*}
 * @param {sdmmc_host_t} *host_p
 * @param {u32} start_sector
 * @param {u32} sector_num
 * @param {u8} *buf_p
 */
sdmmc_err_t sdio_host_write_sectors(sdmmc_host_t *host_p, u32 start_sector, u32 sector_num, const u8 *buf_p)
{
    FT_ASSERTZERONUM(host_p && host_p->card && buf_p);
    sdmmc_err_t ret = SDMMC_OK;
    sdmmc_card_t *card_p = (sdmmc_card_t *)host_p->card;
    u32 blks = sector_num;
    u32 blk_idx = start_sector;
    const u8 *blk_buf_p;
    u32 cnt;

    blk_buf_p = buf_p;
    while (blks > 0)   
    {
        cnt = (blks > SDIO_MAX_BLK_TRANS) ? SDIO_MAX_BLK_TRANS : blks;
        ret = sdmmc_write_sectors(card_p, buf_p, blk_idx, cnt);
        if (SDMMC_OK != ret)
            break;

        blks        -= cnt;
        blk_idx     += cnt;
        blk_buf_p   += cnt * SDIO_MAX_BLK_TRANS;
    }

    return ret;
}

/**
 * @name: sdio_host_read_sectors
 * @msg: read sectors
 * @return {*}
 * @param {sdmmc_host_t} *host_p
 * @param {u32} start_sector
 * @param {u32} sector_num
 * @param {u8} *buf_p
 */
sdmmc_err_t sdio_host_read_sectors(sdmmc_host_t *host_p, u32 start_sector, u32 sector_num, u8 *buf_p)
{
    FT_ASSERTZERONUM(host_p && host_p->card && buf_p);
    sdmmc_err_t ret = SDMMC_OK;
    sdmmc_card_t *card_p = (sdmmc_card_t *)host_p->card;
    u32 blks = sector_num;
    u32 blk_idx = start_sector;
    const u8 *blk_buf_p;
    u32 cnt;

    blk_buf_p = buf_p;
    while (blks > 0)
    {
        cnt = (blks > SDIO_MAX_BLK_TRANS) ? SDIO_MAX_BLK_TRANS : blks;
        ret = sdmmc_read_sectors(card_p, buf_p, blk_idx, cnt);
        if (SDMMC_OK != ret)
            break;

        blks        -= cnt;
        blk_idx     += cnt;
        blk_buf_p   += cnt * SDIO_MAX_BLK_TRANS;
    }    

    return ret;
}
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
 * FilePath: cmd_sdio.c
 * Date: 2022-05-26 16:30:29
 * LastEditTime: 2022-05-26 16:30:29
 * Description:  This files is for SDIO shell command implmentation
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhugengyu  2022/6/7    init commit
 * 1.1   zhugengyu  2022/7/15   adpot to e2000
 */
/***************************** Include Files *********************************/
#include <string.h>
#include <stdio.h>
#include "strto.h"
#include "fkernel.h"

#include "sdkconfig.h"
#include "ftypes.h"
#include "fdebug.h"
#include "fassert.h"
#include "fio.h"
#include "fparameters.h"

#include "../src/shell.h"
#include "sdmmc_host.h"

/************************** Constant Definitions *****************************/
#define FSDIO_MAX_RW_BLK    100
#define FSDIO_BLOCK_SIZE    512
/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/
#define FSDIO_DEBUG_TAG "FSDIO-CMD"
#define FSDIO_ERROR(format, ...)   FT_DEBUG_PRINT_E(FSDIO_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSDIO_WARN(format, ...)    FT_DEBUG_PRINT_W(FSDIO_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSDIO_INFO(format, ...)    FT_DEBUG_PRINT_I(FSDIO_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSDIO_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FSDIO_DEBUG_TAG, format, ##__VA_ARGS__)

/************************** Function Prototypes ******************************/

/************************** Variable Definitions *****************************/
static sdmmc_host_instance_t tf_card;
static sdmmc_host_config_t tf_card_config;

static sdmmc_host_instance_t emmc_card;
static sdmmc_host_config_t emmc_card_config;

static u8 read_buf[FSDIO_MAX_RW_BLK * FSDIO_BLOCK_SIZE] = {0};
static u8 write_buf[FSDIO_MAX_RW_BLK * FSDIO_BLOCK_SIZE] = {0};
/*****************************************************************************/

static void SdCmdUsage()
{
    printf("usage:\r\n");
    printf("    sd init <id> <media type> <trans mode> <work mode>\r\n");
    printf("     -- init sdio instance\r\n");
    printf("        id: id of ctrller, e.g. 0, 1\r\n");
    printf("        medium type: e.g. tf, emmc\r\n");
    printf("        trans mode: e.g. dma, pio\r\n");
    printf("        work mode: e.g. poll, interrupt\r\n");
    printf("    sd read [start_blk] [blk_num] \r\n");
    printf("     -- read blk_num blocks from start_blk\r\n");
    printf("    sd write [start_blk] [blk_num] \r\n");
    printf("     -- write blk_num blocks from start_blk with the number\r\n");
    printf("    sd auto \r\n");
    printf("     -- run over-all test\r\n");
}

static int SdCmdAuto(void)
{
    int ret = 0;
    u32 blk = 0;
    u32 cnt = 4;

    memset(&tf_card_config, 0, sizeof(tf_card_config));

    printf("=====test tf card read write====\r\n");

#if defined(CONFIG_TARGET_E2000)
    tf_card_config.slot = FSDIO1_ID;
    tf_card_config.type = SDMMC_HOST_TYPE_FSDIO;
#elif defined(CONFIG_TARGET_F2000_4) || defined(CONFIG_TARGET_D2000)
    tf_card_config.slot = FSDMMC0_ID;
    tf_card_config.type = SDMMC_HOST_TYPE_FSDMMC;
#endif
    tf_card_config.flags = SDMMC_HOST_REMOVABLE_CARD | SDMMC_HOST_WORK_MODE_IRQ | SDMMC_HOST_WORK_MODE_DMA;

    ret = sdmmc_host_init(&tf_card, &tf_card_config);
    if (0 == ret)
    {
        (void)sdmmc_write_sectors(&tf_card.card, write_buf, blk, cnt);

        ret = sdmmc_read_sectors(&tf_card.card, read_buf, blk, cnt);
        if ((0 == ret) && (0 == memcmp(write_buf, read_buf, cnt * FSDIO_BLOCK_SIZE)))
        {
            FtDumpHexByte(read_buf, FSDIO_BLOCK_SIZE * min(cnt, (u32)2));
        }
        else
        {
            FSDIO_ERROR("tf card read/write failed");
            return -2;
        }
    }
    else
    {
        FSDIO_ERROR("tf init failed");
        return -3;        
    }

#if defined(CONFIG_TARGET_E2000)
    printf("=====test eMMC read write====\r\n");
    emmc_card_config.slot = FSDIO0_ID;
    emmc_card_config.type = SDMMC_HOST_TYPE_FSDIO;
    emmc_card_config.flags =  SDMMC_HOST_WORK_MODE_IRQ | SDMMC_HOST_WORK_MODE_DMA;

    ret = sdmmc_host_init(&emmc_card, &emmc_card_config);
    if (0 == ret)
    {
        (void)sdmmc_write_sectors(&emmc_card.card, write_buf, blk, cnt);

        ret = sdmmc_read_sectors(&emmc_card.card, read_buf, blk, cnt);
        if ((0 == ret) && (0 == memcmp(write_buf, read_buf, cnt * FSDIO_BLOCK_SIZE)))
        {
            FtDumpHexByte(read_buf, FSDIO_BLOCK_SIZE * min(cnt, (u32)2));
        }
        else
        {
            FSDIO_ERROR("eMMC read/write failed");
            return -2;
        }
    }
    else
    {
        FSDIO_ERROR("eMMC init failed");
        return -3;        
    }
#endif    

    return 0;
}

static int SdCmdEntry(int argc, char *argv[])
{
    int ret = 0;
    sdmmc_host_config_t *config = NULL;    
    sdmmc_host_instance_t *instance = NULL;
    int slot_id = 1U;

    if (argc < 2)
    {
        SdCmdUsage();
        return -1;
    }

    if (!strcmp(argv[1], "init"))
    {
        instance = &tf_card;
        config = &tf_card_config;

        memset(config, 0, sizeof(*config));

        if (argc > 2) /* id of sdio ctrl */
        {
            slot_id = (int)simple_strtoul(argv[2], NULL, 10); /* sdio instance id */
        }

        if (((argc > 3)) && (!strcmp(argv[3], "emmc"))) /* probe medium as emmc */
        {
            instance = &emmc_card;
            config = &emmc_card_config;

            config->flags &= ~SDMMC_HOST_REMOVABLE_CARD;            
        }
        else
        {
            config->flags |= SDMMC_HOST_REMOVABLE_CARD; 
        }

        if ((argc > 4) && (!strcmp(argv[4], "pio"))) /* data transfer type, by fifo wr or DMA */
        {
            config->flags &= ~SDMMC_HOST_WORK_MODE_DMA;
        }
        else
        {
            config->flags |= SDMMC_HOST_WORK_MODE_DMA;
        }

        if ((argc > 5) && (!strcmp(argv[5], "poll"))) /* work mode, by poll or interrupt */
        {
            config->flags &= ~SDMMC_HOST_WORK_MODE_IRQ;
        }
        else
        {
            config->flags |= SDMMC_HOST_WORK_MODE_IRQ;
        }

        config->slot = slot_id;
#if defined(CONFIG_TARGET_E2000)
        config->type = SDMMC_HOST_TYPE_FSDIO;
#elif defined(CONFIG_TARGET_F2000_4) || defined(CONFIG_TARGET_D2000)
        config->type = SDMMC_HOST_TYPE_FSDMMC;
#endif
        printf("init %s-%d in %s-%s mode, flags = 0x%x \r\n", 
                config->flags & SDMMC_HOST_REMOVABLE_CARD ? "microSD" : "eMMC", 
                config->slot,
                config->flags & SDMMC_HOST_WORK_MODE_DMA ? "DMA" : "PIO",
                config->flags & SDMMC_HOST_WORK_MODE_IRQ ? "IRQ" : "POLL",
                config->flags);
        ret = sdmmc_host_init(instance, config);
    }
    else if (!strcmp(argv[1], "read"))
    {
        u32 blk = 0;
        u32 cnt = 1;

        instance = &tf_card;

        if (((argc > 2)) && (!strcmp(argv[2], "emmc"))) /* set emmc */
        {
            instance = &emmc_card;
        }

        if (argc > 3)
        {
            blk = (u32)simple_strtoul(argv[3], NULL, 10); /* assign start block index  */
        }

        if (argc > 4)
        {
            cnt = (u32)simple_strtoul(argv[4], NULL, 10); /* assing num of block */
            cnt = min(cnt, (u32)FSDIO_MAX_RW_BLK);
        }

        if (FT_COMPONENT_IS_READY != instance->is_ready)
        {
            return -1;
        }

        printf("read blk %d cnt %d\r\n", blk, cnt);
        memset(read_buf, 0, FSDIO_BLOCK_SIZE * cnt);
        ret = sdmmc_read_sectors(&instance->card, read_buf, blk, cnt);
        if (0 == ret)
        {
            FtDumpHexByte(read_buf, FSDIO_BLOCK_SIZE * min(cnt, (u32)2));
        }
    }    
    else if (!strcmp(argv[1], "write"))
    {
        u32 blk = 0;
        u32 cnt = 1;

        instance = &tf_card;

        if (((argc > 2)) && (!strcmp(argv[2], "emmc"))) /* set emmc */
        {
            instance = &emmc_card;
        }

        if (argc > 3)
        {
            blk = simple_strtoul(argv[3], NULL, 10); /* assign start block index  */
        }

        if (argc > 4)
        {
            cnt = simple_strtoul(argv[4], NULL, 10); /* assing num of block */
            cnt = min(cnt, (u32)FSDIO_MAX_RW_BLK);
        }

        if (FT_COMPONENT_IS_READY != instance->is_ready)
        {
            return -1;
        }

        printf("write blk %d cnt %d\r\n", blk, cnt);
        for (u32 i = 0; i < cnt; i++) /* copy string to write buffer as each block */
        {
            memset(write_buf + i * FSDIO_BLOCK_SIZE, (blk + i + 1), FSDIO_BLOCK_SIZE);
        }

        ret = sdmmc_write_sectors(&instance->card, write_buf, blk, cnt);
    } 
    else if (!strcmp(argv[1], "auto"))
    {
        ret = SdCmdAuto();
    }

    return ret;
}

SHELL_EXPORT_EXIT_MSG(sd) =
{
    {0, "success"},
    {-1, "instance not ready"},
    {-2, "invalid parameters"}
};

SHELL_EXPORT_CMD_MSG(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), sd, SdCmdEntry, test sdio driver);
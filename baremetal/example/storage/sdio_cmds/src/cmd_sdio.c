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
#include "kernel.h"

#include "sdkconfig.h"
#include "ft_types.h"
#include "ft_debug.h"
#include "ft_assert.h"
#include "ft_io.h"
#include "parameters.h"

#include "../src/shell.h"
#include "fsdio_app.h"

/************************** Constant Definitions *****************************/
enum
{
    FSDIO_OPS_OK = 0,
    FSDIO_OPS_ALREADY_INIT,
    FSDIO_OPS_NOT_YET_INIT,
    FSDIO_OPS_INIT_FAILED,
    FSDIO_OPS_INVALID_PARAM,
    FSDIO_OPS_ALLOCATE_FAILED,
    FSDIO_OPS_WRITE_FAILED,
    FSDIO_OPS_READ_FAILED,
};

#define FSDIO_BLOCK_SIZE FSDIO_DEFAULT_BLOCK_SZ
/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/
#define FSDIO_DEBUG_TAG "FSDIO-CMD"
#define FSDIO_ERROR(format, ...)   FT_DEBUG_PRINT_E(FSDIO_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSDIO_WARN(format, ...)    FT_DEBUG_PRINT_W(FSDIO_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSDIO_INFO(format, ...)    FT_DEBUG_PRINT_I(FSDIO_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSDIO_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FSDIO_DEBUG_TAG, format, ##__VA_ARGS__)

/************************** Function Prototypes ******************************/

/************************** Variable Definitions *****************************/
static sdmmc_instance_t instance;
static boolean sdmmc_ok = FALSE;

/*****************************************************************************/
static int FSdioOpsInit(u32 instance_id, boolean dma_trans, boolean irq_mode, 
                        boolean is_emmc, boolean is_tf)
{
    if (TRUE == sdmmc_ok)
    {
        FSDIO_ERROR("sdmmc host already init");
        return FSDIO_OPS_ALREADY_INIT;
    }

    if (TRUE == is_emmc && is_tf)
    {
        FSDIO_ERROR("medium can only be emmc or tf");
        return FSDIO_OPS_INVALID_PARAM;
    }

    memset(&instance, 0, sizeof(instance));

    /* config sdio */
    instance.flags |= dma_trans ? FSDMMC_DMA_TRANS : FSDMMC_PIO_TRANS;
    instance.flags |= is_emmc ? FSDMMC_IS_EMMC : 0;
    instance.flags |= is_tf ? FSDMMC_IS_TF : 0;
    instance.flags |= irq_mode ? FSDMMC_IRQ_MODE : 0;

    /* input configs */
    sdio_host_config(instance_id, &instance);
    if (SDMMC_OK != sdio_host_init()) /* init sdio ctrl, start send init cmd */
    {
        FSDIO_ERROR("sdmmc host init failed");
        return FSDIO_OPS_INIT_FAILED;
    }

    sdmmc_ok = TRUE;
    return FSDIO_OPS_OK;
}

static int FSdioOpsDeinit(void)
{
    if (FALSE == sdmmc_ok)
    {
        return FSDIO_OPS_NOT_YET_INIT;
    }

    (void)sdio_host_deinit(); /* de-init sdio */
    sdmmc_ok = FALSE;
    return FSDIO_OPS_OK;
}

static int FSdioOpsWrite(u32 blk, u32 blk_num, char *strs[], int str_num)
{
    if (FALSE == sdmmc_ok) /* check if init done */
    {
        FSDIO_ERROR("please probe sd card first");
        return FSDIO_OPS_NOT_YET_INIT;
    }

    if (blk_num != (u32)str_num) /* check input param */
    {
        FSDIO_ERROR("invalid blk num");
        return FSDIO_OPS_INVALID_PARAM;
    }

    int i;
    int ret = FSDIO_OPS_OK;
    u8 *write_buf = sdmmc_align_malloc(blk_num * FSDIO_BLOCK_SIZE, TRUE);
    if (NULL == write_buf) /* allocate memory as write buffer */
    {
        FSDIO_ERROR("failed to allocate write buffer");
        return FSDIO_OPS_ALLOCATE_FAILED;
    }

    memset(write_buf, 0, blk_num * FSDIO_BLOCK_SIZE);
    for (i = 0; i < str_num; i++) /* copy string to write buffer as each block */
    {
        if ((NULL == strs[i]) || (0 == strlen(strs[i])))
        {
            ret = FSDIO_OPS_INVALID_PARAM;
            goto err_exit;
        }

        memcpy(write_buf + i * FSDIO_BLOCK_SIZE, strs[i], strlen(strs[i]) + 1);
    }

    ret = ((SDMMC_OK == sdio_host_write_sectors(&instance, blk, blk_num, write_buf)) ?
           FSDIO_OPS_OK : FSDIO_OPS_WRITE_FAILED); /* could be single block or mulit block write */
err_exit:
    sdmmc_align_free(write_buf); /* free write buffer */
    return ret;
}

static int FSdioOpsRead(u32 blk, u32 blk_num)
{
    if (FALSE == sdmmc_ok)
    {
        FSDIO_ERROR("please probe sd card first");
        return FSDIO_OPS_NOT_YET_INIT;
    }

    int ret;
    u8 *read_buf = sdmmc_align_malloc(blk_num * FSDIO_BLOCK_SIZE, TRUE);
    if (NULL == read_buf) /* allocate read buffer */
    {
        FSDIO_ERROR("failed to allocate read buffer");
        return FSDIO_OPS_ALLOCATE_FAILED;
    }

    memset(read_buf, 0, blk_num * FSDIO_BLOCK_SIZE);
    ret = ((SDMMC_OK == sdio_host_read_sectors(&instance, blk, blk_num, read_buf)) ?
            FSDIO_OPS_OK : FSDIO_OPS_READ_FAILED);  /* could be single block or mulit block read */

    if (FSDIO_OPS_OK == ret)  /* dump data read just now */
        FtDumpHexByte(read_buf, FSDIO_BLOCK_SIZE * blk_num);

    sdmmc_align_free(read_buf); /* free read buffer */
    return ret;
}

static void FSdioCmdUsage()
{
    printf("usage:\r\n");
    printf("    sdio init <id> <media type> <trans mode> <work mode>\r\n");
    printf("     -- init sdio instance\r\n");
    printf("        id: id of ctrller, e.g. 0, 1\r\n");
    printf("        medium type: e.g. tf, emmc\r\n");
    printf("        trans mode: e.g. dma, pio\r\n");
    printf("        work mode: e.g. poll, interrupt\r\n");
    printf("    sdio read [start_blk] [blk_num] \r\n");
    printf("     -- read blk_num blocks from start_blk\r\n");
    printf("    sdio write [start_blk] [blk_num] [string] \r\n");
    printf("     -- write blk_num blocks from start_blk with the same string\r\n");
}

static int FSdioCmdEntry(int argc, char *argv[])
{
    int ret = FSDIO_OPS_OK;

    if (argc < 2)
    {
        FSdioCmdUsage();
        return -1;
    }

    if (!strcmp(argv[1], "init"))
    {
        boolean dma_trans_mode = TRUE;
        boolean irq_mode = FALSE;
        u32 sdio_id = FSDIO_HOST_INSTANCE_0;
        boolean is_emmc = FALSE;
        boolean is_tf = FALSE;

        if (argc >= 3) /* id of sdio ctrl */
        {
            sdio_id = (u32)simple_strtoul(argv[2], NULL, 10); /* sdio instance id */
        }

        if (argc >= 4)
        {
            if (!strcmp(argv[3], "emmc")) /* probe medium as emmc */
            {
                is_emmc = TRUE;
                is_tf = FALSE;
                printf("emmc in sdio-%d\r\n", sdio_id);
            }
            else if (!strcmp(argv[3], "tf")) /* probe medium as tf card */
            {
                is_tf = TRUE;
                is_emmc = FALSE;
                printf("tf in sdio-%d\r\n", sdio_id);
            }
            else
            {
                FSDIO_ERROR("invalid input parameters");
                return ret;
            }
        }

        if ((argc >= 5) && (!strcmp(argv[4], "pio"))) /* data transfer type, by fifo wr or DMA */
        {
            dma_trans_mode = FALSE;
            printf("I/O data by PIO Fifo\r\n");
        }

        if ((argc >= 6) && (!strcmp(argv[5], "irq"))) /* work mode, by poll or interrupt */
        {
            irq_mode = TRUE;
            printf("wait cmd/data done in interrupt\r\n");
        }

        ret = FSdioOpsInit(sdio_id, dma_trans_mode, irq_mode, is_emmc, is_tf);
    }
    else if (!strcmp(argv[1], "deinit"))
    {
        ret = FSdioOpsDeinit();
    }
    else if (!strcmp(argv[1], "read"))
    {
        u32 blk = 0;
        u32 cnt = 1;

        if (argc >= 3)
        {
            blk = simple_strtoul(argv[2], NULL, 10); /* assign start block index  */
        }

        if (argc >= 4)
        {
            cnt = simple_strtoul(argv[3], NULL, 10); /* assing num of block */
        }

        printf("read blk %d cnt %d\r\n", blk, cnt);
        ret = FSdioOpsRead(blk, cnt);
    }
    else if (!strcmp(argv[1], "write"))
    {
        u32 blk = 0;
        u32 cnt = 1;
        char *str = "write anything to sdio card";

        if (argc >= 3)
        {
            blk = simple_strtoul(argv[2], NULL, 10); /* assign start block index  */
        }

        if (argc >= 4)
        {
            cnt = simple_strtoul(argv[3], NULL, 10); /* assing num of block */
        }

        printf("write blk %d to %d\r\n", blk, blk + cnt);

        if (argc >= 5)
        {
            ret = FSdioOpsWrite(blk, cnt, &argv[4], argc - 4);  /* assign contents of block write */
        }
        else
        {
            ret = FSdioOpsWrite(blk, cnt, &str, 1);
        }
    }
    else if (!strcmp(argv[1], "dump"))
    {
        if (0 != instance.ctrl.config.base_addr) 
        {
            FSdioDumpRegister(instance.ctrl.config.base_addr); /* dump registers */
        }   
    }

    return ret;
}

SHELL_EXPORT_EXIT_MSG(sdio) =
{
    {FSDIO_OPS_OK, "success"},
    {FSDIO_OPS_ALREADY_INIT, "init twice"},
    {FSDIO_OPS_NOT_YET_INIT, "not yet init"},
    {FSDIO_OPS_INIT_FAILED, "init failed"},
    {FSDIO_OPS_INVALID_PARAM, "invalid input params"},
    {FSDIO_OPS_ALLOCATE_FAILED, "allocate memory failed"},
    {FSDIO_OPS_WRITE_FAILED, "write card failed"},
    {FSDIO_OPS_READ_FAILED, "read card failed"}
};

SHELL_EXPORT_CMD_MSG(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), sdio, FSdioCmdEntry, test sdio driver);
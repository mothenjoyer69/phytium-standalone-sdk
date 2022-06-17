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

#define FSDIO_BLOCK_SIZE 512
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
static int FSdioOpsInit(u32 instance_id, boolean speed_50_mhz, boolean voltage_1_8)
{
    if (TRUE == sdmmc_ok)
    {
        FSDIO_ERROR("sdmmc host already init");
        return FSDIO_OPS_ALREADY_INIT;
    }

    memset(&instance, 0, sizeof(instance));

    /* 设置速率和电压 */
    instance.speed_50_mhz = speed_50_mhz;
    instance.voltage_1_8 = voltage_1_8;

    /* 配置sdio */
    sdio_host_config(instance_id, &instance);
    if (SDMMC_OK != sdio_host_init()) /* 初始化sdio */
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

    (void)sdio_host_deinit(); /* 去初始化sdio */
    sdmmc_ok = FALSE;
    return FSDIO_OPS_OK;
}

static int FSdioOpsWrite(u32 blk, u32 blk_num, char *strs[], int str_num)
{
    if (FALSE == sdmmc_ok) /* 检查是否初始化 */
    {
        FSDIO_ERROR("please probe sd card first");
        return FSDIO_OPS_NOT_YET_INIT;
    }

    if (blk_num != (u32)str_num) /* 检查输入参数 */
    {
        FSDIO_ERROR("invalid blk num");
        return FSDIO_OPS_INVALID_PARAM;
    }

    int i;
    int ret = FSDIO_OPS_OK;
    u8 *write_buf = sdmmc_align_malloc(blk_num * FSDIO_BLOCK_SIZE, TRUE);
    if (NULL == write_buf) /* 分配一块动态内存 */
    {
        FSDIO_ERROR("failed to allocate write buffer");
        return FSDIO_OPS_ALLOCATE_FAILED;
    }

    memset(write_buf, 0, blk_num * FSDIO_BLOCK_SIZE);
    for (i = 0; i < str_num; i++) /* 将每一个string复制到block-i的起始位置 */
    {
        if ((NULL == strs[i]) || (0 == strlen(strs[i])))
        {
            ret = FSDIO_OPS_INVALID_PARAM;
            goto err_exit;
        }

        memcpy(write_buf + i * FSDIO_BLOCK_SIZE, strs[i], strlen(strs[i]) + 1);
    }

    ret = ((SDMMC_OK == sdio_host_write_sectors(&instance, blk, blk_num, write_buf)) ?
           FSDIO_OPS_OK : FSDIO_OPS_WRITE_FAILED); /* 写单块或者多块 */
err_exit:
    sdmmc_align_free(write_buf); /* 释放动态内存 */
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
    if (NULL == read_buf) /* 分配一块动态内存 */
    {
        FSDIO_ERROR("failed to allocate read buffer");
        return FSDIO_OPS_ALLOCATE_FAILED;
    }

    memset(read_buf, 0, blk_num * FSDIO_BLOCK_SIZE);
    ret = ((SDMMC_OK == sdio_host_read_sectors(&instance, blk, blk_num, read_buf)) ?
            FSDIO_OPS_OK : FSDIO_OPS_READ_FAILED);  /* 读单块或者多块 */

    if (FSDIO_OPS_OK == ret)  /* 读成功打印读到数据 */
        FtDumpHexByte(read_buf, FSDIO_BLOCK_SIZE * blk_num);

    sdmmc_align_free(read_buf); /* 释放动态内存 */
    return ret;
}

static int FSdioOpsCfgLsd(u32 val)
{
    FSDIO_INFO("Prev LSD CFG: 0x%x", FtIn32(0x2807e0c0));
    FtOut32(FLSD_CONFIG_BASE + FLSD_NAND_MMCSD_HADDR, val); /* 配置creg_nand_mmcsd的DMA通路 */
    FSDIO_INFO("Curr LSD CFG: 0x%x", FtIn32(0x2807e0c0));

    return FSDIO_OPS_OK;
}

static void FSdioCmdUsage()
{
    printf("usage:\r\n");
    printf("    sdio init <50> <1.8>\r\n");
    printf("     -- init sdio instance\r\n");
    printf("        50: set card clk at 50MHz, otherwise 25MHz");
    printf("        1.8: set card voltage at 1.8v, otherwise 3.3v");
    printf("    sdio read [start_blk] [blk_num] \r\n");
    printf("        -- read blk_num blocks from start_blk\r\n");
    printf("    sdio write [start_blk] [blk_num] [string] \r\n");
    printf("        -- write blk_num blocks from start_blk with the same string\r\n");
}

static int FSdioCmdEntry(int argc, char *argv[])
{
    int ret = FSDIO_OPS_OK;

    if (!strcmp(argv[1], "init"))
    {
        boolean speed_50mhz = FALSE;
        boolean voltage_1_8 = FALSE;

        if ((argc >= 3) && (!strcmp(argv[2], "50")))
        {
            speed_50mhz = TRUE;
            printf("SD Speed => 50MHz\r\n");
        }

        if ((argc >= 4) && (!strcmp(argv[3], "1.8")))
        {
            voltage_1_8 = TRUE;
            printf("SD Card Voltage => 1.8v\r\n");
        }

        ret = FSdioOpsInit(FSDIO_HOST_INSTANCE_0, speed_50mhz, voltage_1_8);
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
            blk = simple_strtoul(argv[2], NULL, 10); /* 指定从哪一块开始读 */
        }

        if (argc >= 4)
        {
            cnt = simple_strtoul(argv[3], NULL, 10); /* 指定读多少块 */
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
            blk = simple_strtoul(argv[2], NULL, 10); /* 指定从哪一块开始写 */
        }

        if (argc >= 4)
        {
            cnt = simple_strtoul(argv[3], NULL, 10); /* 指定写多少块 */
        }

        if (argc >= 5)
        {
            ret = FSdioOpsWrite(blk, cnt, &argv[4], argc - 4);  /* 指定多块写的内容 */
        }
        else
        {
            ret = FSdioOpsWrite(blk, cnt, &str, 1);
        }
    }
    else if (!strcmp(argv[1], "dump"))
    {
        FSdioDumpRegister(instance.ctrl.config.base_addr);
    }
    else if (!strcmp(argv[1], "cfg-lsd"))
    {
        u32 reg_val = 0x0;
        if (argc >= 3)
            reg_val = (u32)simple_strtoul(argv[2], NULL, 10);

        ret = FSdioOpsCfgLsd(reg_val);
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
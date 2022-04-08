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
 * FilePath: cmd_fsdmmc.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:55:04
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "strto.h"
#include "generic_timer.h"
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif
#include "ft_debug.h"
#include "parameters.h"
#include "../src/shell.h"

#include "fsdmmc_app.h"

#include "fsdmmc_hw.h"


#define FSDMMC_BLOCK_SIZE    512
#define FSDMMC_MAX_BLK_TRANS 8

#define FSDMMC_DEBUG_TAG "FSDMMC-CMD"
#define FSDMMC_ERROR(format, ...)   FT_DEBUG_PRINT_E(FSDMMC_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSDMMC_WARN(format, ...)    FT_DEBUG_PRINT_W(FSDMMC_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSDMMC_INFO(format, ...)    FT_DEBUG_PRINT_I(FSDMMC_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSDMMC_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FSDMMC_DEBUG_TAG, format, ##__VA_ARGS__)


static sdmmc_instance_t instance;
static boolean sdmmc_ok = FALSE;

static int FSdmmcInit()
{
    if (FT_COMPONENT_IS_READY == instance.is_ready)
    {
        FSDMMC_WARN("sdmmc host already init\r\n");
        return 0;
    }

    memset(&instance, 0, sizeof(instance));

    sdmmc_host_config(&instance, FSDMMC_HOST_INSTANCE_0);
    if (SDMMC_OK != sdmmc_host_init())
    {
        FSDMMC_ERROR("sdmmc host init failed\r\n");
        return -1;
    }

    sdmmc_ok = TRUE;
    return 0;
}

static int FSdmmcWrite(u32 blk, u32 blk_num, char *strs[], int str_num)
{
    if (FALSE == sdmmc_ok)
    {
        FSDMMC_ERROR("please probe sd card first");
        return -4;
    }

    if (blk_num != (u32)str_num)
    {
        FSDMMC_ERROR("invalid blk num");
        return -2;
    }

    int i;
    int ret;
    u8 *write_buf = sdmmc_align_malloc(blk_num * FSDMMC_BLOCK_SIZE, TRUE);
    if (NULL == write_buf)
    {
        FSDMMC_ERROR("failed to allocate write buffer");
        return -3;
    }

    memset(write_buf, 0, blk_num * FSDMMC_BLOCK_SIZE);
    for (i = 0; i < str_num; i++)
    {
        if ((NULL == strs[i]) || (0 == strlen(strs[i])))
        {
            return -1;
        }

        memcpy(write_buf + i * FSDMMC_BLOCK_SIZE, strs[i], strlen(strs[i]) + 1);
    }

    ret = sdmmc_host_write_sectors(&instance, blk, blk_num, write_buf);

    sdmmc_align_free(write_buf);
    return ret;
}

static int FSdmmcRead(u32 blk, u32 blk_num)
{
    if (FALSE == sdmmc_ok)
    {
        FSDMMC_ERROR("please probe sd card first");
        return -4;
    }

    int ret;
    u8 *read_buf = sdmmc_align_malloc(blk_num * FSDMMC_BLOCK_SIZE, TRUE);
    if (NULL == read_buf)
    {
        FSDMMC_ERROR("failed to allocate read buffer");
        return -3;
    }

    memset(read_buf, 0, blk_num * FSDMMC_BLOCK_SIZE);
    ret = sdmmc_host_read_sectors(&instance, blk, blk_num, read_buf);
    if (0 == ret)
        FtDumpHexByte(read_buf, FSDMMC_BLOCK_SIZE * blk_num);
    
    return ret;
}

void FSdmmcInternalProbe(uintptr base_addr)
{
    typedef struct 
    {
        uintptr     offset;
        const char *name;
    } FSdmmcRegisterMap;

    static FSdmmcRegisterMap reg_info[] =
    {
        {FSDMMC_CONTROLL_SETTING_REG_OFFSET, "CONTROLL_SETTING"},  /* Controller configuration register */
        {FSDMMC_ARGUMENT_REG_OFFSET, "ARGUMENT"},          /* Parameter register */
        {FSDMMC_CMD_SETTING_REG_OFFSET, "CMD_SETTING"},       /* Command register */
        {FSDMMC_CLOCK_DIV_REG_OFFSET, "CLOCK_DIV"},         /* Clock division register */
        {FSDMMC_SOFTWARE_RESET_REG_OFFSET, "SOFTWARE_RESET"},    /* Reset control register */
        {FSDMMC_POWER_CONTROLL_REG_OFFSET, "POWER_CONTROLL"},    /* Power control register */
        {FSDMMC_TIMEOUT_CMD_REG_OFFSET, "TIMEOUT_CMD"},       /* Cmd Timeout setting register */
        {FSDMMC_TIMEOUT_DATA_REG_OFFSET, "TIMEOUT_DATA"},      /* Data timeout setting register */
        {FSDMMC_NORMAL_INT_EN_REG_OFFSET, "NORMAL_INT_EN"},     /* Interrupt Enable Register */
        {FSDMMC_ERROR_INT_EN_REG_OFFSET, "ERROR_INT_EN"},      /* Error Interrupt Enable Register */
        {FSDMMC_BD_ISR_EN_REG_OFFSET, "BD_ISR_EN"},         /* Data Transfer Interrupt Enable Register */
        {FSDMMC_CAPABILIES_REG_OFFSET, "CAPABILIES"},        /* capabilies register */
        {FSDMMC_SD_DRV_REG_OFFSET, "SD_DRV"},            /* SD card driver phase register */
        {FSDMMC_SD_SAMP_REG_OFFSET, "SD_SAMP"},           /* SD card sampling phase register */
        {FSDMMC_SD_SEN_REG_OFFSET, "SD_SEN"},            /* Card detection controller */
        {FSDMMC_HDS_AXI_REG_CONF1_REG_OFFSET, "HDS_AXI"}, /* AXI boundary configuration register 1 */
        {FSDMMC_DAT_IN_M_RX_BD_REG_OFFSET, "DAT_IN_M_RX_BD"},    /*  SD BD RX address register */
        {FSDMMC_DAT_IN_M_TX_BD_REG_OFFSET, "DAT_IN_M_TX_BD"},    /*  SD BD TX address register */
        {FSDMMC_BLK_CNT_REG_OFFSET, "BLK_CNT"},           /*  Block reads and writes configuration registers */
        {FSDMMC_HDS_AXI_REG_CONF2_REG_OFFSET, "HDS_AXI_REG_CONF2"}, /*  AXI boundary configuration register 2 */
        {FSDMMC_NORMAL_INT_STATUS_REG_OFFSET, "NORMAL_INT_STATUS"}, /*  Interrupt status register */
        {FSDMMC_ERROR_INT_STATUS_REG_OFFSET, "ERROR_INT_STATUS"},  /*  ERROR interrupt register */
        {FSDMMC_BD_ISR_REG_OFFSET , "BD_ISR"},           /*  Data Transfer Interrupt Status Register */
        {FSDMMC_BD_STATUS_REG_OFFSET, "BD_STATUS"},         /*  BD descriptor register */
        {FSDMMC_STATUS_REG_OFFSET, "STATUS"},            /*  Status register */
        {FSDMMC_BLOCK_REG_OFFSET, "BLOCK"},             /*  Block length register */
        {FSDMMC_CMD_RESP_1_REG_OFFSET, "CMD_RESP_1"},        /*  Command response register 1 */
        {FSDMMC_CMD_RESP_2_REG_OFFSET, "CMD_RESP_2"},        /*  Command response register 2 */
        {FSDMMC_CMD_RESP_3_REG_OFFSET, "CMD_RESP_3"},        /*  Command response register 3 */
        {FSDMMC_CMD_RESP_4_REG_OFFSET, "CMD_RESP_4"}        /*  Command response register 4 */
    };

    size_t loop;
    const size_t reg_num = sizeof(reg_info) / sizeof(reg_info[0]);

    FSDMMC_INFO("===internal probe beg===");

    for (loop = 0; loop < reg_num; loop++)
    {
        FSDMMC_INFO("    [%s] : 0x%x", 
                        reg_info[loop].name, 
                        FSDMMC_READ_REG(base_addr, reg_info[loop].offset));
    }

    FSDMMC_INFO("===internal probe end===");
}

static void FSdmmcUsage()
{
	printf("usage:\r\n");
	printf("    fsdmmc probe\r\n");
    printf("        -- print mmcsd card info\r\n");    
    printf("    fsdmmc read [start_blk] [blk_num] \r\n");
    printf("        -- read blk_num blocks from start_blk\r\n");
    printf("    fsdmmc write [start_blk] [blk_num] [string] \r\n");
    printf("        -- write blk_num blocks from start_blk with the same string\r\n");
}

static int FSdmmcCmdEntry(int argc, char *argv[])
{
    u32 err = FSDMMC_SUCCESS;
	u32 blk, cnt, align;
	void *addr;
    char *str;
    int ret = 0;

    if(argc < 2)
	{
		FSdmmcUsage();
        return -1;
	}

    /* init sdmmc ctrl if not ready */
    if(!strcmp(argv[1], "probe"))
    {
        ret = FSdmmcInit();
    }
    else if (!strcmp(argv[1], "read"))
    {
        if(argc < 4)
        {
            FSdmmcUsage();
            return -1;
        }

        blk = simple_strtoul(argv[2], NULL, 16);
        cnt = simple_strtoul(argv[3], NULL, 16);
        printf("read blk %d cnt %d\r\n", blk, cnt);
        ret = FSdmmcRead(blk, cnt);
    }
    else if (!strcmp(argv[1], "write"))
    {
        if(argc < 5)
        {
            FSdmmcUsage();
            return -1;
        }

        blk = simple_strtoul(argv[2], NULL, 16);
        cnt = simple_strtoul(argv[3], NULL, 16);
        ret = FSdmmcWrite(blk, cnt, &argv[4], argc - 4);    
    }

    return ret;
}
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), fsdmmc, FSdmmcCmdEntry, test sdmmc driver);
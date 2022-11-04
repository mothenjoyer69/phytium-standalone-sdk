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
 * FilePath: qspi_flash_example.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-25 11:44:28
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include <string.h>
#include <stdio.h>
#include "fkernel.h"
#include "fdebug.h"
#include "ftypes.h"
#include "fparameters.h"
#include "fpinctrl.h"
#include "fqspi_flash.h"
#include "fqspi.h"

#define FQSPI_DEBUG_TAG "FQSPI_TEST"
#define FQSPI_ERROR(format, ...)    FT_DEBUG_PRINT_E(FQSPI_DEBUG_TAG, format, ##__VA_ARGS__)
#define FQSPI_WARN(format, ...)     FT_DEBUG_PRINT_W(FQSPI_DEBUG_TAG, format, ##__VA_ARGS__)
#define FQSPI_INFO(format, ...)     FT_DEBUG_PRINT_I(FQSPI_DEBUG_TAG, format, ##__VA_ARGS__)
#define FQSPI_DEBUG(format, ...)    FT_DEBUG_PRINT_D(FQSPI_DEBUG_TAG, format, ##__VA_ARGS__)

#define DAT_LENGTH  128

static FQspiCtrl qspi_ctrl;


u32 FQspiInit(void)
{
    u32 qspi_id = FQSPI_INSTANCE_0;
    u32 ret = FQSPI_SUCCESS;

#if defined(CONFIG_TARGET_E2000)
    FIOPadSetQspiMux(qspi_id, FQSPI_CS_0);
    FIOPadSetQspiMux(qspi_id, FQSPI_CS_1);
#endif

    FQspiDeInitialize(&qspi_ctrl);

    FQspiConfig pconfig = *FQspiLookupConfig(qspi_id);

    /* norflash init, include reset and read flash_size */
    ret = FQspiCfgInitialize(&qspi_ctrl, &pconfig);
    if (FQSPI_SUCCESS != ret)
    {
        FQSPI_ERROR("qspi init failed");
        return ret;
    } 
    else
    {
        FQSPI_INFO("qspi init successed");
    }

    /* detect connected flash infomation */
    ret = FQspiFlashDetect(&qspi_ctrl);
    if (FQSPI_SUCCESS != ret)
    {
        FQSPI_ERROR("qspi flash detect failed");
        return ret;
    } 
    else
    {
        FQSPI_INFO("qspi flash detect successed");
    }

    return ret;
}

u32 NorFlashWrite(u32 flash_addr, char *strs[])
{
    FQspiCtrl *pctrl = &qspi_ctrl;
    FQspiConfig *pconfig = &qspi_ctrl.config;
    u32 ret = FQSPI_SUCCESS;
    u8 wr_buf[DAT_LENGTH] = {0};
    
    if ((NULL == strs[0]) || (0 == strlen(strs[0])))
    {
        return FQSPI_INVAL_PARAM;
    }
    u8 len = strlen(strs[0]) + 1;
    memcpy(wr_buf, strs[0], len);

    ret = FQspiFlashErase(pctrl, FQSPI_FLASH_CMD_SE, flash_addr);
    if (FQSPI_SUCCESS != ret)
    {
        printf("failed to erase mem, test result 0x%x\r\n", ret);
        return ret;
    }

    /* write norflash data */
    ret = FQspiFlashWriteData(pctrl, FQSPI_FLASH_CMD_PP, flash_addr, wr_buf, len);
    
    if (FQSPI_SUCCESS != ret)
    {
        printf("failed to write mem, test result 0x%x\r\n", ret);
        return ret;
    }
    else
    {
        printf("write success!\r\n");
    }

    return ret;
}

u32 NorFlashRead(u8 cmd, u32 flash_addr)
{
    FQspiCtrl *pctrl = &qspi_ctrl;
    u32 ret = FQSPI_SUCCESS;
    static u8 cmd_bak = 0;
    
    u8 rd_buf[DAT_LENGTH];
    
    /* read norflash data */
    if(cmd != cmd_bak)
    {
        ret |= FQspiFlashReadDataConfig(pctrl, cmd);
        cmd_bak = cmd;
        if (FQSPI_SUCCESS != ret)
        {
            printf("failed to config read, test result 0x%x\r\n", ret);
            return ret;
        }
    }

    size_t read_len = FQspiFlashReadData(pctrl, flash_addr, rd_buf, DAT_LENGTH);
    
    if (read_len != DAT_LENGTH)
    {
        printf("failed to read mem, read len = %d\r\n", read_len);
        return ret;
    }
    else
    {
        printf("read success!\r\n");
    }
    
    FtDumpHexByte(rd_buf, DAT_LENGTH);

    return ret;
}


void FQspiCsNumSetTest(u8 channel)
{
    FQspiChannelSet(&qspi_ctrl, channel);
}

u32 FQspiAutoTest(void)
{
    #define WRITE_READ_ADDR 0x360000
    
    u32 qspi_id = FQSPI_INSTANCE_0;
    u32 ret = FQSPI_SUCCESS;

    u8 read_cmd = FQSPI_FLASH_CMD_READ;

    u8 read_buf[DAT_LENGTH];
    u8 write_buf[DAT_LENGTH];

    FQspiCtrl *pctrl = &qspi_ctrl;

#if defined(CONFIG_TARGET_E2000)
    FIOPadSetQspiMux(qspi_id, FQSPI_CS_0);
    FIOPadSetQspiMux(qspi_id, FQSPI_CS_1);
#endif

    FQspiDeInitialize(pctrl);

    FQspiConfig pconfig = *FQspiLookupConfig(qspi_id);

    /* norflash init, include reset and read flash_size */
    ret = FQspiCfgInitialize(pctrl, &pconfig);
    if (FQSPI_SUCCESS != ret)
    {
        FQSPI_ERROR("qspi init failed");
        return ret;
    }
    else
    {
        FQSPI_INFO("qspi init successed");
    }

    /* detect connected flash infomation */
    ret = FQspiFlashDetect(pctrl);
    if (FQSPI_SUCCESS != ret)
    {
        FQSPI_ERROR("qspi flash detect failed");
        return ret;
    } 
    else
    {
        FQSPI_INFO("qspi flash detect successed");
    }

    memset(write_buf, 0, sizeof(write_buf));
    for (u8 i = 0; i < sizeof(write_buf); i++)
    {
        write_buf[i] = i;
    }
    /* erase norflash */
    ret = FQspiFlashErase(pctrl, FQSPI_FLASH_CMD_SE, WRITE_READ_ADDR);
    if (FQSPI_SUCCESS != ret)
    {
        FQSPI_ERROR("failed to erase mem, test result 0x%x\r\n", ret);
        return ret;
    }

    /* write norflash data */
    ret = FQspiFlashWriteData(pctrl, FQSPI_FLASH_CMD_PP, WRITE_READ_ADDR, write_buf, sizeof(write_buf));
    if (FQSPI_SUCCESS != ret)
    {
        FQSPI_ERROR("failed to write mem, test result 0x%x\r\n", ret);
        return ret;
    }
    else
    {
        FQSPI_INFO("write success!\r\n");
    }

    /* read norflash data */
    ret = FQspiFlashReadDataConfig(pctrl, read_cmd);
    if (FQSPI_SUCCESS != ret)
    {
        FQSPI_ERROR("failed to config read, test result 0x%x\r\n", ret);
        return ret;
    }
    memset(read_buf, 0, sizeof(read_buf));
    size_t read_len = FQspiFlashReadData(pctrl, WRITE_READ_ADDR, read_buf, sizeof(read_buf));
    if (read_len != sizeof(read_buf))
    {
        FQSPI_ERROR("failed to read mem, read len = %d\r\n", read_len);
        return ret;
    }
    else
    {
        FQSPI_INFO("read success!\r\n");
    }

    for(u8 i = 0; i < sizeof(read_buf); i++)
    {
        if(read_buf[i] != write_buf[i])
        {
            FQSPI_ERROR("The read and write data is inconsistent\r\n");
            return FQSPI_NOT_SUPPORT;
        }
    }

    FQSPI_INFO("qspi flash write and read success, auto test success\r\n");

    FQspiDeInitialize(pctrl);

    return ret;
}
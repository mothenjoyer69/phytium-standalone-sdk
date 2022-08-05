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
#include "kernel.h"
#include "ft_debug.h"
#include "ft_types.h"
#include "generic_timer.h"
#include "parameters.h"
#include "fpinctrl.h"
#include "fqspi_flash.h"
#include "fqspi.h"
#include "fsleep.h"
#include "f_printk.h"

#define SR1NV_WIP_D       BIT(0)
#define SR1NV_BP_NV       GENMASK(4, 2) 

#define DAT_LENGTH  (128)
static u8 rd_buf[DAT_LENGTH];
static u8 wr_buf[DAT_LENGTH];

static FQspiCtrl ctrl;

u32 FQspiInit(void)
{
    u32 qspi_id = FQSPI_INSTANCE_0;
    u32 ret = FQSPI_SUCCESS;

#if defined(CONFIG_TARGET_E2000)
    FIOPadSetQspiMux(qspi_id, FQSPI_CS_0);
    FIOPadSetQspiMux(qspi_id, FQSPI_CS_1);
#endif

    GenericTimerStart();

    FQspiDeInitialize(&ctrl);

    FQspiConfig pconfig = *FQspiLookupConfig(qspi_id);

    /* norflash init, include reset and read flash_size */
    ret = FQspiCfgInitialize(&ctrl, &pconfig);
    if (FQSPI_SUCCESS != ret)
    {
        FQSPI_ERROR("qspi init failed");
    } 
    else
    {
        FQSPI_INFO("qspi init successed");
    }
    return ret;
}

u32 NorFlashPortWrite(u32 flash_addr, char *strs[])
{
    FQspiCtrl *pctrl = &ctrl;

    u32 ret = FQSPI_SUCCESS;

    u8 wr_buf[DAT_LENGTH] = {0};
    
    if ((NULL == strs[0]) || (0 == strlen(strs[0])))
    {
        return FQSPI_INVAL_PARAM;
    }
    u8 len = strlen(strs[0]) + 1;
    memcpy(wr_buf, strs[0], len);

    printf("qspi write len: %d\n", len);

    ret = FQspiFlashErase(pctrl, FQSPI_FLASH_CMD_SE/*FQSPI_FLASH_CMD_4SE*/, flash_addr);
    if (FQSPI_SUCCESS != ret)
    {
        printf("failed to erase mem, test result 0x%x\r\n", ret);
        return ret;
    }

    /* write norflash data */
    ret = FQspiFlashPortWriteData(pctrl, FQSPI_FLASH_CMD_PP, flash_addr, wr_buf, len);
    if (FQSPI_SUCCESS != ret)
    {
        printf("failed to write mem, test result 0x%x\r\n", ret);
        return ret;
    }
    
    return ret;
}

u32 NorFlashPortRead(u32 offset, u8 len)
{
    FQspiCtrl *pctrl = &ctrl;

    if(len > DAT_LENGTH)
        return FQSPI_INVAL_PARAM;

    u8 buf[DAT_LENGTH] = {0};
    u32 ret = FQSPI_SUCCESS;

    printf("qspi cmd read data, len: %d\n", len);

    /* read id to flash_id */
    ret = FQspiFlashPortReadData(pctrl, FQSPI_FLASH_CMD_READ, offset, buf, len);
    if (FQSPI_SUCCESS != ret)
    {
        printf("failed, test result 0x%x\r\n", ret);
        return ret;
    }

    FtDumpHexByte(buf, len);

    return ret;
}


u32 NorFlashReadID(void)
{
    FQspiCtrl *pctrl = &ctrl;
    FQspiFlashId flash_id;
    u32 ret = FQSPI_SUCCESS;

    memset(&flash_id, 0, sizeof(flash_id));

    /* read id to flash_id */
    ret = FQspiFlashSpecialInstruction(pctrl, FQSPI_FLASH_CMD_RDID, (u8 *)&flash_id, sizeof(flash_id));
    if (FQSPI_SUCCESS != ret)
    {
        printf("failed, test result 0x%x\r\n", ret);
        return ret;
    }

    printf("flash_id manufacturer_id=%#x\r\n", flash_id.manufacturer_id);
    printf("flash_id device_id_msb  =%#x\r\n", flash_id.device_id_msb);
    printf("flash_id device_id_lsb  =%#x\r\n", flash_id.device_id_lsb);
    printf("flash_id id_cfi_length  =%#x\r\n", flash_id.id_cfi_length);
    printf("flash_id sector_size    =%#x\r\n", flash_id.sector_size);
    printf("flash_id family_id      =%#x\r\n", flash_id.family_id);
    return ret;
}

u32 NorFlashReadSfdp(u32 offset)
{
    FQspiCtrl *pctrl = &ctrl;
    u8 sfdp[16] = {0};
    u32 ret = FQSPI_SUCCESS;

    /* read id to flash_id */
    ret = FQspiFlashReadSfdp(pctrl, offset, sfdp, sizeof(sfdp));

    if (FQSPI_SUCCESS != ret)
    {
        printf("failed, test result 0x%x\r\n", ret);
        return ret;
    }

    for (int i = 0; i < 16; i++)
    {
        printf("sfdp[%d]=%#x\n", i, sfdp[i]);
    }

    return ret;
}

u32 NorFlashWrite(u32 flash_addr, char *strs[])
{
    FQspiCtrl *pctrl = &ctrl;
    FQspiConfig *pconfig = &ctrl.config;
    u32 ret = FQSPI_SUCCESS;
    u64 time_start, time_end;
    u8 wr_buf[DAT_LENGTH] = {0};
    
    if ((NULL == strs[0]) || (0 == strlen(strs[0])))
    {
        return FQSPI_INVAL_PARAM;
    }
    u8 len = strlen(strs[0]) + 1;
    memcpy(wr_buf, strs[0], len);

    time_start = GenericTimerRead();

    ret = FQspiFlashErase(pctrl, FQSPI_FLASH_CMD_SE/*FQSPI_FLASH_CMD_4SE*/, flash_addr);
    if (FQSPI_SUCCESS != ret)
    {
        printf("failed to erase mem, test result 0x%x\r\n", ret);
        return ret;
    }

    /* write norflash data */
    ret = FQspiFlashWriteData(pctrl, FQSPI_FLASH_CMD_PP, flash_addr, wr_buf, len);
    
    time_end = GenericTimerRead();

    if (FQSPI_SUCCESS != ret)
    {
        printf("failed to write mem, test result 0x%x\r\n", ret);
        return ret;
    }
    else
    {
        f_printk("time_start= %llx, time_end=%llx, dv=%llx, GenericTimerFrequecy()=%llx \r\n", \
        time_start, time_end, time_end-time_start, GenericTimerFrequecy());
        f_printk("write success, consumed time: %llx ms \r\n",
               (time_end - time_start) / (GenericTimerFrequecy() / NANO_TO_MICRO));
    }

    printf("write finished\r\n"); 
    return ret;
}

u32 NorFlashRead(u8 cmd, u32 flash_addr)
{
    FQspiCtrl *pctrl = &ctrl;
    u32 ret = FQSPI_SUCCESS;
    static u8 cmd_bak = 0;
    
    u64 time_start, time_end;

    time_start = GenericTimerRead();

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
    
    time_end = GenericTimerRead();

    if (read_len != DAT_LENGTH)
    {
        printf("failed to read mem, read len = %d\r\n", read_len);
        return ret;
    }
    else
    {
        f_printk("time_start= %llx, time_end=%llx, dv=%llx, GenericTimerFrequecy()=%llx \r\n", \
        time_start, time_end, time_end-time_start, GenericTimerFrequecy());
        f_printk("read success, consumed time: %llx ms \r\n",
               (time_end - time_start) / (GenericTimerFrequecy() / NANO_TO_MICRO));
    }

    printf("read finished\r\n");
    
    FtDumpHexByte(rd_buf, DAT_LENGTH);

    return ret;

}


u32 NorFlashReadRegister(u32 offset)
{
    FQspiCtrl *pctrl = &ctrl;
    u32 ret = FQSPI_SUCCESS;
    u8 sr_nv = 0;

    /* read any Register */
    printf("offset =  0x%x\r\n", offset);
    ret = FQspiFlashReadReg(pctrl, offset, &sr_nv, sizeof(sr_nv));
    
    if (FQSPI_SUCCESS != ret)
    {
        printf("failed to read mem, test result 0x%x\r\n", ret);
        return ret;
    }

    printf("sr : 0x%x\r\n", sr_nv);
    return ret;
}

void FQspiCsNumSetTest(u8 channel)
{
    FQspiChannelSet(&ctrl, channel);
}

void FQspiCsFuncGet(u8 cs_num)
{
#if defined(CONFIG_TARGET_E2000Q)
    if(cs_num == 0)
        printf("get pin qspi cs0 func as %d\r\n", FPinGetFunc(FIOPAD_AR55));
    if(cs_num == 1)
        printf("get pin qspi cs1 func as %d\r\n", FPinGetFunc(FIOPAD_AR49));
#endif
}

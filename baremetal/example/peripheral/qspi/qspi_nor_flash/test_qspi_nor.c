/*
 * Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-07-22 17:31:45
 * @LastEditTime: 2021-08-11 09:00:03
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#include <string.h>
#include <stdio.h>
#include "kernel.h"
#include "ft_debug.h"
#include "generic_timer.h"
#include "parameters.h"
#include "fqspi_norflash.h"
#include "fsleep.h"

#define WRITE_READ_TEST_ADDR  0x500000

static FQspiCtrl ctrl;

void NorFlashTestInit(FQspiCtrl *pctrl)
{
    u32 id = QSPI_INSTANCE;
    u32 ret = FQSPI_SUCCESS;

    FQspiDeInitialize(pctrl);
    printf("start test\r\n");
    FQspiConfig pconfig = *FQspiLookupConfig(id);

    printf("line=%d, base_addr=%#x\n", __LINE__, pconfig.base_addr);

    /* norflash init, include reset and read flash_size */
    ret = FQspiCfgInitialize(pctrl, &pconfig);
    if (FQSPI_SUCCESS != ret)
    {
        FQSPI_ERROR("qspi init failed");
    } 
    else
    {
        FQSPI_INFO("qspi init successed");
    }

}

void NorFlashReadIDTest(void)
{
    FQspiCtrl *pctrl = &ctrl;
    u8 flash_id[6] = {0};
    u32 ret = FQSPI_SUCCESS;

    /* nor flash config init */
    NorFlashTestInit(pctrl);

    /* read id to flash_id */
    ret = FQspiReadReg(pctrl, FQSPI_FLASH_CMD_RDID, flash_id, sizeof(flash_id));

    if (FQSPI_SUCCESS != ret)
    {
        printf("failed, test result 0x%x\r\n", ret);
    }

    printf("Manufacturer ID: 0x%x\r\n", flash_id[0]);
    if ((0x02 == flash_id[1]) && (0x19 == flash_id[2]))
    {
        printf("Capcity: 256Mb\r\n");
    }
    else if ((0x20 == flash_id[1]) && (0x18 == flash_id[2]))
    {
        printf("Capcity: 128Mb\r\n");
    }
    else
    {
        printf("Capcity: Unkonwn\r\n");
    }

    if (0x00 == flash_id[4])
    {
        printf("Sector: 256KB\r\n");
    }
    else if (0x01 == flash_id[4])
    {
        printf("Sector: 64KB\r\n");
    }
    else
    {
        printf("Sector: Unkonwn\r\n");
    }

    printf("Family Id: 0x%x\r\n", flash_id[5]);     
}

#define DAT_LENGTH  (256)
static u8 rd_buf[DAT_LENGTH];
static u8 wr_buf[DAT_LENGTH];

void NorFlashWriteTest(boolean aligned)
{
    FQspiCtrl *pctrl = &ctrl;
    FQspiConfig *pconfig = &ctrl.config;
    u32 ret = FQSPI_SUCCESS;
    u32 flash_addr = aligned ? (WRITE_READ_TEST_ADDR): (WRITE_READ_TEST_ADDR+2);
    u64 time_start, time_end;

    for(u16 i = 0; i < DAT_LENGTH; i++)
        wr_buf[i] = i;

    time_start = GenericTimerRead();

    FQspiNorFlashErase(pctrl, /*FQSPI_FLASH_CMD_SE*/FQSPI_FLASH_CMD_4SE, flash_addr);

    /* write norflash data */
    ret = FQspiNorFlashWrite(pctrl, FQSPI_FLASH_CMD_PP, flash_addr, wr_buf, DAT_LENGTH);
    
    time_end = GenericTimerRead();

    if (FQSPI_SUCCESS != ret)
    {
        printf("failed to write mem, test result 0x%x\r\n", ret);
        return;
    }
    else
    {
        printf("time_start= %lld, time_end=%lld, dv=%lld, GenericTimerFrequecy()=%lld \r\n", \
        time_start, time_end, time_end-time_start, GenericTimerFrequecy());
        printf("write success, consumed time: %lld ms \r\n",
               (time_end - time_start) / (GenericTimerFrequecy() / NANO_TO_MICRO));
    }

    printf("write finished\r\n"); 
}

void NorFlashReadMemTest(boolean aligned)
{
    FQspiCtrl *pctrl = &ctrl;
    u32 ret = FQSPI_SUCCESS;
    u32 flash_addr = aligned ? (WRITE_READ_TEST_ADDR): (WRITE_READ_TEST_ADDR+2);
    u64 time_start, time_end;

    /* nor flash config init */
    NorFlashTestInit(pctrl);

    NorFlashWriteTest(FALSE);

    time_start = GenericTimerRead();

    /* read norflash data */
    ret = FQspiNorFlashRead(pctrl, /*FQSPI_FLASH_CMD_READ*/FQSPI_FLASH_CMD_4QIOR, flash_addr, rd_buf, DAT_LENGTH);
    printf("rd_buf[0] =  0x%x\r\n", rd_buf[0]);
    time_end = GenericTimerRead();

    if (FQSPI_SUCCESS != ret)
    {
        printf("failed to read mem, test result 0x%x\r\n", ret);
        return;
    }
    else
    {
        printf("time_start= %lld, time_end=%lld, dv=%lld, GenericTimerFrequecy()=%lld \r\n", \
        time_start, time_end, time_end-time_start, GenericTimerFrequecy());
        printf("read success, consumed time: %lld ms \r\n",
               (time_end - time_start) / (GenericTimerFrequecy() / NANO_TO_MICRO));
    }

    printf("read finished\r\n");
    
    FtDumpHexByte(rd_buf, DAT_LENGTH);

}


#define SR1NV_WIP_D       BIT(0)
#define SR1NV_WEL_D       BIT(1)
#define SR1NV_BP_NV       GENMASK(4, 2) 
#define SR1NV_E_ERR_D     BIT(5) 
#define SR1NV_P_ERR_D     BIT(6)
#define SR1NV_SRWD_NV     BIT(7)
void NorFlashReadSrTest(void)
{
    FQspiCtrl *pctrl = &ctrl;
    u32 ret = FQSPI_SUCCESS;
    u8 sr1_nv = 0;

    /* nor flash config init */
    NorFlashTestInit(pctrl);

    /* read Status Register 1 data to sr1_nv */
    ret = FQspiReadReg(pctrl, FQSPI_FLASH_CMD_RDSR1, &sr1_nv, sizeof(sr1_nv));
    if (FQSPI_SUCCESS != ret)
    {
        printf("failed to read mem, test result 0x%x\r\n", ret);
        return;
    }

    printf("sr1 : 0x%x, wip: %d, blk protection: %x\r\n", 
                    sr1_nv,
                    (SR1NV_WIP_D & sr1_nv) ? 1 : 0,
                    (SR1NV_BP_NV & sr1_nv));

    /*  nor flash write disable  */
    ret = FQspiDisableWrite(pctrl);

    /* read Status Register 1 data to sr1_nv */
    ret |= FQspiReadReg(pctrl, FQSPI_FLASH_CMD_RDSR1, &sr1_nv, sizeof(sr1_nv));
    if (FQSPI_SUCCESS != ret)
    {
        printf("failed to read mem, test result 0x%x\r\n", ret);
        return;
    }

    printf("after disable write, sr1 : 0x%x, wip: %d, blk protection: %x\r\n", 
                    sr1_nv,
                    (SR1NV_WIP_D & sr1_nv) ? 1 : 0,
                    (SR1NV_BP_NV & sr1_nv));
}

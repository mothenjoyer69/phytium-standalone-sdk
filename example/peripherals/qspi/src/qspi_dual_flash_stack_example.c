/*
 * Copyright (C) 2022, Phytium Technology Co., Ltd.   All Rights Reserved.
 *
 * Licensed under the BSD 3-Clause License (the "License"); you may not use
 * this file except in compliance with the License. You may obtain a copy of
 * the License at
 *
 *     https://opensource.org/licenses/BSD-3-Clause
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 *
 * FilePath: qspi_dual_flash_stack_example.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:46:03
 * Description:  This file is for qspi dual flash stack example function implmentation
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhangyan   2023/3/8   first release
 */

/***************************** Include Files *********************************/
#include <stdio.h>
#include <string.h>
#include "fkernel.h"
#include "ftypes.h"

#include "fparameters.h"
#include "fqspi_flash.h"
#include "fqspi.h"
#include "qspi_common.h"
#include "sdkconfig.h"
#include "fio_mux.h"

#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#include "qspi_dual_flash_stack_example.h"

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/
static FQspiCtrl qspi_ctrl;
/***************** Macros (Inline Functions) Definitions *********************/
#if defined(CONFIG_D2000_TEST_BOARD)
#define QSPI_FLASH_TEST_WR_CMD FQSPI_FLASH_CMD_PP
#define QSPI_FLASH_TEST_RD_CMD FQSPI_FLASH_CMD_QIOR
#else
#define QSPI_FLASH_TEST_WR_CMD FQSPI_FLASH_CMD_PP
#define QSPI_FLASH_TEST_RD_CMD FQSPI_FLASH_CMD_READ
#endif
/************************** Function Prototypes ******************************/

/************************** Function *****************************************/
static FError FQspiFlashWriteThenRead(FQspiCtrl *pctrl, u8 channel, u32 chip_addr, u8 write_command, u8 read_command, u8 *write_buf, u8 len)
{
    u32 ret = FQSPI_SUCCESS;
    u8 read_buf[len];
    size_t read_len;

    FQspiChannelSet(pctrl, channel);
    /* erase norflash */
    ret = FQspiFlashErase(pctrl, FQSPI_FLASH_CMD_SE, chip_addr);
    if (FQSPI_SUCCESS != ret)
    {
        FQSPI_ERROR("Failed to erase CSN%d mem, test result 0x%x.\r\n", channel, ret);
        return FQSPI_NOT_READY;
    }

    /* write flash data config */
    ret = FQspiFlashWriteDataConfig(&qspi_ctrl, write_command);
    if (FQSPI_SUCCESS != ret)
    {
        FQSPI_ERROR("Failed to config write, test result 0x%x.\r\n", ret);
        return FQSPI_NOT_READY;
    }
    /* write norflash data */
    ret = FQspiFlashWriteData(pctrl, chip_addr, write_buf, len);
    if (FQSPI_SUCCESS != ret)
    {
        FQSPI_ERROR("Failed to write CSN%d mem, test result 0x%x.\r\n", channel, ret);
        return FQSPI_NOT_READY;
    }
    else
    {
        printf("Write success!\r\n");
    }
    /*Read norflash data*/
    ret = FQspiFlashReadDataConfig(pctrl, read_command);
    if (FQSPI_SUCCESS != ret)
    {
        FQSPI_ERROR("Failed to config read CSN%d, test result 0x%x.\r\n", channel, ret);
        return FQSPI_NOT_READY;
    }
    read_len = FQspiFlashReadData(pctrl,chip_addr, read_buf, len);
    if (read_len != sizeof(read_buf))
    {
        FQSPI_ERROR("Failed to read CSN%d mem, read len = %d.\r\n", channel, read_len);
        return FQSPI_NOT_READY;
    }
    /*Check if read_buf and write_buf are equal */
    for (u32 i = 0; i < len; i++)
    {
        if (read_buf[i] != write_buf[i])
        {
            return FQSPI_INVAL_PARAM;
        }
    }  
    printf("Read CSN%d norflash successfully!\r\n", channel);
    /*print the read content*/
    FtDumpHexByte(read_buf, len);

    return ret;
}

/* function of qspi flash qspi dual flash stack example */
int FQspiDualFlashStackExample()
{
    u32 qspi_id = FQSPI0_ID;
    u32 ret = FQSPI_SUCCESS;
    u32 rw_start_addr;
    u8 write_buf[DAT_LENGTH] = {0};

#if defined(CONFIG_E2000D_DEMO_BOARD) || defined(CONFIG_E2000Q_DEMO_BOARD) || defined(CONFIG_PD2308_DEMO_BOARD) || defined(CONFIG_PD2408_TEST_A_BOARD) || defined(CONFIG_PD2408_TEST_B_BOARD)
    /*init iomux*/
    FIOMuxInit();
    FIOPadSetQspiMux(FQSPI0_ID, FQSPI_CS_0);
    FIOPadSetQspiMux(FQSPI0_ID, FQSPI_CS_1);
#endif
    
    FQspiConfig pconfig = *FQspiLookupConfig(qspi_id);
    /* norflash init, include reset and read flash_size */
    ret = FQspiCfgInitialize(&qspi_ctrl, &pconfig);
    if (FQSPI_SUCCESS != ret)
    {
        FQSPI_ERROR("Qspi init failed !\r\n");
        goto exit;
    }
    else
    {
        FQSPI_DEBUG("Qspi init successed !\r\n");
    }

    /* detect connected flash infomation */
    ret = FQspiFlashDetect(&qspi_ctrl);
    if (FQSPI_SUCCESS != ret)
    {
        FQSPI_ERROR("Qspi flash detect failed !\r\n");
        goto exit;
    }
    else
    {
        FQSPI_DEBUG("Qspi flash detect successed !\r\n");
    }

    char *cs0_write_content= "CSN0 write content successfully";
    char *cs1_write_content= "CSN1 write content successfully";
   
    /*set the flash rw addr*/
    rw_start_addr = qspi_ctrl.flash_size[FQSPI_CS_0] - FLASH_WR_OFFSET;

    /*set the CSN0 write buffer content*/
    u8 len = strlen(cs0_write_content) + 1;
    memcpy(&write_buf, cs0_write_content, len);
    /*Use CSN0 for reading and writing*/
    ret = FQspiFlashWriteThenRead(&qspi_ctrl, FQSPI_CS_0, rw_start_addr,QSPI_FLASH_TEST_WR_CMD, QSPI_FLASH_TEST_RD_CMD, write_buf, len);
    if (FQSPI_SUCCESS != ret)
    {
        FQSPI_ERROR("Qspi flash write then read CSN%d failed !\r\n", FQSPI_CS_0);
        goto exit;
    }
    
    rw_start_addr = qspi_ctrl.flash_size[FQSPI_CS_1] - FLASH_WR_OFFSET;
    /*set the CSN1 write buffer content*/
    len = strlen(cs1_write_content) + 1;
    memcpy(&write_buf, cs1_write_content, len);
    /*Use CSN1 for reading and writing*/
    ret = FQspiFlashWriteThenRead(&qspi_ctrl, FQSPI_CS_1, rw_start_addr,QSPI_FLASH_TEST_WR_CMD, QSPI_FLASH_TEST_RD_CMD, write_buf, len);
    if (FQSPI_SUCCESS != ret)
    {
        FQSPI_ERROR("Qspi flash write then read CSN%d failed !\r\n", FQSPI_CS_1);
        goto exit;
    }

exit:
    /*qspi deinit */
    FQspiDeInitialize(&qspi_ctrl);
#if defined(CONFIG_E2000D_DEMO_BOARD) || defined(CONFIG_E2000Q_DEMO_BOARD) || defined(CONFIG_PD2308_DEMO_BOARD) || defined(CONFIG_PD2408_TEST_A_BOARD) || defined(CONFIG_PD2408_TEST_B_BOARD)
    FIOMuxDeInit(); /*deinit iomux */
#endif
    /* print message on example run result */
    if (ret == FT_SUCCESS)
    {
        printf("%s@%d: qspi dual flash stack example [success].\r\n", __func__, __LINE__);;
    }
    else
    {
        printf("%s@%d: qspi dual flash stack example [failure], ret = %d \r\n", __func__, __LINE__, ret);
    }

    return ret;
}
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
 * FilePath: qspi_flash_polled_example.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:46:03
 * Description:  This file is for qspi flash polled example function implmentation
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

#include "qspi_flash_polled_example.h"

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/
static FQspiCtrl qspi_ctrl;
/***************** Macros (Inline Functions) Definitions *********************/
#define QSPI_POLLED_TEST_DIV 64


#if defined(CONFIG_D2000_TEST_BOARD)
#define QSPI_FLASH_POLLED_WR_CMD FQSPI_FLASH_CMD_PP
#define QSPI_FLASH_POLLED_NORMAL_RD_CMD FQSPI_FLASH_CMD_FAST_READ
#define QSPI_FLASH_POLLED_DUAL_RD_CMD FQSPI_FLASH_CMD_DUAL_READ
#define QSPI_FLASH_POLLED_QUAD_RD_CMD FQSPI_FLASH_CMD_QIOR
#else
#define QSPI_FLASH_POLLED_WR_CMD FQSPI_FLASH_CMD_PP
#define QSPI_FLASH_POLLED_NORMAL_RD_CMD FQSPI_FLASH_CMD_READ
#define QSPI_FLASH_POLLED_DUAL_RD_CMD FQSPI_FLASH_CMD_DOR
#define QSPI_FLASH_POLLED_QUAD_RD_CMD FQSPI_FLASH_CMD_QOR
#endif

/************************** Function Prototypes ******************************/

/************************** Function *****************************************/
/* function of qspi flash polled example */
int FQspiFlashPolledExample()
{
    u32 qspi_id = FQSPI0_ID;
    u32 ret = FQSPI_SUCCESS;
    u32 rw_start_addr;
    u8 read_buf[DAT_LENGTH];
    u8 write_buf[DAT_LENGTH] = {0};
    size_t read_len;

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

    /* set to channel CSN0 */
    FQspiChannelSet(&qspi_ctrl, FQSPI_CS_0);

    FQspiCycleSet(&qspi_ctrl, QSPI_POLLED_TEST_DIV, TRUE);

    /*set the write buffer content*/
    char *write_content = "qspi flash polled example test";
    u8 len = strlen(write_content) + 1;
    memcpy(&write_buf, write_content, len);

    /*set the flash rw addr*/
    rw_start_addr = qspi_ctrl.flash_size[FQSPI_CS_0] - FLASH_WR_OFFSET;
    /* erase norflash */
    ret = FQspiFlashErase(&qspi_ctrl, FQSPI_FLASH_CMD_SE, rw_start_addr);
    if (FQSPI_SUCCESS != ret)
    {
        FQSPI_ERROR("Failed to erase mem, test result 0x%x.\r\n", ret);
        goto exit;
    }
    /* write flash data config */
    ret = FQspiFlashWriteDataConfig(&qspi_ctrl, QSPI_FLASH_POLLED_WR_CMD);

    if (FQSPI_SUCCESS != ret)
    {
        FQSPI_ERROR("Failed to config write, test result 0x%x.\r\n", ret);
        goto exit;
    }
    /* write norflash data */
    ret = FQspiFlashWriteData(&qspi_ctrl, rw_start_addr, write_buf, sizeof(write_buf));
    if (FQSPI_SUCCESS != ret)
    {
        FQSPI_ERROR("Failed to write mem, test result 0x%x.\r\n", ret);
        goto exit;
    }
    else
    {
        printf("Write success!\r\n");
    }

    /*Read norflash through 1-1-1 normal reading data*/
    ret = FQspiFlashReadDataConfig(&qspi_ctrl, QSPI_FLASH_POLLED_NORMAL_RD_CMD);
    if (FQSPI_SUCCESS != ret)
    {
        FQSPI_ERROR("Failed to config read, test result 0x%x.\r\n", ret);
        goto exit;
    }
    read_len = FQspiFlashReadData(&qspi_ctrl, rw_start_addr, read_buf, DAT_LENGTH);
    if (read_len != sizeof(read_buf))
    {
        FQSPI_ERROR("Failed to read mem, read len = %d.\r\n", read_len);
        ret = FQSPI_INVAL_PARAM;
        goto exit;
    }
    else
    {
        printf("Read norflash through %xh instructs (normal read) successfully!\r\n", QSPI_FLASH_POLLED_NORMAL_RD_CMD);
    }
    for (u8 i = 0; i < sizeof(read_buf); i++)
    {
        if (read_buf[i] != write_buf[i])
        {
            FQSPI_ERROR("The normal read and write data is inconsistent.\r\n");
            ret = FQSPI_INVAL_PARAM;
            goto exit;
        }
    }

    /*Read norflash through 1-1-2 dual output fast read reading data*/
    ret = FQspiFlashReadDataConfig(&qspi_ctrl, QSPI_FLASH_POLLED_DUAL_RD_CMD);
    if (FQSPI_SUCCESS != ret)
    {
        FQSPI_ERROR("Failed to config read, test result 0x%x.\r\n", ret);
        goto exit;
    }
    read_len = FQspiFlashReadData(&qspi_ctrl,rw_start_addr, read_buf, DAT_LENGTH);
    if (read_len != sizeof(read_buf))
    {
        FQSPI_ERROR("Failed to read mem, read len = %d.\r\n", read_len);
        goto exit;
    }
    else
    {
        printf("Read norflash through %xh instructs (dual output fast read) successfully!\r\n", QSPI_FLASH_POLLED_DUAL_RD_CMD);
    }
    for (u8 i = 0; i < sizeof(read_buf); i++)
    {
        if (read_buf[i] != write_buf[i])
        {
            FQSPI_ERROR("The dual read and write data is inconsistent.\r\n");
            ret = FQSPI_INVAL_PARAM;
            goto exit;
        }
    }

    /*Read norflash through 1-1-4 quad output fast read reading data*/
    ret = FQspiFlashReadDataConfig(&qspi_ctrl, QSPI_FLASH_POLLED_QUAD_RD_CMD);
    if (FQSPI_SUCCESS != ret)
    {
        FQSPI_ERROR("Failed to config read, test result 0x%x.\r\n", ret);
        goto exit;
    }
    read_len = FQspiFlashReadData(&qspi_ctrl,rw_start_addr, read_buf, DAT_LENGTH);
    if (read_len != sizeof(read_buf))
    {
        FQSPI_ERROR("Failed to read mem, read len = %d.\r\n", read_len);
        goto exit;
    }
    else
    {
        printf("Read norflash through %xh instructs (quad output fast read) successfully!\r\n", QSPI_FLASH_POLLED_QUAD_RD_CMD);
    }
    for (u8 i = 0; i < sizeof(read_buf); i++)
    {
        if (read_buf[i] != write_buf[i])
        {
            FQSPI_ERROR("The quad read and write data is inconsistent.\r\n");
            ret = FQSPI_INVAL_PARAM;
            goto exit;
        }
    }

exit:
    /*print the read content*/
    FtDumpHexByte(read_buf, DAT_LENGTH);
    /*qspi deinit */
    FQspiDeInitialize(&qspi_ctrl);
#if defined(CONFIG_E2000D_DEMO_BOARD) || defined(CONFIG_E2000Q_DEMO_BOARD) || defined(CONFIG_PD2308_DEMO_BOARD) || defined(CONFIG_PD2408_TEST_A_BOARD) || defined(CONFIG_PD2408_TEST_B_BOARD)
    FIOMuxDeInit(); /*deinit iomux */
#endif
    /* print message on example run result */
    if (ret == FT_SUCCESS)
    {
        printf("%s@%d: qspi flash polled example [success].\r\n", __func__, __LINE__);
    }
    else
    {
        printf("%s@%d: qspi flash polled example [failure], ret = %d \r\n", __func__, __LINE__, ret);
    }

    return ret;
}
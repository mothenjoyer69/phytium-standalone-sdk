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
 * FilePath: qspi_flash_indirect_example.c
 * Date: 2023-11-13 14:53:42
 * LastEditTime: 2023-11-13 17:46:03
 * Description:  This file is an example function implementation for the indirect mode of qspi flash

 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   huangjin   2023/11/13   first release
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

#include "qspi_flash_indirect_example.h"

#define WR_LENGTH 4
/************************** Constant Definitions *****************************/
const u8 text_buffer[]={"qspi flash indirect example test!!!"};
/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/
static FQspiCtrl qspi_ctrl;
/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/************************** Function *****************************************/
/* function of qspi flash indirect example */
int FQspiFlashIndirectExample()
{
    u32 qspi_id = FQSPI0_ID;
    u32 ret = FQSPI_SUCCESS;
    u32 rw_start_addr;
    u32 write_addr;
    u8 read_buf[DAT_LENGTH] = {0};
    u32 array_index = 0;
    u8 read_index = 0;
    int i = 0;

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
    /*set the flash rw addr*/
    rw_start_addr = qspi_ctrl.flash_size[FQSPI_CS_0] - FLASH_WR_OFFSET;
    write_addr = rw_start_addr;
    /* erase norflash */
    ret = FQspiFlashErase(&qspi_ctrl, FQSPI_FLASH_CMD_SE, rw_start_addr);
    if (FQSPI_SUCCESS != ret)
    {
        FQSPI_ERROR("Failed to erase mem, test result 0x%x.\r\n", ret);
        goto exit;
    }

    /* Write norflash data */
    while (array_index < sizeof(text_buffer))
    {
        u8 data_to_write[WR_LENGTH] = {0};
        for (i = 0; i < WR_LENGTH; i++)
        {
            if (array_index < sizeof(text_buffer))
            {
                data_to_write[i] = text_buffer[array_index];
                array_index++;
            }
            else
            {
                break;
            }
        }
        ret = FQspiFlashPortWriteData(&qspi_ctrl, FQSPI_FLASH_CMD_PP, write_addr, (u8 *)(data_to_write), WR_LENGTH);
        write_addr += WR_LENGTH;
    }
    if (FQSPI_SUCCESS != ret)
    {
        FQSPI_ERROR("Failed to write mem, test result 0x%x.\r\n", ret);
        goto exit;
    }
    else
    {
        printf("FQspiFlashPortWriteData success!\r\n");
    }

    /* Read norflash through 1-1-1 normal reading data */
    while ( read_index < sizeof(text_buffer) )
    {
        ret = FQspiFlashPortReadData(&qspi_ctrl, FQSPI_FLASH_CMD_READ, rw_start_addr + read_index, read_buf + read_index, WR_LENGTH);
        read_index += WR_LENGTH;
    }
    if (FQSPI_SUCCESS != ret)
    {
        FQSPI_ERROR("Failed to read mem, read len = %d.\r\n", DAT_LENGTH);
        goto exit;
    }
    else
    {
        printf("Read norflash through 0x03 instructs (normal read) successfully!\r\n");
    }
    FtDumpHexByte(read_buf, DAT_LENGTH);
    for (u8 i = 0; i < sizeof(text_buffer); i++)
    {
        if (read_buf[i] != text_buffer[i])
        {
            FQSPI_ERROR("The read and write data is inconsistent.\r\n");
            ret = FQSPI_INVAL_PARAM;
            goto exit;
        }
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
        printf("%s@%d: qspi flash indirect example [success].\r\n", __func__, __LINE__);
    }
    else
    {
        printf("%s@%d: qspi flash indirect example [failure], ret = %d \r\n", __func__, __LINE__, ret);
    }

    return ret;
}
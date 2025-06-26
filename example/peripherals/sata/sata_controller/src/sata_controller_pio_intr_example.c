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
 * FilePath: sata_controller_pio_intr_example.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:46:03
 * Description:  This file is for sata controller pio intr example functions
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 *  * 1.0   zhangyan   2023/8/24   first release
 */

/***************************** Include Files *********************************/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "fparameters.h"
#include "fsata.h"
#include "fsata_hw.h"
#include "ftypes.h"
#include "finterrupt.h"

#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#include "sata_controller_common.h"
#include "sata_controller_pio_intr_example.h"

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/
/*test default data*/
static u8 ahci_host = FSATA_CONTROLLER_TEST_AHCI_HOST;
static u32 start_blk = FSATA_CONTROLLER_TEST_BLOCK;
static u16 blk_num = FSATA_CONTROLLER_TEST_BLOCK_NUM;
/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/************************** Function *****************************************/
/* function of sata controller pio intr example */

int FSataControllerPioIntrExample()
{
    FError ret = FT_SUCCESS;

    /*init sata controller*/
    ret = FSataControllerInit(ahci_host);
    if (ret != FT_SUCCESS)
    {
        FSATA_ERROR("Sata init failed, please check if the sata is successfully connected\r\n");
        goto exit;
    }
    /*init sata controller intr*/ 
    FSataControllerIrqInit(ahci_host);
    
    printf("Test sata read and write in host %d block %d\n", ahci_host, start_blk);

    /*write data*/
    u8 write_buf[FSATA_BLOCK_SIZE] = "Sata Controller Pio Intr Test Example Write Successfully!!!";
    ret = FSataControllerReadWrite(ahci_host, start_blk, blk_num, write_buf, SATA_PIO_WRITE_MODE);
    if (ret != FT_SUCCESS)
    {
        FSATA_ERROR("Sata controller pio write failed !!! \r\n");
        goto exit;
    }

    /*read data*/
    u8 read_buf[FSATA_BLOCK_SIZE];
    ret = FSataControllerReadWrite(ahci_host, start_blk, blk_num, read_buf, SATA_PIO_READ_MODE);
    if (ret != FT_SUCCESS)
    {
        FSATA_ERROR("Sata controller pio read failed !!! \r\n");
        goto exit;
    }
    for (u32 i = 0; i < FSATA_BLOCK_SIZE; i++)
    {
        if (read_buf[i] != write_buf[i])
        {
            FSATA_ERROR("\nReading data does not equal the data already written\r\n");
            ret = FSATA_ERR_INVALID_PARAMETER;
            goto exit;
        }
    }  
    /*printf the read_buf*/
    FtDumpHexByte(read_buf, FSATA_BLOCK_SIZE * blk_num);
    
exit:
    /*deinit sata controller interrupt*/
    FSataControllerIrqDeInit(ahci_host);
    /*deinit sata controller*/
    FSataControllerDeinit(ahci_host);
    /* print message on example run result */
    if (ret == FT_SUCCESS)
    {
        printf("%s@%d: Sata controller pio intr example [success].\r\n", __func__, __LINE__);
    }
    else
    {
        printf("%s@%d: Sata controller pio intr example [failure], ret = %d \r\n", __func__, __LINE__, ret);
    }

    return ret;
}
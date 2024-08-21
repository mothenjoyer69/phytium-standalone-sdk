/*
 * Copyright : (C) 2023 Phytium Information Technology, Inc.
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
 * FilePath: sata_pcie_pio_intr_example.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:46:03
 * Description:  This file is for sata pcie pio intr example function implmentation
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhangyan   2023/8/24   first release
 */

/***************************** Include Files *********************************/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "fpcie_ecam.h"
#include "fsata.h"
#include "ftypes.h"
#include "finterrupt.h"

#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif
#include "sata_pcie_common.h"
#include "sata_pcie_pio_intr_example.h"
/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/
/*test default data*/
static u8 ahci_host = FSATA_PCIE_TEST_AHCI_HOST;
static u32 start_blk = FSATA_PCIE_TEST_BLOCK;
static u16 blk_num = FSATA_PCIE_TEST_BLOCK_NUM;
static u8 write_buf[FSATA_BLOCK_SIZE] =  "Sata Pcie Pio msi Test Write Successfully!!!";
static char read_buf[FSATA_BLOCK_SIZE];
/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/************************** Function *****************************************/

/* function of sata pcie pio example */
int FSataPciePioMsiExample(void)
{
    FError ret = FT_SUCCESS;

    /*init sata and pcie*/
    ret = FSataPcieMsiInit(ahci_host);
    if (ret != FT_SUCCESS)
    {
        FSATA_ERROR("Sata init failed, please check if the sata is successfully connected\r\n");
        goto exit;
    }
    /*init sata pcie intr*/ 
    FSataPcieIrqInit(ahci_host);

    printf("Test sata read and write in host %d block %d\n", ahci_host, start_blk);

    /*write data*/
    ret = FSataPcieReadWrite(ahci_host, start_blk, blk_num, write_buf, SATA_PIO_WRITE_MODE);
    if (ret != FT_SUCCESS)
    {
        FSATA_ERROR("Sata pcie pio write failed !!! \r\n");
        goto exit;
    }
    
    /*read data*/
    memset(read_buf, 0, FSATA_BLOCK_SIZE);
    ret = FSataPcieReadWrite(ahci_host, start_blk, blk_num, (u8 *)read_buf, SATA_PIO_READ_MODE);
    if (ret != FT_SUCCESS)
    {
        FSATA_ERROR("Sata pcie pio read failed !!! \r\n");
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
    FtDumpHexByte((const u8 *)read_buf, FSATA_BLOCK_SIZE * blk_num);
    /*deinit sata pcie interrupt*/
    FSataPcieIrqDeInit(ahci_host);
    /*deinir sata and pcie*/
    FSataPcieMsiDeinit(ahci_host);

exit:
    /* print message on example run result */
    if (ret == FT_SUCCESS)
    {
        printf("%s@%d: Sata pcie pio msi example [success].\r\n", __func__, __LINE__);
    }
    else
    {
        printf("%s@%d: Sata pcie pio msi example [failure], ret = %d \r\n", __func__, __LINE__, ret);
    }

    return ret;
}
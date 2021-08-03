/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-07-26 11:17:08
 * @LastEditTime: 2021-07-26 11:26:52
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#include "parameters.h"
#include "qspi.h"

QSpiConfig QSpiConfigTbl[QSPI_NUM] = {
    {
     .instanceId = QSPI_INSTANCE,
     .baseAddr = QSPI_BASEADDR,
     .memStart = QSPI_MEM_START_ADDR,
     .transMode = QSPI_TRANSFER_1_1_1,
     .capacity = QSPI_FLASH_CAP_32MB,
     .addrMode = QSPI_ADDR_SEL_3,  
     .clkDiv = QSPI_SCK_DIV_128,
     .devNum = 1,
     .channel = 0,
     .bitWidth = 8,       
    }
};
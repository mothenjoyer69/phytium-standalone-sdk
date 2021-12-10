/*
 * Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-07-26 11:17:08
 * @LastEditTime: 2021-11-12 11:26:52
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.1    wangxiaodong  2021.11.12  re-construct
 */
#include "parameters.h"
#include "fqspi_norflash.h"

FQspiConfig FQspiConfigTbl[QSPI_NUM] = {
    {
     .instance_id = QSPI_INSTANCE,
     .base_addr = QSPI_BASEADDR,
     .mem_start = QSPI_MEM_START_ADDR,
     .trans_protocol = FQSPI_TRANSFER_1_1_1,
     .capacity = FQSPI_FLASH_CAP_32MB,
     .addr_mode = FQSPI_ADDR_SEL_3,  
     .clk_div = FQSPI_SCK_DIV_128,
     .dev_num = 0,
     .channel = 0,
     .bit_width = 8,
     .flash_state = FQSPI_READ_STATE_READ,       
    }
};
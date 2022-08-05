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
 * FilePath: fqspi_g.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 09:00:41
 * Description:  
 * This file is for 
 * 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.1   wangxiaodong  2021.11.12  re-construct
 * 1.2   wangxiaodong  2022.3.27   re-construct
 */

#include "parameters.h"
#include "fqspi.h"
#include "sdkconfig.h"

FQspiConfig FQspiConfigTbl[FQSPI_INSTANCE_NUM] = {
    {
     .instance_id = FQSPI_INSTANCE_0,
     .base_addr = FQSPI_BASEADDR,
     .mem_start = FQSPI_MEM_START_ADDR,

     #if defined(CONFIG_USE_S25FS256) || defined(CONFIG_USE_GD25Q256)
     .capacity = FQSPI_FLASH_CAP_32MB,/* S25FS or GD25Q256 */
     #elif defined(CONFIG_USE_GD25Q128)
     .capacity = FQSPI_FLASH_CAP_16MB,/* GD25Q128 */
     #elif defined(CONFIG_USE_GD25Q64)
     .capacity = FQSPI_FLASH_CAP_8MB,/* GD25Q64 */
     #elif defined(CONFIG_USE_GD25Q32)
     .capacity = FQSPI_FLASH_CAP_4MB,/* GD25Q32 */
     #endif
     
     .dev_num = 0,
     .channel = 0,
    }
};
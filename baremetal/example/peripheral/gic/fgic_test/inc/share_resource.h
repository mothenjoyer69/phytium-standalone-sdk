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
 * FilePath: share_resource.h
 * Date: 2022-04-07 08:09:05
 * LastEditTime: 2022-04-07 08:09:05
 * Description:  This file is for gic shared resource definition.
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   huanghe  2022/4/7   init commit
 */

#ifndef SHARE_RESOURCE_H
#define SHARE_RESOURCE_H

#include "fparameters.h"
#include "sdkconfig.h"


#define SHARE_BUFFER_BASE           CONFIG_SHARE_BUFFER_BASE
#define SHARE_BUFFER_FLG_OFFSET     0
#define SHARE_BUFFER_DATA_OFFSET    0x10
#define SHARE_BUFFER_DATA_BYTE_LENGTH 0xff

/* SHARE_BUFFER_FLG_OFFSET */
#define SHARE_BUFFER_FLG_FROM_SLAVE 0x2
#define SHARE_BUFFER_FLG_FROM_MASTER 0x1

#ifdef CONFIG_SLAVE_CORE_ID
    #define SLAVE_CORE_ID   CONFIG_SLAVE_CORE_ID
#endif

#ifdef CONFIG_MASTER_CORE_ID
    #define MASTER_CORE_ID   CONFIG_MASTER_CORE_ID
#endif

#define SLAVE_ELF_ADDRESS CONFIG_SLAVE_ELF_ADDRESS


#define FGIC_SPI_UART_INDEX FUART0_ID
#define FGIC_SPI_UART_BASE FUART0_BASE_ADDR
#define FGIC_SPI_UART_INSTANCE_ADDRESS CONFIG_FGIC_SPI_UART_INSTANCE_ADDRESS
#define FGIC_SPI_UART_IRQ_VECTOR FUART0_IRQ_NUM

/* SGI test */
#define FGIC_OTHER_SGI_VECT 0


#endif


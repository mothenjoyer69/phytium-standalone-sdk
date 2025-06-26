/*
 * Copyright (C) 2023, Phytium Technology Co., Ltd.   All Rights Reserved.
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
 * FilePath: gic_common.h
 * Date: 2023-04-26 08:37:22
 * LastEditTime: 2022-04-27 11:00:53
 * Description:  This file is for gic example Macros(Inline Functions) Definitions.
 * Modify History:
 *  Ver      Who        Date         Changes
 * -----    ------     --------     --------------------------------------
 * 1.0   liqiaozhong   2023/4/27    first commit and add spi, sgi, spi functions
 */

#ifndef GIC_COMMON_H
#define GIC_COMMON_H

/***************************** Include Files *********************************/
#include "fparameters.h"
#include "sdkconfig.h"
#include "fdebug.h"
#include "fmmu.h"

#ifdef __cplusplus
extern "C"
{
#endif
/************************** Constant Definitions *****************************/
enum
{
    FGIC_EXAMPLE_OK = 0,
    FGIC_EXAMPLE_TIMEOUT,
    FGIC_EXAMPLE_TEST_FAIL,
    FGIC_EXAMPLE_NOT_YET_INIT, 
    FGIC_EXAMPLE_INIT_FAILED,
    FGIC_EXAMPLE_INVALID_PARAM,
};

/***************** Macros (Inline Functions) Definitions *********************/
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

#if defined(SOC_TARGET_PD2408)
#define FGIC_SPI_UART_INDEX FUART1_ID
#define FGIC_SPI_UART_BASE FUART1_BASE_ADDR
#define FGIC_SPI_UART_INSTANCE_ADDRESS CONFIG_FGIC_SPI_UART_INSTANCE_ADDRESS
#define FGIC_SPI_UART_IRQ_VECTOR FUART1_IRQ_NUM
#else
#define FGIC_SPI_UART_INDEX FUART0_ID
#define FGIC_SPI_UART_BASE FUART0_BASE_ADDR
#define FGIC_SPI_UART_INSTANCE_ADDRESS CONFIG_FGIC_SPI_UART_INSTANCE_ADDRESS
#define FGIC_SPI_UART_IRQ_VECTOR FUART0_IRQ_NUM
#endif

#define SPI_ROUTE_TRANS_LENGTH   5
/* SGI test */
#define FGIC_OTHER_SGI_VECT 0

/* LOG print */
#define FGIC_DEBUG_TAG "FGIC_EXAMPLE"
#define FGIC_ERROR(format, ...) FT_DEBUG_PRINT_E(FGIC_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGIC_WARRN(format, ...) FT_DEBUG_PRINT_W(FGIC_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGIC_INFO(format, ...) FT_DEBUG_PRINT_I(FGIC_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGIC_DEBUG(format, ...) FT_DEBUG_PRINT_D(FGIC_DEBUG_TAG, format, ##__VA_ARGS__)

static inline void FGicV3TestInit(void)
{
    FMmuMap((uintptr)CONFIG_FGIC_SPI_UART_INSTANCE_ADDRESS,(uintptr)CONFIG_FGIC_SPI_UART_INSTANCE_ADDRESS, 0x1000, (MT_NORMAL | MT_P_RW_U_NA)) ;  
    FMmuMap((uintptr)SHARE_BUFFER_BASE,(uintptr)SHARE_BUFFER_BASE, 0x1000, (MT_NORMAL | MT_P_RW_U_NA)) ;  
}

#ifdef __cplusplus
}
#endif

#endif


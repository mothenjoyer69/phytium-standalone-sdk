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
 * FilePath: sata_controller_common.h
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:46:03
 * Description:  This file is for sata controller example common definition
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhangyan   2023/3/8   first release
 */

#ifndef  SATA_CONTROLLER_COMMON_H
#define  SATA_CONTROLLER_COMMON_H

#include "fdebug.h"
#include "fsata.h"

#ifdef __cplusplus
extern "C"
{
#endif

#define FSATA_DEBUG_TAG "SATA_CONTROLLER_TEST"
#define FSATA_ERROR(format, ...)     FT_DEBUG_PRINT_E(FSATA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSATA_WARN(format, ...)      FT_DEBUG_PRINT_W(FSATA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSATA_INFO(format, ...)      FT_DEBUG_PRINT_I(FSATA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSATA_DEBUG(format, ...)     FT_DEBUG_PRINT_D(FSATA_DEBUG_TAG, format, ##__VA_ARGS__)

enum
{
    SATA_PIO_READ_MODE = 0,
    SATA_PIO_WRITE_MODE = 1,
    SATA_FPDMA_READ_MODE = 2,
    SATA_FPDMA_WRITE_MODE = 3,

    SATA_TRANS_TYPE_NUM
};

/*set the sata block size*/
#define FSATA_BLOCK_SIZE 512
/*Address aligned with 1024*/
#define ADDR_ALIGNMENT 1024
/*sata test default port num*/
#define FSATA_CONTROLLER_DEFAULT_PORT 0
/*sata test default ahci host*/
#if defined(CONFIG_E2000D_DEMO_BOARD) || defined(CONFIG_E2000Q_DEMO_BOARD)
#define FSATA_CONTROLLER_TEST_AHCI_HOST 1
#elif defined(CONFIG_TARGET_PD2308) || defined(CONFIG_TARGET_PD2408)
#define FSATA_CONTROLLER_TEST_AHCI_HOST 0
#endif
/*sata controller test used start block*/
#define FSATA_CONTROLLER_TEST_BLOCK 100
/*sata controller test used block num*/
#define FSATA_CONTROLLER_TEST_BLOCK_NUM 1
/*sata controller init function*/
FError FSataControllerInit(u32 ahci_host);
/*sata controller read and write funtion*/
FError FSataControllerReadWrite(u8 ahci_host, u32 blk, u32 blk_num, u8 *buffer,  u32 trans_type);
/*set the sata interrupt*/
void FSataControllerIrqInit(u32 ahci_host);
/*deinit the sata interrupt*/
void FSataControllerIrqDeInit(u32 ahci_host);
/*deinit sata controller*/
int FSataControllerDeinit(u32 ahci_host);

#ifdef __cplusplus
}
#endif

#endif


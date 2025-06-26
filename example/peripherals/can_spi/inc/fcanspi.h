/*
 * Copyright (C) 2025, Phytium Technology Co., Ltd.   All Rights Reserved.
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
 * FilePath: fcanspi.h
 * Date: 2025-02-24 14:53:42
 * LastEditTime: 2022-03-31 17:46:03
 * Description:  This file is for canspi driver function definition
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   liyilun   2025/3/31   first release
 */


#ifndef FCANSPI_H
#define FCANSPI_H

#include "fparameters.h"
#include "fmcp2515.h"

/************************** 常量定义 ​*****************************************/
#define FCANSPI_DEBUG_TAG   "CANSPI"
#define FCANSPI_ERROR(format, ...)   FT_DEBUG_PRINT_E(FCANSPI_DEBUG_TAG, format, ##__VA_ARGS__)
#define FCANSPI_INFO(format, ...)    FT_DEBUG_PRINT_I(FCANSPI_DEBUG_TAG, format, ##__VA_ARGS__)

#define FCANSPI_STANDARD_ID_TYPE    1
#define FCANSPI_EXTENDED_ID_TYPE    2

typedef enum {
    FCANSPI_SUCESS = 0,
    FCANSPI_ERROR_SET_MODE_FAILED
}F_CANSPI_ERROR_CODE;

/************************** 类型定义 ​*****************************************/
typedef union {
    struct {
        u8 id_type;
        u32 id;
        u8 dlc;
        u8 data[8];
    }frame;
    u8 array[14];
} FCanSpiMsg;

typedef void (*FCanSpiRxCallback)(FCanSpiMsg *msg);

/************************** 函数声明 ​*****************************************/
FError FCanSpiInitialize(void);
void FCanSpiSleep(void);
u8 FCanSpiTransmit(FCanSpiMsg *msg);
u8 FCanSpiReceive(FCanSpiMsg *msg);
u8 FCanSpiGetMessageCount(void);
u8 FCanSpiIsBusOff(void);
u8 FCanSpiIsRxErrorPassive(void);
u8 FCanSpiIsTxErrorPassive(void);

void FCanSpiSetupInterrupt(FCanSpiRxCallback cb);  // 使用回调类型
void FCanSpiIntrEnable(boolean enable);

#endif /* FCANSPI_H */
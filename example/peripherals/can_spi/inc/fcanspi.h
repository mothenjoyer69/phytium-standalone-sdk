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
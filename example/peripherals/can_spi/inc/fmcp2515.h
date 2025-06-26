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
 * FilePath: fmcp2515.h
 * Date: 2025-02-24 14:53:42
 * LastEditTime: 2022-03-31 17:46:03
 * Description:  This file is for mcp2515 driver function definition
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   liyilun   2025/3/31   first release
 */

#ifndef FMCP2515_H
#define FMCP2515_H

#include "ftypes.h"
#include "fparameters.h"
#include "fspim.h"
#include "fkernel.h"

/************************** 常量定义 *****************************************/
#define FMCP2515_DEBUG_TAG   "MCP2515"
#define FMCP2515_ERROR(format, ...)   FT_DEBUG_PRINT_E(FMCP2515_DEBUG_TAG, format, ##__VA_ARGS__)
#define FMCP2515_INFO(format, ...)    FT_DEBUG_PRINT_I(FMCP2515_DEBUG_TAG, format, ##__VA_ARGS__)


/* 错误码定义 */
typedef enum 
{
    FMCP2515_SUCCESS = 0,            // 操作成功
    FMCP2515_ERR_INIT_FAILED,        // 初始化失败
    FMCP2515_ERR_MODE_CHANGE_FAILED, // 模式切换失败
    FMCP2515_ERR_SPI_TRANSFER,       // SPI传输错误
    FMCP2515_ERR_INVALID_PARAM       // 参数无效
} FMcp2515Error;

/* MCP2515 SPI指令集 */
#define FMCP2515_RESET           0xC0

#define FMCP2515_READ            0x03
#define FMCP2515_READ_RXB0SIDH   0x90
#define FMCP2515_READ_RXB0D0     0x92
#define FMCP2515_READ_RXB1SIDH   0x94
#define FMCP2515_READ_RXB1D0     0x96

#define FMCP2515_WRITE           0x02
#define FMCP2515_LOAD_TXB0SIDH   0x40    /* TX0 ID位置 */
#define FMCP2515_LOAD_TXB0D0     0x41    /* TX0 数据位置 */
#define FMCP2515_LOAD_TXB1SIDH   0x42    /* TX1 ID位置 */
#define FMCP2515_LOAD_TXB1D0     0x43    /* TX1 数据位置 */
#define FMCP2515_LOAD_TXB2SIDH   0x44    /* TX2 ID位置 */
#define FMCP2515_LOAD_TXB2D0     0x45    /* TX2 数据位置 */

#define FMCP2515_RTS_TX0         0x81
#define FMCP2515_RTS_TX1         0x82
#define FMCP2515_RTS_TX2         0x84
#define FMCP2515_RTS_ALL         0x87
#define FMCP2515_READ_STATUS     0xA0
#define FMCP2515_RX_STATUS       0xB0
#define FMCP2515_BIT_MOD         0x05

/* MCP2515寄存器地址 */
#define FMCP2515_RXF0SIDH        0x00
#define FMCP2515_RXF0SIDL        0x01
#define FMCP2515_RXF0EID8        0x02
#define FMCP2515_RXF0EID0        0x03
#define FMCP2515_RXF1SIDH        0x04
#define FMCP2515_RXF1SIDL        0x05
#define FMCP2515_RXF1EID8        0x06
#define FMCP2515_RXF1EID0        0x07
#define FMCP2515_RXF2SIDH        0x08
#define FMCP2515_RXF2SIDL        0x09
#define FMCP2515_RXF2EID8        0x0A
#define FMCP2515_RXF2EID0        0x0B
#define FMCP2515_CANSTAT         0x0E
#define FMCP2515_CANCTRL         0x0F

#define FMCP2515_RXF3SIDH        0x10
#define FMCP2515_RXF3SIDL        0x11
#define FMCP2515_RXF3EID8        0x12
#define FMCP2515_RXF3EID0        0x13
#define FMCP2515_RXF4SIDH        0x14
#define FMCP2515_RXF4SIDL        0x15
#define FMCP2515_RXF4EID8        0x16
#define FMCP2515_RXF4EID0        0x17
#define FMCP2515_RXF5SIDH        0x18
#define FMCP2515_RXF5SIDL        0x19
#define FMCP2515_RXF5EID8        0x1A
#define FMCP2515_RXF5EID0        0x1B
#define FMCP2515_TEC             0x1C
#define FMCP2515_REC             0x1D

#define FMCP2515_RXM0SIDH        0x20
#define FMCP2515_RXM0SIDL        0x21
#define FMCP2515_RXM0EID8        0x22
#define FMCP2515_RXM0EID0        0x23
#define FMCP2515_RXM1SIDH        0x24
#define FMCP2515_RXM1SIDL        0x25
#define FMCP2515_RXM1EID8        0x26
#define FMCP2515_RXM1EID0        0x27
#define FMCP2515_CNF3            0x28
#define FMCP2515_CNF2            0x29
#define FMCP2515_CNF1            0x2A
#define FMCP2515_CANINTE         0x2B
#define FMCP2515_CANINTF         0x2C
#define FMCP2515_EFLG            0x2D

#define FMCP2515_TXB0CTRL        0x30
#define FMCP2515_TXB1CTRL        0x40
#define FMCP2515_TXB2CTRL        0x50
#define FMCP2515_RXB0CTRL        0x60
#define FMCP2515_RXB0SIDH        0x61
#define FMCP2515_RXB1CTRL        0x70
#define FMCP2515_RXB1SIDH        0x71

/* CANCTRL Register bit definitions */
#define FMCP2515_CANCTRL_REQOP_NORMAL   (0 << 5)
#define FMCP2515_CANCTRL_REQOP_SLEEP    (1 << 5)
#define FMCP2515_CANCTRL_REQOP_LOOPBACK (2 << 5)
#define FMCP2515_CANCTRL_REQOP_LISTEN   (3 << 5)
#define FMCP2515_CANCTRL_REQOP_CONFIG   (4 << 5)

/* 接收状态定义 */
#define FMCP2515_MSG_IN_RXB0             0x01
#define FMCP2515_MSG_IN_RXB1             0x02
#define FMCP2515_MSG_IN_BOTH_BUFFERS     0x03



/* CNF1 Registers bit definitions */

/*TQ = 2 * (BRP + 1) / Fosc*/
#define FMCP2515_CNF1_BRP_BITS(x)           (GENMASK(5,0) & BIT(x))

#define FMCP2515_CNF1_SJW_BITS           GENMASK(7,6)
#define FMCP2515_CNF1_SJW_1TQ            (0 << 6)
#define FMCP2515_CNF1_SJW_2TQ            (1 << 6)
#define FMCP2515_CNF1_SJW_3TQ            (2 << 6)
#define FMCP2515_CNF1_SJW_4TQ            (3 << 6)


/* CNF2 Registers bit definitions */

/* 相位缓冲段 PS2 位时间长度位 */
#define FMCP2515_CNF2_BTLMODE_0           (0 << 7)
#define FMCP2515_CNF2_BTLMODE_1           (1 << 7)

/* 采样点配置位 */
#define FMCP2515_CNF2_SAM_1               (0 << 6)
#define FMCP2515_CNF2_SAM_3               (1 << 6)

/* 相位缓冲段 PS1 位时间长度位*/
#define FMCP2515_CNF2_PHSEG1_BITS        GENMASK(5,3)
#define FMCP2515_CNF2_PHSEG1_1TQ         (0 << 3)
#define FMCP2515_CNF2_PHSEG1_2TQ         (1 << 3)
#define FMCP2515_CNF2_PHSEG1_3TQ         (2 << 3)
#define FMCP2515_CNF2_PHSEG1_4TQ         (3 << 3)
#define FMCP2515_CNF2_PHSEG1_5TQ         (4 << 3)
#define FMCP2515_CNF2_PHSEG1_6TQ         (5 << 3)
#define FMCP2515_CNF2_PHSEG1_7TQ         (6 << 3)
#define FMCP2515_CNF2_PHSEG1_8TQ         (7 << 3)

/* 传播段长度位 */
#define FMCP2515_CNF2_PRSEG_BITS         GENMASK(2,0)
#define FMCP2515_CNF2_PRSEG_1TQ          (0 << 0)
#define FMCP2515_CNF2_PRSEG_2TQ          (1 << 0)
#define FMCP2515_CNF2_PRSEG_3TQ          (2 << 0)
#define FMCP2515_CNF2_PRSEG_4TQ          (3 << 0)
#define FMCP2515_CNF2_PRSEG_5TQ          (4 << 0)
#define FMCP2515_CNF2_PRSEG_6TQ          (5 << 0)
#define FMCP2515_CNF2_PRSEG_7TQ          (6 << 0)
#define FMCP2515_CNF2_PRSEG_8TQ          (7 << 0)


/* CNF3 Registers bit definitions */
#define FMCP2515_CNF3_SOF_BIT            GENMASK(7,7)
#define FMCP2515_CNF3_SOF_DISABLED       (0 << 7)
#define FMCP2515_CNF3_SOF_ENABLED        (1 << 7)

#define FMCP2515_CNF3_WAKFIL_BIT         GENMASK(6,6)
#define FMCP2515_CNF3_WAKFIL_DISABLED    (0 << 6)
#define FMCP2515_CNF3_WAKFIL_ENABLED     (1 << 6)

#define FMCP2515_CNF3_PHSEG2_BITS        GENMASK(2,0)
#define FMCP2515_CNF3_PHSEG2_1TQ         (0 << 0)
#define FMCP2515_CNF3_PHSEG2_2TQ         (1 << 0)
#define FMCP2515_CNF3_PHSEG2_3TQ         (2 << 0)
#define FMCP2515_CNF3_PHSEG2_4TQ         (3 << 0)
#define FMCP2515_CNF3_PHSEG2_5TQ         (4 << 0)
#define FMCP2515_CNF3_PHSEG2_6TQ         (5 << 0)
#define FMCP2515_CNF3_PHSEG2_7TQ         (6 << 0)
#define FMCP2515_CNF3_PHSEG2_8TQ         (7 << 0)

/* 接收缓冲区0（RXB0）寄存器位定义 */
#define FMCP2515_RXB0_BUKT       (1 << 2)    // 滚存使能位


/* CANINTE 中断使能寄存器位定义 */
#define FMCP2515_RX0IE      (1 << 0)    // RX Buffer 0 中断使能
#define FMCP2515_RX1IE      (1 << 1)    // RX Buffer 1 中断使能
#define FMCP2515_TX0IE      (1 << 2)    // TX Buffer 0 中断使能
#define FMCP2515_TX1IE      (1 << 3)    // TX Buffer 1 中断使能
#define FMCP2515_TX2IE      (1 << 4)    // TX Buffer 2 中断使能
#define FMCP2515_ERRIE      (1 << 5)    // 错误中断使能
#define FMCP2515_WAKIE      (1 << 6)    // 唤醒中断使能
#define FMCP2515_MERRFIE    (1 << 7)    // 消息错误中断使能

/* CANINTF 中断标志寄存器位定义 */
#define FMCP2515_RX0IF      (1 << 0)    // RX Buffer 0 中断标志
#define FMCP2515_RX1IF      (1 << 1)    // RX Buffer 1 中断标志
#define FMCP2515_TX0IF      (1 << 2)    // TX Buffer 0 中断标志
#define FMCP2515_TX1IF      (1 << 3)    // TX Buffer 1 中断标志
#define FMCP2515_TX2IF      (1 << 4)    // TX Buffer 2 中断标志
#define FMCP2515_ERRIF      (1 << 5)    // 错误中断标志
#define FMCP2515_WAKIF      (1 << 6)    // 唤醒中断标志
#define FMCP2515_MERRF      (1 << 7)    // 消息错误标志

/***************** 中断触发模式 ​****************************/
#define FMCP2515_INT_MODE_PULSE  0x00      /* INT引脚脉冲模式（固定脉宽）*/
#define FMCP2515_INT_MODE_LEVEL  0x01      /* INT引脚电平模式（需手动清除）*/

/************************** 类型定义 *****************************************/
/* 控制状态寄存器 */
typedef union {
    struct {
        unsigned RX0IF      : 1;
        unsigned RX1IF      : 1;
        unsigned TXB0REQ    : 1;
        unsigned TX0IF      : 1;
        unsigned TXB1REQ    : 1;
        unsigned TX1IF      : 1;
        unsigned TXB2REQ    : 1;
        unsigned TX2IF      : 1;
    };
    u8 ctrl_status;
} FMcp2515CtrlStatus;

/* 接收状态寄存器 */
typedef union {
    struct {
        unsigned filter     : 3;
        unsigned msgType    : 2;
        unsigned unusedBit  : 1;
        unsigned rxBuffer   : 2;
    };
    u8 ctrl_rx_status;
} FMcp2515RxStatus;

/* 错误标志寄存器 */
typedef union {
    struct {
        unsigned EWARN      : 1;
        unsigned RXWAR      : 1;
        unsigned TXWAR      : 1;
        unsigned RXEP       : 1;
        unsigned TXEP       : 1;
        unsigned TXBO       : 1;
        unsigned RX0OVR     : 1;
        unsigned RX1OVR     : 1;
    };
    u8 error_flag_reg;
} FMcp2515ErrorStatus;

/* 接收缓冲区寄存器（增强联合体定义） */
typedef union {
    struct {
        u8 RXBnSIDH;
        u8 RXBnSIDL;
        u8 RXBnEID8;
        u8 RXBnEID0;
        u8 RXBnDLC;
        u8 RXBnD0;
        u8 RXBnD1;
        u8 RXBnD2;
        u8 RXBnD3;
        u8 RXBnD4;
        u8 RXBnD5;
        u8 RXBnD6;
        u8 RXBnD7;
    };
    u8 rx_reg_array[13];
} FMcp2515RxBuffer;

/************************** 类型定义扩展 ​***************************************/
/* 接收过滤器寄存器组 */
typedef struct {
    u8 RXF0SIDH;
    u8 RXF0SIDL;
    u8 RXF0EID8;
    u8 RXF0EID0;
} FMcp2515RxFilter0;

typedef struct {
    u8 RXF1SIDH;
    u8 RXF1SIDL;
    u8 RXF1EID8;
    u8 RXF1EID0;
} FMcp2515RxFilter1;

typedef struct {
    u8 RXF2SIDH;
    u8 RXF2SIDL;
    u8 RXF2EID8;
    u8 RXF2EID0;
} FMcp2515RxFilter2;

typedef struct {
    u8 RXF3SIDH;
    u8 RXF3SIDL;
    u8 RXF3EID8;
    u8 RXF3EID0;
} FMcp2515RxFilter3;

typedef struct {
    u8 RXF4SIDH;
    u8 RXF4SIDL;
    u8 RXF4EID8;
    u8 RXF4EID0;
} FMcp2515RxFilter4;

typedef struct {
    u8 RXF5SIDH;
    u8 RXF5SIDL;
    u8 RXF5EID8;
    u8 RXF5EID0;
} FMcp2515RxFilter5;


/* 接收掩码寄存器组 */
typedef struct {
    u8 RXM0SIDH;
    u8 RXM0SIDL;
    u8 RXM0EID8;
    u8 RXM0EID0;
} FMcp2515RxMask0;

typedef struct {
    u8 RXM1SIDH;
    u8 RXM1SIDL;
    u8 RXM1EID8;
    u8 RXM1EID0;
} FMcp2515RxMask1;

/* 临时ID寄存器组 */
typedef struct {
    u8 TempSIDH;
    u8 TempSIDL;
    u8 TempEID8;
    u8 TempEID0;
} FMcp2515TempId;

/* 配置寄存器组 */
typedef union {
    struct {
        u8 CNF3;
        u8 CNF2;
        u8 CNF1;
    };
    u8 Config_Regs[3];
} FMcp2515ConfigRegs;

/************************** 函数声明 *****************************************/
FError FMcp2515Initialize(void);
FError FMcp2515SetConfigMode(void);
FError FMcp2515SetNormalMode(void);
FError FMcp2515SetSleepMode(void);
void FMcp2515Reset(void);
u8 FMcp2515ReadByte(u8 address);
void FMcp2515ReadRxSequence(u8 instruction, u8 *data, u8 length);
void FMcp2515WriteByte(u8 address, u8 data);
void FMcp2515WriteByteSequence(u8 startAddress, u8 endAddress, u8 *data);
void FMcp2515LoadTxSequence(u8 instruction, u8 *idReg, u8 dlc, u8 *data);
void FMcp2515LoadTxBuffer(u8 instruction, u8 data);
void FMcp2515RequestToSend(u8 instruction);
u8 FMcp2515ReadStatus(void);
u8 FMcp2515GetRxStatus(void);
void FMcp2515BitModify(u8 address, u8 mask, u8 data);

void FSpimCsOnOff(boolean on);

#endif /* FMCP2515_H */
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
 * FilePath: fcanspi.c
 * Date: 2025-02-24 14:53:42
 * LastEditTime: 2022-03-31 17:46:03
 * Description:  This file is for can_spi driver.
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   liyilun   2025/3/31   first release
 */


#include "fcanspi.h"
#include "fmcp2515.h"
#include "fdebug.h"

/***************************** 静态函数声明 ​**********************************/
static u32 ConvertReg2ExtendedId(u8 eidh, u8 eidl, u8 sidh, u8 sidl);
static u32 ConvertReg2StandardId(u8 sidh, u8 sidl);
static void ConvertId2Reg(u32 id, u8 id_type, FMcp2515TempId *id_reg);

/***************************** 静态变量 ​**************************************/
static FMcp2515CtrlStatus ctrl_status;
static FMcp2515ErrorStatus error_status;
static FMcp2515TempId temp_id;

/***************************** 公有函数实现 ​**********************************/

/**
 * @brief 初始化CAN控制器
 */
FError FCanSpiInitialize(void)
{
    /* 严格保留所有原始过滤器配置 */
    FMcp2515RxFilter0 RXF0 = {0};
    FMcp2515RxFilter1 RXF1 = {0};
    FMcp2515RxFilter2 RXF2 = {0};
    FMcp2515RxFilter3 RXF3 = {0};
    FMcp2515RxFilter4 RXF4 = {0};
    FMcp2515RxFilter5 RXF5 = {0};
    FMcp2515RxMask0 RXM0 = {0};
    FMcp2515RxMask1 RXM1 = {0};

    /* 完全保留原始过滤器初始化 */
    RXM0.RXM0SIDH = 0x00;
    RXM0.RXM0SIDL = 0x00;
    RXM0.RXM0EID8 = 0x00;
    RXM0.RXM0EID0 = 0x00;

    RXM1.RXM1SIDH = 0x00;
    RXM1.RXM1SIDL = 0x00;
    RXM1.RXM1EID8 = 0x00;
    RXM1.RXM1EID0 = 0x00;

    RXF0.RXF0SIDH = 0x00;
    RXF0.RXF0SIDL = 0x00; // 标准过滤器
    RXF0.RXF0EID8 = 0x00;
    RXF0.RXF0EID0 = 0x00;

    RXF1.RXF1SIDH = 0x00;
    RXF1.RXF1SIDL = 0x08; // 扩展过滤器
    RXF1.RXF1EID8 = 0x00;
    RXF1.RXF1EID0 = 0x00;

    RXF2.RXF2SIDH = 0x00;
    RXF2.RXF2SIDL = 0x00;
    RXF2.RXF2EID8 = 0x00;
    RXF2.RXF2EID0 = 0x00;

    RXF3.RXF3SIDH = 0x00;
    RXF3.RXF3SIDL = 0x00;
    RXF3.RXF3EID8 = 0x00;
    RXF3.RXF3EID0 = 0x00;

    RXF4.RXF4SIDH = 0x00;
    RXF4.RXF4SIDL = 0x00;
    RXF4.RXF4EID8 = 0x00;
    RXF4.RXF4EID0 = 0x00;

    RXF5.RXF5SIDH = 0x00;
    RXF5.RXF5SIDL = 0x08;
    RXF5.RXF5EID8 = 0x00;
    RXF5.RXF5EID0 = 0x00;

    /* 初始化MCP2515 */
    FMcp2515Error ret = FMcp2515Initialize();
    if (ret != FMCP2515_SUCCESS)
    {
        FCANSPI_ERROR("MCP2515 init failed: %d", ret);
        return ret;
    }

    /* 进入配置模式 */
    if (FMcp2515SetConfigMode() != FMCP2515_SUCCESS)
    {
        FCANSPI_ERROR("Enter config mode failed");
        return FCANSPI_ERROR_SET_MODE_FAILED;
    }

    /* Configure filter & mask */
    FMcp2515WriteByteSequence(FMCP2515_RXM0SIDH, FMCP2515_RXM0EID0, (u8 *)&RXM0.RXM0SIDH);
    FMcp2515WriteByteSequence(FMCP2515_RXM1SIDH, FMCP2515_RXM1EID0, (u8 *)&RXM1.RXM1SIDH);
    FMcp2515WriteByteSequence(FMCP2515_RXF0SIDH, FMCP2515_RXF0EID0, (u8 *)&RXF0.RXF0SIDH);
    FMcp2515WriteByteSequence(FMCP2515_RXF1SIDH, FMCP2515_RXF1EID0, (u8 *)&RXF1.RXF1SIDH);
    FMcp2515WriteByteSequence(FMCP2515_RXF2SIDH, FMCP2515_RXF2EID0, (u8 *)&RXF2.RXF2SIDH);
    FMcp2515WriteByteSequence(FMCP2515_RXF3SIDH, FMCP2515_RXF3EID0, (u8 *)&RXF3.RXF3SIDH);
    FMcp2515WriteByteSequence(FMCP2515_RXF4SIDH, FMCP2515_RXF4EID0, (u8 *)&RXF4.RXF4SIDH);
    FMcp2515WriteByteSequence(FMCP2515_RXF5SIDH, FMCP2515_RXF5EID0, (u8 *)&RXF5.RXF5SIDH);

    /* Accept All (Standard + Extended) */
    FMcp2515WriteByte(FMCP2515_RXB0CTRL, FMCP2515_RXB0_BUKT); // Enable BUKT, Accept Filter 0
    FMcp2515WriteByte(FMCP2515_RXB1CTRL, 0x01); // Accept Filter 1

    /*
     * tq = 2 * (brp(0) + 1) / 16000000 = 0.125us
     * tbit = (SYNC_SEG(1 fixed) + PROP_SEG + PS1 + PS2)
     * tbit = 1tq + 5tq + 6tq + 4tq = 16tq
     * 16tq = 2us = 500kbps
     */

    /* 00(SJW 1tq) 000000 */  
    FMcp2515WriteByte(FMCP2515_CNF1, FMCP2515_CNF1_BRP_BITS(0) | FMCP2515_CNF1_SJW_1TQ);
    /* 1 1 100(5tq) 101(6tq) */ 
    FMcp2515WriteByte(FMCP2515_CNF2, FMCP2515_CNF2_BTLMODE_1 | FMCP2515_CNF2_SAM_3 | FMCP2515_CNF2_PHSEG1_4TQ | FMCP2515_CNF2_PRSEG_6TQ);
    /* 1 0 000 011(4tq) */
    FMcp2515WriteByte(FMCP2515_CNF3, FMCP2515_CNF3_SOF_ENABLED | FMCP2515_CNF3_WAKFIL_DISABLED | FMCP2515_CNF3_PHSEG2_4TQ);

    /* 进入正常模式 */
    if (FMcp2515SetNormalMode() != FMCP2515_SUCCESS)
    {
        FCANSPI_ERROR("Enter normal mode failed");
        return FCANSPI_ERROR_SET_MODE_FAILED;
    }

    return FCANSPI_SUCESS;
}

/**
 * @brief 进入睡眠模式
 */
void FCanSpiSleep(void)
{
    FMcp2515BitModify(FMCP2515_CANINTF, 0x40, 0x00); // 清除中断标志
    FMcp2515BitModify(FMCP2515_CANINTE, 0x40, 0x40); // 使能唤醒中断
    FMcp2515SetSleepMode();
}

/**
 * @brief 发送CAN消息
 */
u8 FCanSpiTransmit(FCanSpiMsg *msg)
{
    u8 ret = 0;
    temp_id.TempSIDH = 0;
    temp_id.TempSIDL = 0;
    temp_id.TempEID8 = 0;
    temp_id.TempEID0 = 0;

    ctrl_status.ctrl_status = FMcp2515ReadStatus();
    /* 查找空闲发送缓冲区并装载 */
    if (ctrl_status.TXB0REQ != 1)
    {
        ConvertId2Reg(msg->frame.id, msg->frame.id_type, &temp_id);
        FMcp2515LoadTxSequence(FMCP2515_LOAD_TXB0SIDH, &(temp_id.TempSIDH),
                               msg->frame.dlc, &(msg->frame.data[0]));

        FMcp2515RequestToSend(FMCP2515_RTS_TX0);

        ret = 1;
    }
    else if (ctrl_status.TXB1REQ != 1)
    {
        ConvertId2Reg(msg->frame.id, msg->frame.id_type, &temp_id);
        FMcp2515LoadTxSequence(FMCP2515_LOAD_TXB1SIDH, &temp_id.TempSIDH,
                               msg->frame.dlc, &(msg->frame.data[0]));
        FMcp2515RequestToSend(FMCP2515_RTS_TX1);
        ret = 1;
    }
    else if (ctrl_status.TXB2REQ != 1)
    {
        ConvertId2Reg(msg->frame.id, msg->frame.id_type, &temp_id);
        FMcp2515LoadTxSequence(FMCP2515_LOAD_TXB2SIDH, &temp_id.TempSIDH,
                               msg->frame.dlc, &(msg->frame.data[0]));
        FMcp2515RequestToSend(FMCP2515_RTS_TX2);
        ret = 1;
    }

    return ret;
}

/**
 * @brief 接收CAN消息
 */
u8 FCanSpiReceive(FCanSpiMsg *msg)
{
    u8 ret = 0;
    FMcp2515RxBuffer rx_buf;
    FMcp2515RxStatus rx_status;

    rx_status.ctrl_rx_status = FMcp2515GetRxStatus();

    if (rx_status.rxBuffer != 0)
    {
        /* 原始缓冲区选择逻辑 */
        if ((rx_status.rxBuffer == FMCP2515_MSG_IN_RXB0) |
            (rx_status.rxBuffer == FMCP2515_MSG_IN_BOTH_BUFFERS))
        {
            FCANSPI_INFO("RXB0");
            FMcp2515ReadRxSequence(FMCP2515_READ_RXB0SIDH, rx_buf.rx_reg_array, sizeof(rx_buf.rx_reg_array));
        }
        else if (rx_status.rxBuffer == FMCP2515_MSG_IN_RXB1)
        {
            FCANSPI_INFO("RXB1");
            FMcp2515ReadRxSequence(FMCP2515_READ_RXB1SIDH, rx_buf.rx_reg_array, sizeof(rx_buf.rx_reg_array));
        }

        /* 原始消息类型判断 */
        if (rx_status.msgType == FCANSPI_EXTENDED_ID_TYPE)
        {
            msg->frame.id_type = FCANSPI_EXTENDED_ID_TYPE;
            msg->frame.id = ConvertReg2ExtendedId(rx_buf.RXBnEID8, rx_buf.RXBnEID0,
                                                  rx_buf.RXBnSIDH, rx_buf.RXBnSIDL);
        }
        else
        {
            msg->frame.id_type = FCANSPI_STANDARD_ID_TYPE;
            msg->frame.id = ConvertReg2StandardId(rx_buf.RXBnSIDH, rx_buf.RXBnSIDL);
        }

        /* 完全保留原始数据拷贝方式 */
        msg->frame.dlc = rx_buf.RXBnDLC;
        msg->frame.data[0] = rx_buf.RXBnD0;
        msg->frame.data[1] = rx_buf.RXBnD1;
        msg->frame.data[2] = rx_buf.RXBnD2;
        msg->frame.data[3] = rx_buf.RXBnD3;
        msg->frame.data[4] = rx_buf.RXBnD4;
        msg->frame.data[5] = rx_buf.RXBnD5;
        msg->frame.data[6] = rx_buf.RXBnD6;
        msg->frame.data[7] = rx_buf.RXBnD7;

        ret = 1;
    }

    return ret;
}

/**
 * @brief 获取接收缓冲区消息数量
 */
u8 FCanSpiGetMessageCount(void)
{
    u8 count = 0;
    ctrl_status.ctrl_status = FMcp2515ReadStatus();

    if (ctrl_status.RX0IF)
        count++;
    if (ctrl_status.RX1IF)
        count++;

    return count;
}

/**
 * @brief 检测总线关闭状态
 */
u8 FCanSpiIsBusOff(void)
{
    u8 ret = 0;
    error_status.error_flag_reg = FMcp2515ReadByte(FMCP2515_EFLG);
    if (error_status.TXBO == 1)
    {
        ret = 1;
    }
    return ret;
}

/**
 * @brief 检测接收错误状态
 */
u8 FCanSpiIsRxErrorPassive(void)
{
    u8 ret = 0;
    error_status.error_flag_reg = FMcp2515ReadByte(FMCP2515_EFLG);
    if (error_status.RXEP == 1)
    {
        ret = 1;
    }
    return ret;
}

/**
 * @brief 检测发送错误状态
 */
u8 FCanSpiIsTxErrorPassive(void)
{
    u8 ret = 0;
    error_status.error_flag_reg = FMcp2515ReadByte(FMCP2515_EFLG);
    if (error_status.TXEP == 1)
    {
        ret = 1;
    }

    return ret;
}

/***************************** 静态函数实现 ​**********************************/
/* 寄存器转扩展ID */
static u32 ConvertReg2ExtendedId(u8 eidh, u8 eidl, u8 sidh, u8 sidl)
{
    return ((u32)(sidh & 0x1F) << 27) |
           ((u32)(sidl & 0xE0) << 24) |
           ((u32)(sidl & 0x03) << 22) |
           ((u32)eidh << 14) |
           ((u32)eidl << 6);
}

/* 寄存器转标准ID */
static u32 ConvertReg2StandardId(u8 sidh, u8 sidl)
{
    return ((sidh << 3) | (sidl >> 5));
}

/* ID转寄存器值 */
static void ConvertId2Reg(u32 id, u8 id_type, FMcp2515TempId *id_reg)
{
    if (id_type == FCANSPI_EXTENDED_ID_TYPE)
    {
        id_reg->TempSIDH = (id >> 21) & 0xFF;    // 高8位
        id_reg->TempSIDL = ((id >> 16) & 0xE0) | // SIDL[5:3]
                           ((id >> 13) & 0x03) | // EID[17:16]
                           0x08;                 // 扩展标识位
        id_reg->TempEID8 = (id >> 8) & 0xFF;     // EID[15:8]
        id_reg->TempEID0 = id & 0xFF;            // EID[7:0]
    }
    else /* 标准帧 */
    {
        id_reg->TempSIDH = (id >> 3) & 0xFF; // 标准ID高8位
        id_reg->TempSIDL = (id << 5) & 0xE0; // 标准ID低3位
        id_reg->TempEID8 = 0;
        id_reg->TempEID0 = 0;
    }
}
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
 * FilePath: fmcp2515.c
 * Date: 2025-02-24 14:53:42
 * LastEditTime: 2022-03-31 17:46:03
 * Description:  This file is for mcp2515 driver.
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   liyilun   2025/3/31   first release
 */

#include "fmcp2515.h"
#include "fspim.h"
#include "fio_mux.h"
#include "fsleep.h"



#define FSPIM_TEST_ID   2


/***************************** 静态变量 ​**************************************/
static FSpim spim;      // SPI 控制器实例

void FSpimCsOnOff(boolean on)
{
    FSpimSetChipSelection(&spim, on);
}


/***************************** 私有函数 ​**************************************/
/* SPI 单字节发送 */
static void Mcp2515SpiTransferByte(u8 data)
{
    FSpim *m_spi = &spim;
    FSpimTransferPollFifo(m_spi, &data, NULL, 1);
}

/* SPI 多字节发送 */
static void Mcp2515SpiTransferBuffer(u8 *buffer, u8 length)
{
    FSpim *m_spi = &spim;
    FSpimTransferPollFifo(m_spi, buffer, NULL, length);
}

/* SPI 单字节接收 */
static u8 Mcp2515SpiReceiveByte(void)
{
    u8 rx_data = 0;
    FSpim *m_spi = &spim;
    FSpimTransferPollFifo(m_spi, NULL, &rx_data, 1);
    return rx_data;
}

/* SPI 多字节接收 */
static void Mcp2515SpiReceiveBuffer(u8 *buffer, u8 length)
{
    FSpim *m_spi = &spim;
    FSpimTransferPollFifo(m_spi, NULL, buffer, length);
}

/***************************** 公有函数实现 ​**********************************/

/**
 * @brief 初始化 MCP2515
 * @param spi SPI控制器实例
 * @param cs 片选GPIO实例
 * @return 错误码
 */
FError FMcp2515Initialize(void)
{
    int ret = 0;
    FSpim *m_spi = &spim;
    FSpimConfig spim_config;

    /* Initialize IO MUX */
    FIOMuxInit();
    FIOPadSetSpimMux(FSPIM_TEST_ID);

    /* Configure SPI controller */
    spim_config = *FSpimLookupConfig(FSPIM_TEST_ID);
    spim_config.sclk_hz = 1000000;  // 10MHz
    spim_config.cpha = FSPIM_CPHA_1_EDGE;
    spim_config.cpol = FSPIM_CPOL_LOW;
    spim_config.n_bytes = FSPIM_1_BYTE;
    ret = FSpimCfgInitialize(m_spi, &spim_config);
    if (ret != FT_SUCCESS) {
        FMCP2515_ERROR("SPIM init failed: 0x%x", ret);
        return ret;
    }
    


    FSpimCsOnOff(TRUE);

    /* 复位MCP2515 */
    FMcp2515Reset();

    FSpimCsOnOff(FALSE);


    return FMCP2515_SUCCESS;
}

/**
 * @brief 设置配置模式
 */
FError FMcp2515SetConfigMode(void)
{
    FMcp2515WriteByte(FMCP2515_CANCTRL, 0x80); // 进入配置模式

    u8 retries = 10;
    while (retries--) {
        if ((FMcp2515ReadByte(FMCP2515_CANSTAT) & 0xE0) == 0x80) {
            return FMCP2515_SUCCESS;
        }
        fsleep_millisec(1);
    }
    return FMCP2515_ERR_MODE_CHANGE_FAILED;
}

/**
 * @brief 设置正常模式
 */
FError FMcp2515SetNormalMode(void)
{
    FMcp2515WriteByte(FMCP2515_CANCTRL, 0x00); // 进入正常模式

    u8 retries = 10;
    while (retries--) {
        if ((FMcp2515ReadByte(FMCP2515_CANSTAT) & 0xE0) == 0x00) {
            return FMCP2515_SUCCESS;
        }
        fsleep_millisec(1);
    }
    return FMCP2515_ERR_MODE_CHANGE_FAILED;
}

/**
 * @brief 设置睡眠模式
 */
FError FMcp2515SetSleepMode(void)
{
    FMcp2515WriteByte(FMCP2515_CANCTRL, 0x20); // 进入睡眠模式

    u8 retries = 10;
    while (retries--) {
        if ((FMcp2515ReadByte(FMCP2515_CANSTAT) & 0xE0) == 0x20) {
            return FMCP2515_SUCCESS;
        }
        fsleep_millisec(1);
    }
    return FMCP2515_ERR_MODE_CHANGE_FAILED;
}

/**
 * @brief 复位MCP2515
 */
void FMcp2515Reset(void)
{
    FSpimCsOnOff(TRUE);
    Mcp2515SpiTransferByte(FMCP2515_RESET);
    FSpimCsOnOff(FALSE);
}

/**
 * @brief 读取单字节寄存器
 */
u8 FMcp2515ReadByte(u8 address)
{
    u8 value = 0;
    FSpimCsOnOff(TRUE);
    Mcp2515SpiTransferByte(FMCP2515_READ);
    Mcp2515SpiTransferByte(address);
    value = Mcp2515SpiReceiveByte();
    FSpimCsOnOff(FALSE);
    return value;
}

/**
 * @brief 读取接收缓冲区序列
 */
void FMcp2515ReadRxSequence(u8 instruction, u8 *data, u8 length)
{
    FSpimCsOnOff(TRUE);
    Mcp2515SpiTransferByte(instruction);
    Mcp2515SpiReceiveBuffer(data, length);
    FSpimCsOnOff(FALSE);
}

/**
 * @brief 写入单字节寄存器
 */
void FMcp2515WriteByte(u8 address, u8 data)
{
    FSpimCsOnOff(TRUE);
    Mcp2515SpiTransferByte(FMCP2515_WRITE);
    Mcp2515SpiTransferByte(address);
    Mcp2515SpiTransferByte(data);
    FSpimCsOnOff(FALSE);
}

/**
 * @brief 写入字节序列
 */
void FMcp2515WriteByteSequence(u8 startAddress, u8 endAddress, u8 *data)
{
    u8 length = endAddress - startAddress + 1;
    FSpimCsOnOff(TRUE);
    Mcp2515SpiTransferByte(FMCP2515_WRITE);
    Mcp2515SpiTransferByte(startAddress);
    Mcp2515SpiTransferBuffer(data, length);
    FSpimCsOnOff(FALSE);
}

/**
 * @brief 加载发送缓冲区序列
 */
void FMcp2515LoadTxSequence(u8 instruction, u8 *idReg, u8 dlc, u8 *data)
{

    FSpimCsOnOff(TRUE);
    Mcp2515SpiTransferByte(instruction);
    Mcp2515SpiTransferBuffer(idReg, 4); // 发送ID寄存器
    Mcp2515SpiTransferByte(dlc);       // 发送数据长度
    Mcp2515SpiTransferBuffer(data, dlc); // 发送数据
    FSpimCsOnOff(FALSE);
}

/**
 * @brief 加载发送缓冲区单字节
 */
void FMcp2515LoadTxBuffer(u8 instruction, u8 data)
{
    FSpimCsOnOff(TRUE);
    Mcp2515SpiTransferByte(instruction);
    Mcp2515SpiTransferByte(data);
    FSpimCsOnOff(FALSE);
}

/**
 * @brief 请求发送
 */
void FMcp2515RequestToSend(u8 instruction)
{
    FSpimCsOnOff(TRUE);
    Mcp2515SpiTransferByte(instruction);
    FSpimCsOnOff(FALSE);
    
}

/**
 * @brief 读取状态寄存器
 */
u8 FMcp2515ReadStatus(void)
{
    u8 status = 0;
    FSpimCsOnOff(TRUE);
    Mcp2515SpiTransferByte(FMCP2515_READ_STATUS);
    status = Mcp2515SpiReceiveByte();
    FSpimCsOnOff(FALSE);
    return status;
}

/**
 * @brief 读取接收状态寄存器
 */
u8 FMcp2515GetRxStatus(void)
{
    u8 rxStatus = 0;
    FSpimCsOnOff(TRUE);
    Mcp2515SpiTransferByte(FMCP2515_RX_STATUS);
    rxStatus = Mcp2515SpiReceiveByte();
    FSpimCsOnOff(FALSE);
    return rxStatus;
}

/**
 * @brief 修改寄存器位
 */
void FMcp2515BitModify(u8 address, u8 mask, u8 data)
{
    FSpimCsOnOff(TRUE);
    Mcp2515SpiTransferByte(FMCP2515_BIT_MOD);
    Mcp2515SpiTransferByte(address);
    Mcp2515SpiTransferByte(mask);
    Mcp2515SpiTransferByte(data);
    FSpimCsOnOff(FALSE);
}
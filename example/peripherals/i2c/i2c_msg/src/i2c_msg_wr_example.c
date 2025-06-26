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
 * FilePath: i2c_msg_wr_example.c
 * Created Date: 2025-03-01 16:33:38
 * Last Modified: 2025-06-18 15:32:49
 * Description:  This file is for i2c msg write then read example
 *
 * Modify History:
 *   Ver      Who        Date               Changes
 * -----  ----------  --------  ---------------------------------
 *  1.0    wangzq     2024-09-02        first version
 */

#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
#warning "Please include sdkconfig.h"
#endif

#include <string.h>
#include <stdio.h>
#include "strto.h"

#include "sdkconfig.h"
#include "ftypes.h"
#include "fdebug.h"
#include "fassert.h"
#include "fsleep.h"
#include "finterrupt.h"
#include "fcpu_info.h"
#include "ferror_code.h"

#include "fparameters.h"
#include "fio_mux.h"
#include "fi2c_msg.h"
#include "fi2c_msg_master.h"
#include "fi2c_msg_slave.h"
#include "fi2c_msg_hw.h"

#include "i2c_msg_wr_example.h"
#include "fdebug.h"

#define FI2C_MSG_DEBUG_TAG "I2C-MSG_WR_EXAMPLE"
#define FI2C_MSG_ERROR(format, ...) FT_DEBUG_PRINT_E(FI2C_MSG_DEBUG_TAG, format, ##__VA_ARGS__)
#define FI2C_MSG_INFO(format, ...) FT_DEBUG_PRINT_I(FI2C_MSG_DEBUG_TAG, format, ##__VA_ARGS__)
#define FI2C_MSG_DEBUG(format, ...) FT_DEBUG_PRINT_D(FI2C_MSG_DEBUG_TAG, format, ##__VA_ARGS__)

#define I2C_MASTER_INSTANCE_ID FI2C3_MSG_ID
#define TEST_DEVICE_ADDR 0x53
#define I2C_TIMEOUT_MS 1000

static FI2cMsgCtrl master_i2c_instance;

static FError FI2cMsgMasterInit(void)
{
    FError ret = FI2C_MSG_SUCCESS;
    FI2cMsgConfig i2c_config;

    FI2cMsgCtrl *i2c_ctrl = &master_i2c_instance;

    memset(i2c_ctrl, 0, sizeof(*i2c_ctrl));

    i2c_config = *FI2cMsgLookupConfig(I2C_MASTER_INSTANCE_ID);
    ret = FI2cMsgCfgInitialize(i2c_ctrl, &i2c_config);

    if (ret != FI2C_MSG_SUCCESS)
    {
        FI2C_MSG_ERROR("FI2cMsgCfgInitialize failed, ret = %d", ret);
        return ret;
    }
    i2c_ctrl->speed_mode = FI2C_STANDARD_SPEED;
    i2c_ctrl->timeout_ms = I2C_TIMEOUT_MS ;
    i2c_ctrl->clk_clock_frequency = FI2C_CLK_FREQ_HZ;
    FI2cMsgSetBusSpeed(i2c_ctrl, i2c_ctrl->speed_mode, TRUE);
    
    u32 cpu_id = 0;
    GetCpuId(&cpu_id);
    InterruptSetTargetCpus(i2c_ctrl->config.irq_num, cpu_id);
    InterruptSetPriority(i2c_ctrl->config.irq_num, i2c_ctrl->config.irq_prority);
    InterruptInstall(i2c_ctrl->config.irq_num, (IrqHandler)FI2cMsgMasterRegfileIsr, i2c_ctrl, NULL); /* register intr callback */
    InterruptUmask(i2c_ctrl->config.irq_num);                                                        /* enable i2c irq */

    ret = FI2cMsgMasterVirtProbe(i2c_ctrl);
    if (ret != FI2C_MSG_SUCCESS)
    {
        FI2C_MSG_ERROR("FI2cMsgMasterVirtProbe failed, ret = %d", ret);
        return ret;
    }

    return ret;
}

static FError FI2cMsgWrite(void)
{
    FError ret = FI2C_MSG_SUCCESS;

    const char input[] = {"Phytium I2C Msg Driver test Successfully!!"};

    uint8_t addr_bytes[2] = {0x0, 0x0}; /*写入地址偏移,AT24C256C是16位地址,需要2字节的地址*/
    uint8_t write_buf[2 + sizeof(input)]; /*地址 + 数据*/

    memcpy(write_buf, addr_bytes, 2);
    memcpy(write_buf + 2, input, sizeof(input));

    struct FI2cMsg msg;

    msg.addr = TEST_DEVICE_ADDR; /*eeprom地址*/
    msg.flags = FI2C_MSG_WD;   /*写*/
    msg.len = sizeof(write_buf);
    msg.buf = write_buf;
    printf("start write **************\r\n");
    ret = FI2cMsgMasterVirtXfer(&master_i2c_instance, &msg, 1); /*num = 1 ,只需发送一次写命令*/

    if (ret != FI2C_MSG_SUCCESS)
    {
        FI2C_MSG_ERROR("FI2cMsgMasterVirtProbe failed, ret = %d", ret);
        return ret;
    }
    return ret;
}

static FError FI2cMsgRead(void)
{
    FError ret = FI2C_MSG_SUCCESS;
    struct FI2cMsg msg[2];

    uint8_t addr_bytes[2] = {(0x0 >> 8) & 0xFF, 0x0 & 0xFF}; ; /*读地址偏移,AT24C256C是16位地址,需要2字节的地址*/
    memset(msg, 0, sizeof(msg));

    static u8 read_buf[61] __attribute__((aligned(4)));
    memset(read_buf, 0, sizeof(read_buf));
    memset(read_buf, 0, sizeof(read_buf));

    msg[0].addr = TEST_DEVICE_ADDR;
    msg[0].flags = FI2C_MSG_WD;
    msg[0].len = sizeof(addr_bytes);
    msg[0].buf = addr_bytes;

    msg[1].addr = TEST_DEVICE_ADDR;
    msg[1].flags = FI2C_MSG_RD;
    msg[1].len = sizeof(read_buf);
    msg[1].buf = read_buf;
    printf("start read **************\r\n");
    FI2cMsgMasterVirtXfer(&master_i2c_instance, msg, 2); /*num = 2 ,需发送1次写命令,1次读命令*/

    /*打印读取结果*/
    FtDumpHexByte(read_buf, sizeof(read_buf));

    return ret ;
}

FError FI2cMasterWrExample(void)
{
    FError ret = FI2C_MSG_SUCCESS;
    /* init iopad */
    FIOMuxInit();

    FIOPadSetI2CMux(I2C_MASTER_INSTANCE_ID);

    ret = FI2cMsgMasterInit();
    if (ret != FI2C_MSG_SUCCESS)
    {
        FI2C_MSG_ERROR("FI2cMsgMasterInit failed, ret = %d", ret);
        return ret;
    }

    ret = FI2cMsgWrite();
    if (ret != FI2C_MSG_SUCCESS)
    {
        FI2C_MSG_ERROR("FI2cMsgWrite failed, ret = %d", ret);
        goto err;
    }
    ret = FI2cMsgRead();

    if (ret != FI2C_MSG_SUCCESS)
    {
        FI2C_MSG_ERROR("FI2cMsgRead failed, ret = %d", ret);
        goto err;
    }

err:
    FI2cMsgDeInitialize(&master_i2c_instance);

    return ret;
}
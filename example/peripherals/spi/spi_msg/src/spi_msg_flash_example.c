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
 * FilePath: spi_msg_flash_example.c
 * Date: 2024-10-24 11:27:42
 * LastEditTime: 2024-10-24 17:46:03
 * Description:  This file is for spi-msg flash example function definition.
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   liyilun   2024/10/24   first release
 */

#include "fspim_msg.h"
#include "fspim_msg_hw.h"
#include "finterrupt.h"
#include "fio_mux.h"
#include "spi_msg_flash_example.h"
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#define FSPI_DEBUG_TAG "FSPI-MSG-FLASH-EXAMPLE"
#define FSPI_MSG_ERROR(format, ...) FT_DEBUG_PRINT_E(FSPI_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSPI_MSG_WARN(format, ...) FT_DEBUG_PRINT_W(FSPI_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSPI_MSG_INFO(format, ...) FT_DEBUG_PRINT_I(FSPI_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSPI_MSG_DEBUG(format, ...) FT_DEBUG_PRINT_D(FSPI_DEBUG_TAG, format, ##__VA_ARGS__)

#define FSPI_MSG_TEST_ID                         0
#define FSPI_MSG_CMD_JEDEC_ID                    0x9F

static FSpiMsgConfig spi_msg_config;
static FSpiMsgCtrl spi_msg_ctrl;

static void FSpiMsgIntrInit(FSpiMsgCtrl *ctrl, const FSpiMsgConfig *config)
{
    u32 cpu_id = 0;

    GetCpuId(&cpu_id);
    InterruptSetTargetCpus(config->irq_num, cpu_id);
    InterruptSetPriority(config->irq_num, config->irq_priority);

    ctrl->cmd_completion = CMD_MSG_NOT_COMPLETION;
    InterruptInstall(config->irq_num, FSpiMsgInterruptHandler, ctrl, NULL);

    InterruptUmask(config->irq_num);
}

static void FSpiMsgClear(FSpiMsgCtrl *spi_msg_ctrl)
{
    InterruptMask(spi_msg_ctrl->spi_msg_config.irq_num);

    FSpiMsgDeInitialize(spi_msg_ctrl);
}

int FSpiMsgFlashExample(void)
{
    int ret = 0;

    FIOMuxInit();
    FIOPadSetSpimMux(FSPI_MSG_TEST_ID);

    spi_msg_config = *FSpiMsgLookupConfig(FSPI_MSG_TEST_ID);
    FSpiMsgIntrInit(&spi_msg_ctrl, &spi_msg_config);

    spi_msg_config.slave_dev_id = FSPI_MSG_SLAVE_DEV_0; // set slave device id
    spi_msg_config.n_bytes = FSPIM_1_BYTE; // set transfer data width 
    spi_msg_config.mode = FSPI_MSG_MODE_0; // set spi mode (cpol and cpha)
    spi_msg_config.clk_div = FSPI_MSG_DEFAULT_CLK_DIV; // set spi clock divider

    ret = FSpiMsgCfgInitialize(&spi_msg_ctrl, &spi_msg_config);
    if(ret != 0)
    {
        FSPI_MSG_ERROR("FSpiMsgCfgInitialize failed");
    }
    else
    {
        printf("mode:%x\r\n", spi_msg_ctrl.spi_msg_config.mode);
        printf("clk_div: %d\r\n", spi_msg_ctrl.spi_msg_config.clk_div);
        printf("regfile: %x\r\n",spi_msg_ctrl.spi_msg_config.spi_msg.regfile);
        printf("shmem: %x\r\n",spi_msg_ctrl.spi_msg_config.spi_msg.shmem);
    }

    u8 cmd_data[1] = {0};
    u8 recv_data[3] = {0};
    cmd_data[0] = FSPI_MSG_CMD_JEDEC_ID;

    FSpiMsgSetChipSelection(&spi_msg_ctrl, TRUE);

    printf("Before flash transfer\r\n");


    ret = FSpiMsgTransfer(&spi_msg_ctrl, cmd_data, NULL, sizeof(cmd_data));
    if(ret != 0)
    {
        FSPI_MSG_ERROR("FSpiMsgTransfer tx_only failed");
    }

    printf("After flash tx transfer\r\n");


    ret = FSpiMsgTransfer(&spi_msg_ctrl, NULL, recv_data, sizeof(recv_data));
    if(ret != 0)
    {
        FSPI_MSG_ERROR("FSpiMsgTransfer rx_only failed");
    }

    printf("After flash rx transfer\r\n");


    FSpiMsgSetChipSelection(&spi_msg_ctrl, FALSE);

    printf("receieve data: 0x%x, 0x%x, 0x%x\n", recv_data[0], recv_data[1], recv_data[2]);

    FSpiMsgClear(&spi_msg_ctrl);

    if(recv_data[0] == 0xff || recv_data[1] == 0xff || recv_data[2] == 0xff
        || recv_data[0] == 0x00 || recv_data[1] == 0x00 || recv_data[2] == 0x00)
    {
        printf("%s@%d: Spim msg flash example [failure].\r\n", __func__, __LINE__);
    }
    else
    {
        printf("%s@%d: Spim msg flash example [success].\r\n", __func__, __LINE__);
    }
    
    return ret;
}

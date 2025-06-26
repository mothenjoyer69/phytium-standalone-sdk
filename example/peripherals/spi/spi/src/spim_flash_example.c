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
 * FilePath: spim_flash_example.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:46:03
 * Description:  This file is for spim flash example function implmentation.
 *
 * Modify History:
 *  Ver      Who          Date         Changes
 * -----    ------      --------    --------------------------------------
 *  1.0   liqiaozhong   2023/4/12   add flash example
 */

/***************************** Include Files *********************************/
#include <stdio.h>
#include <string.h>

#include "ftypes.h"
#include "fdebug.h"
#include "fio_mux.h"
#include "fparameters.h"

#include "fspim.h"

#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif
/***************** Macros (Inline Functions) Definitions *********************/
#define FSPIM_DEBUG_TAG "SPI_EXAMPLE"
#define FSPIM_ERROR(format, ...)   FT_DEBUG_PRINT_E(FSPIM_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSPIM_WARN(format, ...)   FT_DEBUG_PRINT_W(FSPIM_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSPIM_INFO(format, ...)    FT_DEBUG_PRINT_I(FSPIM_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSPIM_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FSPIM_DEBUG_TAG, format, ##__VA_ARGS__)

#if defined(CONFIG_E2000D_DEMO_BOARD) || defined(CONFIG_E2000Q_DEMO_BOARD)
#define FSPIM_TEST_ID               FSPI2_ID     /*default spim test id*/
#else
#define FSPIM_TEST_ID               FSPI0_ID     /*default spim test id*/
#endif

#define FSPIM_CMD_JEDEC_ID      0x9F
/**************************** Type Definitions *******************************/

enum
{
    FSPIM_OPS_OK = 0,
    FSPIM_OPS_ALREADY_INIT,
    FSPIM_OPS_NOT_YET_INIT,
    FSPIM_OPS_INVALID_PARA,
    FSPIM_OPS_NOT_SUPPORT,
    FSPIM_OPS_INIT_FAILED,
    FSPIM_OPS_TEST_ABORT,
    FSPIM_OPS_TEST_FAILED,
    FSPIM_OPS_TRANS_TIMEOUT,
    FSPIM_OPS_TRANS_FAILED,
};

/************************** Variable Definitions *****************************/
static FSpimConfig spim_config;
static FSpim spim;
/************************** Function Prototypes ******************************/

/************************** Function *****************************************/
int FSpimFlashExample()
{
    FError ret = FSPIM_SUCCESS;

    /*spim init and configure mode*/

    FIOMuxInit();
    FIOPadSetSpimMux(FSPIM_TEST_ID);

    spim_config = *FSpimLookupConfig(FSPIM_TEST_ID);

    ret = FSpimCfgInitialize(&spim, &spim_config);
    if (ret != FSPIM_SUCCESS)
    {
        FSPIM_ERROR("FSpimCfgInitialize() fail.");
        goto exit;
    }

    /* 配置数据 */
    u8 cmd_data[1] = {0}; /* flash cmd send by spi */
    u8 recv_data[3] = {0}; /* recv data from flash */
    cmd_data[0] = FSPIM_CMD_JEDEC_ID;

    FSpimSetOption(&spim, FSPIM_SLAVE_ID_OPTION, FSPIM_SLAVE_DEV_0); /* 将目前使能的cs脚设置为cs-0 */
    FSpimSetChipSelection(&spim, TRUE); /* 将cs脚下拉 */
    ret = FSpimTransferPollFifo(&spim, cmd_data, NULL, sizeof(cmd_data));
    if (ret != FSPIM_SUCCESS)
    {
        FSPIM_ERROR("FSpimTransferPollFifo fail.");
        goto exit;
    }
    printf("Send to flash cmd: 0x%x\r\n", cmd_data[0]);

    ret = FSpimTransferPollFifo(&spim, NULL, recv_data, sizeof(recv_data));
    if (ret != FSPIM_SUCCESS)
    {
        FSPIM_ERROR("FSpimTransferPollFifo fail.");
        goto exit;
    }
    printf("Receive from flash with: 0x%x 0x%x 0x%x\r\n", recv_data[0], recv_data[1], recv_data[2]);

    FSpimSetChipSelection(&spim, FALSE); /* 将cs脚上拉 */

    if (((recv_data[0] == 0xff) && (recv_data[1] == 0xff) && (recv_data[2] == 0xff)) || \
    ((recv_data[0] == 0) && (recv_data[1] == 0) && (recv_data[2] == 0)))
    {
        ret = FSPIM_ERR_TRANS_FAIL;
        FSPIM_ERROR("Receive data from flash is wrong.");
        goto exit;
    }

exit:
    /*spim deinit*/
    FSpimDeInitialize(&spim);

    /*deinit iopad*/
    FIOMuxDeInit();

    if (ret == FT_SUCCESS)
    {
        printf("%s@%d: Spim flash example [success].\r\n", __func__, __LINE__);
        return 0;
    }
    else
    {
        printf("%s@%d: Spim flash example [failure].\r\n", __func__, __LINE__);
        return 1;
    }
}

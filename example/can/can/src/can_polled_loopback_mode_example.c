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
 * FilePath: can_polled_loopback_mode_example.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:46:03
 * Description:  This file is for can polled loopback mode example function implmentation
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhangyan   2023/2/24   first release
 */

/***************************** Include Files *********************************/
#include <stdio.h>
#include <string.h>
#include "fcan.h"
#include "fpinctrl.h"
#include "fcan_hw.h"
#include "fparameters.h"
#include "fsleep.h"
#include "fassert.h"
#include "ftypes.h"
#include "can_common.h"
#include "can_polled_loopback_mode_example.h"

#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif
/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/
/* variables used in example */
static FCanCtrl can[FCAN_NUM];

static FCanFrame send_frame;
static FCanFrame recv_frame;

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/************************** Function *****************************************/
int FCanPolledLoopbackExample()
{
    FError ret = FCAN_SUCCESS;
    u32 can_id = FCAN0_ID;
    FCanCtrl *instance_p;
    int send_times = 0;
    int i = 0;

    for (can_id = FCAN0_ID; can_id < FCAN_NUM ; can_id++)
    {
    #if defined(CONFIG_TARGET_F2000_4) || defined(CONFIG_TARGET_D2000)
        if (can_id == FCAN0_ID)
        {
            FPinSetFunc(FIOCTRL_TJTAG_TDI_PAD, FPIN_FUNC1); /* can0-tx: func 1 */
            FPinSetFunc(FIOCTRL_SWDITMS_SWJ_PAD, FPIN_FUNC1); /* can0-rx: func 1 */
        }
        else if (can_id == FCAN1_ID)
        {
            FPinSetFunc(FIOCTRL_NTRST_SWJ_PAD, FPIN_FUNC1); /* can1-tx: func 1 */
            FPinSetFunc(FIOCTRL_SWDO_SWJ_PAD, FPIN_FUNC1); /* can1-rx: func 1 */
        }
        else if (can_id == FCAN2_ID)
        {

        }
        else
        {
            FCAN_TEST_ERROR("Can id error");
            return FCAN_FAILURE;
        }
	#elif defined(CONFIG_TARGET_E2000) || defined(TARDIGRADE)
        FIOPadSetCanMux(can_id);
    #endif
        ret = FCanCfgInitialize(&can[can_id], FCanLookupConfig(can_id));
        /*Exit with message if can-id is un-usable in target board */
        if (ret != FCAN_SUCCESS)
        {
            FCAN_TEST_DEBUG("Can%d Initialize error.", can_id);
            return FCAN_FAILURE;
        }
        /*disable canfd, configured as can mode*/
        FCanFdEnable(&can[can_id], FALSE);
        /*set to normal mode*/
        FCanSetMode(&can[can_id], FCAN_PROBE_NORMAL_MODE);
    }
    /*Baud rate is configured as 1M*/
    FCanBaudrateConfig arb_segment_config;
    FCanBaudrateConfig data_segment_config;
    memset(&arb_segment_config, 0, sizeof(arb_segment_config));
    memset(&data_segment_config, 0, sizeof(data_segment_config));

    arb_segment_config.baudrate = CAN_TEST_ARB_BAUD_RATE;
    arb_segment_config.auto_calc = TRUE;
    arb_segment_config.segment = FCAN_ARB_SEGMENT;

    data_segment_config.baudrate = CAN_TEST_DATA_BAUD_RATE;
    data_segment_config.auto_calc = TRUE;
    data_segment_config.segment = FCAN_DATA_SEGMENT;

    for (can_id = FCAN0_ID; can_id < FCAN_NUM; can_id++)
    {
        ret = FCanBaudrateSet(&can[can_id], &arb_segment_config);
        if (ret != FCAN_SUCCESS)
        {
            FCAN_TEST_ERROR("Can%d set arb segment baudrate error.", can_id);
            return FCAN_FAILURE;
        }
        ret = FCanBaudrateSet(&can[can_id], &data_segment_config);
        if (ret != FCAN_SUCCESS)
        {
            FCAN_TEST_ERROR("Can%d set data segment baudrate error.", can_id);
            return FCAN_FAILURE;
        }
        /* set filter */
        FCanIdMaskConfig id_mask;
        memset(&id_mask, 0, sizeof(id_mask));
        for (int i = 0; i < FCAN_ACC_ID_REG_NUM; i++)
        {
            id_mask.filter_index = i;
            id_mask.id = 0;
            id_mask.mask = FCAN_ACC_IDN_MASK;
            ret |= FCanIdMaskFilterSet(&can[can_id], &id_mask);
        }
        if (ret != FCAN_SUCCESS)
        {
            FCAN_TEST_ERROR("Can%d set mask filter error", can_id);
            return FCAN_FAILURE;
        }
        /* Identifier mask enable */
        FCanIdMaskFilterEnable(&can[can_id]);
        /*can enable*/
        FCanEnable(&can[can_id], TRUE);
    }

    memset(&send_frame, 0, sizeof(FCanFrame));
    send_frame.canid = CAN_TEST_SEND_ID;
    send_frame.canid &= CAN_SFF_MASK;
    send_frame.candlc = CAN_TEST_SEND_LENGTH;
    /* can 0 send, can 1 receive */
    for (send_times = 0; send_times < CAN_LOOPBACK_TEST_TIMES; send_times++)
    {
        for (i = 0; i < send_frame.candlc; i++)
        {
            send_frame.data[i] = i + send_times;
        }
        instance_p = &can[FCAN0_ID];
        ret = FCanSend(instance_p, &send_frame);
        if (ret != 0)
        {
            FCAN_TEST_ERROR("Can%d send %d times error.", FCAN0_ID, send_times);
            return FCAN_FAILURE;
        }
        fsleep_millisec(CAN_LOOPBACK_TEST_PERIAD_MS);
        instance_p = &can[FCAN1_ID];
        ret = FCanRecv(instance_p, &recv_frame);
        if (ret == FT_SUCCESS)
        {
            for (i = 0; i < recv_frame.candlc; i++)
            {
                if (recv_frame.data[i] != send_frame.data[i])
                {
                    FCAN_TEST_ERROR("\n Can 1 recv is not equal to can 0 send,times= %d.\r\n", send_times);
                    return FCAN_FAILURE;
                }
            }  
        }
        else
        {
            FCAN_TEST_ERROR("Recv frame failed.\n");
            return FCAN_FAILURE;
        }
    }
    printf("Can 1 recv is equal to can 0 send.\n");
    /* can 0 send, can 1 receive */
    for (send_times = 0; send_times < CAN_LOOPBACK_TEST_TIMES; send_times++)
    {
        for (i = 0; i < send_frame.candlc; i++)
        {
            send_frame.data[i] = i + send_times;
        }
        instance_p = &can[FCAN1_ID];
        ret = FCanSend(instance_p, &send_frame);
        if (ret != 0)
        {
            FCAN_TEST_ERROR("Can%d send %d times error.", FCAN1_ID, send_times);
            return FCAN_FAILURE;
        }
        fsleep_millisec(CAN_LOOPBACK_TEST_TIMES);
        instance_p = &can[FCAN0_ID];
        ret = FCanRecv(instance_p, &recv_frame);
        if (ret == FT_SUCCESS)
        {
            for (i = 0; i < recv_frame.candlc; i++)
            {
                if (recv_frame.data[i] != send_frame.data[i])
                {
                    FCAN_TEST_ERROR("\nCan 0 recv is not equal to can 1 send,times= %d\r\n", send_times);
                    return FCAN_FAILURE;
                }
            }  
        }
        else
        {
            FCAN_TEST_ERROR("Recv frame failed.\n");
            return FCAN_FAILURE;
        }
    }
    printf("Can 0 recv is equal to can 1 send.\n");
    for (can_id = FCAN0_ID; can_id < FCAN_NUM; can_id++)
    {
        /*can deinit */
        FCanDeInitialize(&can[can_id]);
    }
    /* print message on example run result */
    if (ret == FT_SUCCESS)
    {
        printf("%s@%d: can polled loopback mode example success !!! \r\n", __func__, __LINE__);
    }
    else
    {
        printf("%s@%d: can polled loopback mode example failed !!!, ret = %d \r\n", __func__, __LINE__, ret);
        return FCAN_FAILURE;
    }

    return ret;
}
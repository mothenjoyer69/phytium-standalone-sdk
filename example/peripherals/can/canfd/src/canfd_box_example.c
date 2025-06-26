/*
 * Copyright (C) 2023, Phytium Technology Co., Ltd.   All Rights Reserved.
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
 * FilePath: canfd_box_example.c
 * Date: 2023-12-05 16:05:49
 * LastEditTime: 2023-12-05 16:05:49
 * Description:  This file is for can box test 
 * 
 * Modify History: 
 *  Ver Who      Date        Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   huangjin   2023/12/05  first release
 */

#include <stdio.h>
#include <string.h>
#include "fcan.h"
#include "fcan_hw.h"
#include "finterrupt.h"
#include "fcpu_info.h"
#include "fparameters.h"
#include "fsleep.h"
#include "fassert.h"
#include "ftypes.h"
#include "canfd_common.h"
#include "canfd_box_example.h"
#include "fio_mux.h"
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#define FCAN_SEND_ID 0x123
#define FCAN_SEND_LENGTH 16

static u32 SendFrame(FCanCtrl *instance_p, boolean ide);
static u32 RecvFrame(FCanCtrl *instance_p);
/************************** Variable Definitions ****************************/
static FCanCtrl can[FCAN_NUM];

static FError SendFrame(FCanCtrl *instance_p, boolean ide)
{
    u8 i = 0;
    FError ret;
	FCanFrame frame;
	frame.canid = FCAN_SEND_ID;
	if (ide == 1)
	{
		frame.canid |= CAN_EFF_FLAG;
	}	
	else
	{
		frame.canid &= CAN_SFF_MASK;
	}
    frame.candlc = FCAN_SEND_LENGTH;
	printf("can send id is %#x\r\n", frame.canid);
	printf("can send dlc is %d\r\n", frame.candlc);   
	printf("can send data is ");
    for (i = 0; i < frame.candlc; i++)
    {
        frame.data[i] = i;
		printf("%#x ", frame.data[i]);
    }
	printf("\r\n");

    ret = FCanSend(instance_p, &frame);

    return ret;
}

static FError RecvFrame(FCanCtrl *instance_p)
{
    u8 i;
    FError ret;
	int timeout = 100;
	FCanFrame frame = {0};
	while (FCAN_RX_FIFO_EMPTY(instance_p->config.base_address) && (timeout > 0))
	{
		timeout--;
		fsleep_millisec(100);
	}
	if(timeout <= 0)
	{
		printf("Can recv wait timeout, please send can frame.\r\n");
		return 0;
	}
	ret = FCanRecv(instance_p, &frame);
    if (FCAN_SUCCESS == ret)
    {
        printf("can recv id is %#x\r\n", frame.canid);
        printf("can recv dlc is %d\r\n", frame.candlc);   
		printf("can recv data is ");
        for (i = 0; i < frame.candlc; i++)
        {
			printf("%#x ", frame.data[i]);
		}
		printf("\r\n");
	}
    return ret;
}

u32 FCanfdBoxTestExample(u32 can_id, u32 arb_baud, u32 data_baud, boolean ide, u32 send_times, u32 recv_times)
{
	FASSERT(can_id < FCAN_NUM);
	FASSERT(arb_baud >= FCAN_BAUDRATE_50K);
	FASSERT(arb_baud <= FCAN_BAUDRATE_1000K);
	FASSERT(data_baud >= FCAN_BAUDRATE_50K);
	FASSERT(data_baud <= FCAN_BAUDRATE_5000K);
    FError ret = FCAN_SUCCESS;
    int i = 0;

    printf("Use canfd protocol!\n");

    /*init iomux*/
    FIOMuxInit();
	FIOPadSetCanMux(can_id);
	ret = FCanCfgInitialize(&can[can_id], FCanLookupConfig(can_id));
	/*Exit with message if can-id is un-usable in target board */
	if (ret != FCAN_SUCCESS)
	{
		FCAN_TEST_DEBUG("Can%d Initialize error.", can_id);
		goto exit;
	}

	/*enable canfd, configured as canfd mode*/
	FCanFdEnable(&can[can_id], TRUE);

	/*set to normal mode*/
	FCanSetMode(&can[can_id], FCAN_PROBE_NORMAL_MODE);

    /*set baud rate*/
    FCanBaudrateConfig arb_segment_config;
    FCanBaudrateConfig data_segment_config;
    memset(&arb_segment_config, 0, sizeof(arb_segment_config));
    memset(&data_segment_config, 0, sizeof(data_segment_config));

    arb_segment_config.baudrate = arb_baud;
    arb_segment_config.auto_calc = TRUE;
    arb_segment_config.segment = FCAN_ARB_SEGMENT;

    data_segment_config.baudrate = data_baud;
    data_segment_config.auto_calc = TRUE;
    data_segment_config.segment = FCAN_DATA_SEGMENT;

	ret = FCanBaudrateSet(&can[can_id], &arb_segment_config);
	if (ret != FCAN_SUCCESS)
	{
		FCAN_TEST_ERROR("Can%d set arb segment baudrate error.", can_id);
		goto exit;
	}

	ret = FCanBaudrateSet(&can[can_id], &data_segment_config);
	if (ret != FCAN_SUCCESS)
	{
		FCAN_TEST_ERROR("Can%d set data segment baudrate error.", can_id);
		goto exit;
	}

	/* set filter */
	FCanIdMaskConfig id_mask;
	FCanEnable(&can[can_id], FALSE);
	memset(&id_mask, 0, sizeof(id_mask));
	for (i = 0; i < FCAN_ACC_ID_REG_NUM; i++)
	{
		id_mask.filter_index = i;
		id_mask.id = 0;
		id_mask.mask = FCAN_ACC_IDN_MASK;
		id_mask.type = EXTEND_FRAME;
		ret |= FCanIdMaskFilterSet(&can[can_id], &id_mask);
	}
	if (ret != FCAN_SUCCESS)
	{
		FCAN_TEST_ERROR("Can%d set mask filter error", can_id);
		goto exit;
	}
	/* Identifier mask enable */
	FCanIdMaskFilterEnable(&can[can_id]);

	/*can enable*/
	FCanEnable(&can[can_id], TRUE);

	printf("Can%d initialization succeeded.\r\n", can_id);
	printf("Arbitration field baud rate:%d\r\n", arb_baud);
	printf("Data field baud rate:%d\r\n", data_baud);
	
	/* send test */
	if(can[can_id].is_ready != FT_COMPONENT_IS_READY)
	{
		FCAN_TEST_DEBUG("can%d is not ready", can_id);
		goto exit;
	}
	for(i = 0; i < send_times; i++)
	{
		ret = SendFrame(&can[can_id], ide);
		if (ret != 0)
		{
			FCAN_TEST_DEBUG("can%d send %d times error", can_id, i);
			goto exit;
		}
		printf("Send canfd frame %d times.\r\n", i + 1);
		fsleep_millisec(20);
	}

	/* recv test */
	if(can[can_id].is_ready != FT_COMPONENT_IS_READY)
	{
		FCAN_TEST_DEBUG("can%d is not ready", can_id);
		ret =  FCAN_NOT_READY;
		goto exit;
	}
	printf("Wait for the can box to send data %d times!!!\r\n", recv_times);
	for(i = 0; i < recv_times; i++)
	{
		ret = RecvFrame(&can[can_id]);
		if (ret != 0)
		{
			FCAN_TEST_DEBUG("can0 recv %d error", i);
			goto exit;
		}
		fsleep_millisec(1);
	}

	/* deinit can */
	FCanDeInitialize(&can[can_id]);
exit:
	/* print message on example run result */
    if (ret == FT_SUCCESS)
    {
        printf("%s@%d: canfd box example [success].\r\n", __func__, __LINE__);
    }
    else
    {
        printf("%s@%d: canfd box example [failure], status = %ld \r\n", __func__, __LINE__, ret);
    }

	return ret;
}

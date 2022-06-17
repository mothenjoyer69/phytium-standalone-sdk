/*
 * Copyright : (C) 2022 Phytium Information Technology, Inc. 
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
 * FilePath: can_test_example.c
 * Date: 2022-04-11 16:05:49
 * LastEditTime: 2022-04-11 16:05:49
 * Description:  This file is for 
 * 
 * Modify History: 
 *  Ver Who      Date        Changes
 * ----- ------     --------    --------------------------------------
 */

#include "fcan.h"
#include "fpinctrl.h"
#include "fcan_hw.h"
#include "interrupt.h"
#include "parameters.h"
#include "ft_debug.h"
#include <string.h>
#include "fsleep.h"
#include "ft_assert.h"

#define FCAN_TEST_DEBUG_TAG "FCAN_TEST"
#define FCAN_TEST_DEBUG(format, ...) FT_DEBUG_PRINT_D(FCAN_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define FCAN_TEST_INFO(format, ...) FT_DEBUG_PRINT_I(FCAN_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define FCAN_TEST_WARN(format, ...) FT_DEBUG_PRINT_W(FCAN_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define FCAN_TEST_ERROR(format, ...) FT_DEBUG_PRINT_E(FCAN_TEST_DEBUG_TAG, format, ##__VA_ARGS__)

#define FCAN_SEND_ID 0x32
#define FCAN_SEND_LENGTH 8
#define FCAN_USE_EXSTANDARD 0

#define AUTO_CALCULATE_BAUDRATE_TIMING 1

static u32 SendFrame(FCanCtrl *instance_p);
static u32 RecvFrame(FCanCtrl *instance_p);
static void FCanTxIrqCallback(void *args);
static void FCanRxIrqCallback(void *args);
static void FCanErrorCallback(void *args);
static void FCanIrqHandler(s32 vector, void *param);
/************************** Variable Definitions ****************************/

static FCanCtrl can[FCAN_INSTANCE_NUM];

u32 FCanProbe(u32 can_id, u32 baudrate)
{
	FASSERT(can_id < FCAN_INSTANCE_NUM);
	FASSERT(baudrate >= FCAN_BAUDRATE_50K);
	FASSERT(baudrate <= FCAN_BAUDRATE_1000K);
    u32 status = 0;

    u32 frame_type;

#if defined(CONFIG_TARGET_F2000_4) || defined(CONFIG_TARGET_D2000)

	if(can_id == FCAN_INSTANCE_0)
	{
		FPinSetFunc(FIOCTRL_TJTAG_TDI_PAD, FPIN_FUNC1); /* can0-tx: func 1 */
    	FPinSetFunc(FIOCTRL_SWDITMS_SWJ_PAD, FPIN_FUNC1); /* can0-rx: func 1 */
	}
	else if(can_id == FCAN_INSTANCE_1)
	{
		FPinSetFunc(FIOCTRL_NTRST_SWJ_PAD, FPIN_FUNC1); /* can1-tx: func 1 */
		FPinSetFunc(FIOCTRL_SWDO_SWJ_PAD, FPIN_FUNC1); /* can1-rx: func 1 */
	}
	else
	{
		FCAN_TEST_DEBUG("can id is error");
		return FCAN_INVAL_PARAM;
	}
#endif	

#if defined(CONFIG_TARGET_E2000Q)

	if(can_id == FCAN_INSTANCE_0)
	{
		FPinSetFunc(FIOPAD_A41_PAD, FPIN_FUNC0); /* can0-tx: func 0 */
		FPinSetFunc(FIOPAD_A43_PAD, FPIN_FUNC0);/* can0-rx: func 0 */
	}
	else if(can_id == FCAN_INSTANCE_1)
	{
		FPinSetFunc(FIOPAD_A45_PAD, FPIN_FUNC0); /* can1-tx: func 0 */
		FPinSetFunc(FIOPAD_C45_PAD, FPIN_FUNC0);/* can1-rx: func 0 */
	}
	else
	{
		FCAN_TEST_DEBUG("can id is error");
		return FCAN_INVAL_PARAM;
	}
#endif

	status = FCanCfgInitialize(&can[can_id], FCanLookupConfig(can_id));
	if (status != FCAN_SUCCESS)
	{
		FCAN_TEST_DEBUG("can0 Initialize error");
		return status;
	}

	/* Timing parameters are automatically calculated according to the input baudrate */
#if AUTO_CALCULATE_BAUDRATE_TIMING

	status = FCanBaudrateSet(&can[can_id], baudrate, NULL, FCAN_ARB_SEGMENT);
	if (status != FCAN_SUCCESS)
	{
		FCAN_TEST_DEBUG("can%d set arb segment baudrate error", can_id);
		return status;
	}

	status = FCanBaudrateSet(&can[can_id], baudrate, NULL, FCAN_DATA_SEGMENT);
	if (status != FCAN_SUCCESS)
	{
		FCAN_TEST_DEBUG("can%d set data segment baudrate error", can_id);
		return status;
	}

	/* Specifies the matching timing parameters based on the input baudrate, 
		the following parameters matching the 100kbps as an example*/
#else
	FCanBaudrateConfig arb_segment_config;
	FCanBaudrateConfig data_segment_config;
	memset(&arb_segment_config, 0, sizeof(arb_segment_config));
	memset(&data_segment_config, 0, sizeof(data_segment_config));
	
	/*
	FT2004/D2000:
	baudrate = FCAN_REF_CLOCK/(brp*(sjw+prop_seg+phase_seg1++phase_seg2))
			= 600M/(375*(1+5+8+2)) 
			= 100k
	sample point = (1+5+8)/(1+5+8+2) = 0.875
	*/
	arb_segment_config.brp = 375;
	arb_segment_config.prop_seg = 5;
	arb_segment_config.phase_seg1 = 8;
	arb_segment_config.phase_seg2 = 2;
	arb_segment_config.sjw = 1;
	
	status = FCanBaudrateSet(&can[can_id], FCAN_BAUDRATE_100K, &arb_segment_config, FCAN_CALC_ARB_TIMING);
	if (status != FCAN_SUCCESS)
	{
		FCAN_TEST_DEBUG("can%d set arb segment baudrate error", can_id);
		return status;
	}

	data_segment_config.brp = 375;
	data_segment_config.prop_seg = 5;
	data_segment_config.phase_seg1 = 8;
	data_segment_config.phase_seg2 = 2;
	data_segment_config.sjw = 1;

	status = FCanBaudrateSet(&can[can_id], FCAN_BAUDRATE_100K, &data_segment_config, FCAN_CALC_DATA_TIMING);
	if (status != FCAN_SUCCESS)
	{
		FCAN_TEST_DEBUG("can%d set data segment baudrate error", can_id);
		return status;
	}
#endif	
	
	/* set filter */
	#if (FCAN_USE_EXSTANDARD == 1)
		frame_type = FCAN_EXTENDARD_FRAME;
	#else
		frame_type = FCAN_STANDARD_FRAME;
	#endif

	status |= FCanIdMaskFilterSet(&can[can_id], 0, frame_type, 0, 0xFFFFFFFF);
	status |= FCanIdMaskFilterSet(&can[can_id], 1, frame_type, 0, 0xFFFFFFFF);
	status |= FCanIdMaskFilterSet(&can[can_id], 2, frame_type, 0, 0xFFFFFFFF);
	status |= FCanIdMaskFilterSet(&can[can_id], 3, frame_type, 0, 0xFFFFFFFF);
	if (status != FCAN_SUCCESS)
	{
		FCAN_TEST_DEBUG("can%d set mask filter error", can_id);
		return status;
	}
	
	FCanIdMaskFilterEnable(&can[can_id]);

	return status;
}

u32 FCanSendTest(u32 can_id, u32 times)
{
	FASSERT(can_id < FCAN_INSTANCE_NUM);
	u32 status = FCAN_SUCCESS;
	u32 i = 0;
	
	if(can[can_id].is_ready != FT_COMPONENT_IS_READY)
	{
		FCAN_TEST_DEBUG("can%d is not ready", can_id);
		return FCAN_NOT_READY;
	}
	for(i = 0; i < times; i++)
	{
		status = SendFrame(&can[can_id]);
		if (status != 0)
		{
			FCAN_TEST_DEBUG("can%d send %d times error", can_id, i);
			return status;
		}
		fsleep_millisec(1);
	}

	return status;
	
}

u32 FCanRecvTest(u32 can_id, u32 times)
{
	FASSERT(can_id < FCAN_INSTANCE_NUM);
	u32 status = FCAN_SUCCESS;
	u32 i = 0;
	
	if(can[can_id].is_ready != FT_COMPONENT_IS_READY)
	{
		FCAN_TEST_DEBUG("can%d is not ready", can_id);
		return FCAN_NOT_READY;
	}
	for(i = 0; i < times; i++)
	{
		status = RecvFrame(&can[can_id]);
		if (status != 0)
		{
			FCAN_TEST_DEBUG("can0 recv %d error", i);
			return status;
		}
		fsleep_millisec(1);
	}
	

	return status;
}

void FCanDeInitTest(u32 can_id)
{
	FASSERT(can_id < FCAN_INSTANCE_NUM);
	FCanDeInitialize(&can[can_id]);
}

static u32 SendFrame(FCanCtrl *instance_p)
{
    u8 i = 0;
    u32 status;
	FCanFrame frame;
	frame.canid = FCAN_SEND_ID;

#if (FCAN_USE_EXSTANDARD == 1)
    frame.canid |= CAN_EFF_FLAG;
#else
    frame.canid &= CAN_SFF_MASK;
#endif

    frame.candlc = FCAN_SEND_LENGTH;
    for (i = 0; i < frame.candlc; i++)
    {
        frame.data[i] = i;
    }

    while (1 == FCAN_TX_FIFO_FULL(instance_p));

    status = FCanSend(instance_p, &frame);

    return status;
}

static u32 RecvFrame(FCanCtrl *instance_p)
{
    u8 i;
    u32 status, error_flg = 0;
	int timeout = 100;
	FCanFrame frame = {0};
	while (FCAN_RX_FIFO_EMPTY(instance_p) && (timeout > 0))
	{
		timeout--;
		fsleep_millisec(100);
	}
	if(timeout <= 0)
	{
		printf("can recv wait timeout, please send can frame.\r\n");
	}
	status = FCanRecv(instance_p, &frame);
    if (FCAN_SUCCESS == status)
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
    return status;
}

static void FCanTxIrqCallback(void *args)
{
    FCanCtrl *instance_p = (FCanCtrl *)args;
    FCAN_TEST_INFO("Can%d irq send frame is ok", instance_p->config.instance_id);
}

static void FCanRxIrqCallback(void *args)
{
	FCanCtrl *instance_p = (FCanCtrl *)args;
	FCAN_TEST_INFO("Can%d irq recv frame callback", instance_p->config.instance_id);
}

static void FCanErrorCallback(void *args)
{
    FCanCtrl *instance_p = (FCanCtrl *)args;
	uintptr base_addr = instance_p->config.base_address;
	
	FCAN_TEST_DEBUG("Can %d is under error", instance_p->config.instance_id);
	FCAN_TEST_DEBUG("error_status is %x", FCAN_READREG(base_addr, FCAN_INTR_OFFSET));
    FCAN_TEST_DEBUG("txerr_cnt is %x", FCAN_READREG(base_addr, FCAN_ERR_CNT_OFFSET) & FCAN_ERR_CNT_RFN_MASK);
    FCAN_TEST_DEBUG("rxerr_cnt is %x", (FCAN_READREG(base_addr, FCAN_ERR_CNT_OFFSET) & FCAN_ERR_CNT_TFN_MASK) >> FCAN_ERR_CNT_TFN_SHIFT);
}

static void FCanIrqSet(FCanCtrl *instance_p)
{
	FCanRegisterInterruptHandler(instance_p, FCAN_INTR_EVENT_SEND, FCanTxIrqCallback, (void *)instance_p);
    FCanRegisterInterruptHandler(instance_p, FCAN_INTR_EVENT_RECV, FCanRxIrqCallback, (void *)instance_p);
    FCanRegisterInterruptHandler(instance_p, FCAN_INTR_EVENT_ERROR, FCanErrorCallback, (void *)instance_p);

    InterruptSetPriority(instance_p->config.irq_num, 0);
    InterruptInstall(instance_p->config.irq_num, FCanIntrHandler, instance_p, "can");
    InterruptUmask(instance_p->config.irq_num);
}

/**
 * @name: FCanInterruptInitTest
 * @msg:  can interrupt Init.
 * @param {void}
 * @return {void} 
 */
void FCanInterruptInitTest(u32 can_id)
{
    /* set can irq handler */
	FCanIrqSet(&can[can_id]);
}

void FCanInterruptDeinitTest(u32 can_id)
{
    /* interrupt deinit */
    FCanInterruptMask(&can[can_id]);
}



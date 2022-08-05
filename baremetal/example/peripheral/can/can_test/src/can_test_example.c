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
#include "cpu_info.h"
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

#define FCAN_SEND_ID 0x23

#if defined(CONFIG_FCAN_USE_CANFD)
#define FCAN_SEND_LENGTH 12
#else
#define FCAN_SEND_LENGTH 8
#endif

/* if auto calculate baudrate */
#define AUTO_CALCULATE_BAUDRATE_TIMING 1

static u32 SendFrame(FCanCtrl *instance_p, u32 is_eff);
static u32 RecvFrame(FCanCtrl *instance_p);
static void FCanTxIrqCallback(void *args);
static void FCanRxIrqCallback(void *args);
static void FCanErrorCallback(void *args);
static void FCanIrqHandler(s32 vector, void *param);
/************************** Variable Definitions ****************************/

static FCanCtrl can[FCAN_INSTANCE_NUM];

u32 FCanProbe(u32 can_id, u32 arb_baud, u32 data_baud)
{
	FASSERT(can_id < FCAN_INSTANCE_NUM);
	FASSERT(arb_baud >= FCAN_BAUDRATE_50K);
	FASSERT(arb_baud <= FCAN_BAUDRATE_1000K);
	FASSERT(data_baud >= FCAN_BAUDRATE_50K);
	FASSERT(data_baud <= FCAN_BAUDRATE_5000K);
    u32 status = 0;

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

#elif defined(CONFIG_TARGET_E2000)

	FIOPadSetCanMux(can_id);
	printf("can probe e2000q.\r\n");

#endif

	status = FCanCfgInitialize(&can[can_id], FCanLookupConfig(can_id));
	if (status != FCAN_SUCCESS)
	{
		FCAN_TEST_DEBUG("can0 Initialize error");
		return status;
	}

#if defined(CONFIG_FCAN_USE_CANFD)
	{
		can[can_id].variable_config.use_canfd = 1;
		FCAN_SETBIT(can[can_id].config.base_address, FCAN_CTRL_OFFSET, FCAN_CTRL_FDCRC_MASK | FCAN_CTRL_IOF_MASK);
	}
#else
	{
		can[can_id].variable_config.use_canfd = 0;
		FCAN_SETBIT(can[can_id].config.base_address, FCAN_CTRL_OFFSET, FCAN_CTRL_IOF_MASK);
	}
#endif

	/* Timing parameters are automatically calculated according to the input baudrate */
#if AUTO_CALCULATE_BAUDRATE_TIMING

	status = FCanBaudrateSet(&can[can_id], arb_baud, 0, NULL, FCAN_ARB_SEGMENT);
	if (status != FCAN_SUCCESS)
	{
		FCAN_TEST_DEBUG("can%d set arb segment baudrate error", can_id);
		return status;
	}

	status = FCanBaudrateSet(&can[can_id], data_baud, 0, NULL, FCAN_DATA_SEGMENT);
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

	= 200M/(20*(1+5+2+2))
			= 1000k
	*/

	arb_segment_config.brp = 20;
	arb_segment_config.prop_seg = 5;
	arb_segment_config.phase_seg1 = 2;
	arb_segment_config.phase_seg2 = 2;
	arb_segment_config.sjw = 1;

	status = FCanBaudrateSet(&can[can_id], FCAN_BAUDRATE_1000K, &arb_segment_config, FCAN_ARB_SEGMENT);
	if (status != FCAN_SUCCESS)
	{
		FCAN_TEST_DEBUG("can%d set arb segment baudrate error", can_id);
		return status;
	}

	data_segment_config.brp = 20;
	data_segment_config.prop_seg = 5;
	data_segment_config.phase_seg1 = 2;
	data_segment_config.phase_seg2 = 2;
	data_segment_config.sjw = 1;

	status = FCanBaudrateSet(&can[can_id], FCAN_BAUDRATE_1000K, &data_segment_config, FCAN_DATA_SEGMENT);
	if (status != FCAN_SUCCESS)
	{
		FCAN_TEST_DEBUG("can%d set data segment baudrate error", can_id);
		return status;
	}
#endif

	/* set filter */
	status |= FCanIdMaskFilterSet(&can[can_id], 0, 0, FCAN_ACC_IDN_MASK);
	status |= FCanIdMaskFilterSet(&can[can_id], 1, 0, FCAN_ACC_IDN_MASK);
	status |= FCanIdMaskFilterSet(&can[can_id], 2, 0, FCAN_ACC_IDN_MASK);
	status |= FCanIdMaskFilterSet(&can[can_id], 3, 0, FCAN_ACC_IDN_MASK);
	if (status != FCAN_SUCCESS)
	{
		FCAN_TEST_DEBUG("can%d set mask filter error", can_id);
		return status;
	}

	/* Identifier mask enable */
	FCanIdMaskFilterEnable(&can[can_id]);

	return status;
}

u32 FCanSendTest(u32 can_id, u32 times, u32 is_eff)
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
		status = SendFrame(&can[can_id], is_eff);
		if (status != 0)
		{
			FCAN_TEST_DEBUG("can%d send %d times error", can_id, i);
			return status;
		}
		fsleep_millisec(20);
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

static u32 SendFrame(FCanCtrl *instance_p, u32 is_eff)
{
    u8 i = 0;
    u32 status;
	FCanFrame frame;

	memset(&frame, 0, sizeof(FCanFrame));

	if(is_eff)
	{
		frame.canid = FCAN_SEND_ID+0x7700;
		frame.canid |= CAN_EFF_FLAG;
	}
	else
	{
		frame.canid = FCAN_SEND_ID;
		frame.canid &= CAN_SFF_MASK;
	}
    	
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
    u32 status = 0;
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
		return 0;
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
	FCAN_TEST_DEBUG("error_status is %x", FCAN_READ_REG32(base_addr, FCAN_INTR_OFFSET));
    FCAN_TEST_DEBUG("txerr_cnt is %x", FCAN_READ_REG32(base_addr, FCAN_ERR_CNT_OFFSET) & FCAN_ERR_CNT_RFN_MASK);
    FCAN_TEST_DEBUG("rxerr_cnt is %x", (FCAN_READ_REG32(base_addr, FCAN_ERR_CNT_OFFSET) & FCAN_ERR_CNT_TFN_MASK) >> FCAN_ERR_CNT_TFN_SHIFT);
}

static void FCanIrqSet(FCanCtrl *instance_p)
{
	u32 cpu_id;
    GetCpuId(&cpu_id);
    printf("cpu_id is cpu_id %d \r\n",cpu_id);
    InterruptSetTargetCpus(instance_p->config.irq_num, cpu_id);
	
	/* Enable interrupts, tx over, rx over, rx full */
    FCAN_WRITE_REG32(instance_p->config.base_address, FCAN_INTR_OFFSET, 
                    FCAN_INTR_TEIE_MASK | FCAN_INTR_REIE_MASK | FCAN_INTR_RFIE_MASK);
					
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

void FCanDebugTest(u32 can_id)
{
	FCanDump(&can[can_id]);
}



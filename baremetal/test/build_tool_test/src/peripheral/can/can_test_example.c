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
 * Description:  This file is for the can test example functions
 *
 * Modify History:
 *  Ver   Who         Date        Changes
 * ----- ------      --------    --------------------------------------
 * 1.0   wangxiaodong  2022/5/26  first release
 * 1.1   wangxiaodong  2022/9/23  improve functions
 * 1.2   zhangyan      2022/12/7  improve functions
 */

#include "fcan.h"
#include "fpinctrl.h"
#include "fcan_hw.h"
#include "finterrupt.h"
#include "sdkconfig.h"
#include "fcpu_info.h"
#include "fparameters.h"
#include "fdebug.h"
#include <string.h>
#include "fsleep.h"
#include "fassert.h"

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

/* can auto test send and receive times and period */
#define AUTO_TEST_TIMES 50
#define AUTO_TEST_PERIAD_MS 100
#define AUTO_TEST_ARB_BAUD_RATE 1000000
#define AUTO_TEST_DATA_BAUD_RATE 1000000


static u32 SendFrame(FCanCtrl *instance_p, u32 is_eff);
static u32 RecvFrame(FCanCtrl *instance_p);
static void FCanTxIrqCallback(void *args);
static void FCanRxIrqCallback(void *args);
static void FCanErrorCallback(void *args);
static void FCanIrqHandler(s32 vector, void *param);
/************************** Variable Definitions ****************************/

static FCanCtrl can[FCAN_NUM];

static FCanFrame send_frame;

static boolean if_auto_test = FALSE;

u32 FCanProbe(u32 can_id, u32 arb_baud, u32 data_baud, u32 tran_mode)
{
    FASSERT(can_id < FCAN_NUM);

    u32 status = 0;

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
    else
    {
        FCAN_TEST_ERROR("can id is error");
        return FCAN_INVAL_PARAM;
    }

#elif defined(CONFIG_TARGET_E2000) || defined(TARDIGRADE)
	FIOPadSetCanMux(can_id);
	printf("Can iopad init over.\n");
#endif

    status = FCanCfgInitialize(&can[can_id], FCanLookupConfig(can_id));
    if (status != FCAN_SUCCESS)
    {
        FCAN_TEST_ERROR("can %d initialize error, status = %#x", can_id, status);
        return status;
    }

#if defined(CONFIG_FCAN_USE_CANFD)
    {
        FCanFdEnable(&can[can_id], TRUE);
    }
#else
    {
        FCanFdEnable(&can[can_id], FALSE);
    }
#endif

    FCanBaudrateConfig arb_segment_config;
    FCanBaudrateConfig data_segment_config;
    memset(&arb_segment_config, 0, sizeof(arb_segment_config));
    memset(&data_segment_config, 0, sizeof(data_segment_config));

    /* Timing parameters are automatically calculated according to the input baudrate */
#if AUTO_CALCULATE_BAUDRATE_TIMING

    arb_segment_config.auto_calc = TRUE;
    arb_segment_config.baudrate = arb_baud;
    arb_segment_config.segment = FCAN_ARB_SEGMENT;
    status = FCanBaudrateSet(&can[can_id], &arb_segment_config);
    if (status != FCAN_SUCCESS)
    {
        FCAN_TEST_ERROR("can%d set arb segment baudrate error.", can_id);
        return status;
    }

    data_segment_config.auto_calc = TRUE;
    data_segment_config.baudrate = data_baud;
    data_segment_config.segment = FCAN_DATA_SEGMENT;
    status = FCanBaudrateSet(&can[can_id], &data_segment_config);
    if (status != FCAN_SUCCESS)
    {
        FCAN_TEST_ERROR("can%d set data segment baudrate error.", can_id);
        return status;
    }


#else
    /* Specifies the matching timing parameters based on the input baudrate,
        the following parameters matching the 100kbps as an example:

    FT2004/D2000:
    baudrate = FCAN_CLK_FREQ_HZ/(brp*(sjw+prop_seg+phase_seg1+phase_seg2))
            = 600M/(375*(1+5+8+2))
            = 100k
    sample point = (1+5+8)/(1+5+8+2) = 0.875

    E2000:
    FCAN_CLK_FREQ_HZ = 200M
    */
    arb_segment_config.auto_calc = FALSE;
    arb_segment_config.segment = FCAN_ARB_SEGMENT;
    arb_segment_config.brp = 20;
    arb_segment_config.prop_seg = 5;
    arb_segment_config.phase_seg1 = 2;
    arb_segment_config.phase_seg2 = 2;
    arb_segment_config.sjw = 1;

    status = FCanBaudrateSet(&can[can_id], &arb_segment_config);
    if (status != FCAN_SUCCESS)
    {
        FCAN_TEST_ERROR("can%d set arb segment baudrate error.", can_id);
        return status;
    }

    data_segment_config.auto_calc = FALSE;
    data_segment_config.segment = FCAN_DATA_SEGMENT;
    data_segment_config.brp = 20;
    data_segment_config.prop_seg = 5;
    data_segment_config.phase_seg1 = 2;
    data_segment_config.phase_seg2 = 2;
    data_segment_config.sjw = 1;

    status = FCanBaudrateSet(&can[can_id], &data_segment_config);
    if (status != FCAN_SUCCESS)
    {
        FCAN_TEST_ERROR("can%d set data segment baudrate error.", can_id);
        return status;
    }
#endif

    /* set filter */
    FCanIdMaskConfig id_mask;
    memset(&id_mask, 0, sizeof(id_mask));
    for (int i = 0; i < FCAN_ACC_ID_REG_NUM; i++)
    {
        id_mask.filter_index = i;
        id_mask.id = 0;
        id_mask.mask = FCAN_ACC_IDN_MASK;
        status |= FCanIdMaskFilterSet(&can[can_id], &id_mask);
    }

    if (status != FCAN_SUCCESS)
    {
        FCAN_TEST_ERROR("can%d set mask filter error.", can_id);
        return status;
    }

    /* Identifier mask enable */
    FCanIdMaskFilterEnable(&can[can_id]);
    /* Transmit mode */
    FCanSetMode(&can[can_id], tran_mode);
    /* enable can transfer */
    FCanEnable(&can[can_id], TRUE);

    return status;
}

u32 FCanSendTest(u32 can_id, u32 times, u32 is_eff)
{
    FASSERT(can_id < FCAN_NUM);
    u32 status = FCAN_SUCCESS;
    u32 i = 0;

    if (can[can_id].is_ready != FT_COMPONENT_IS_READY)
    {
        FCAN_TEST_ERROR("can%d is not ready.", can_id);
        return FCAN_NOT_READY;
    }
    for (i = 0; i < times; i++)
    {
        status = SendFrame(&can[can_id], is_eff);
        if (status != 0)
        {
            FCAN_TEST_ERROR("can%d send %d times error.", can_id, i);
            return status;
        }
        fsleep_millisec(20);
    }

    return status;

}

u32 FCanRecvTest(u32 can_id, u32 times)
{
    FASSERT(can_id < FCAN_NUM);
    u32 status = FCAN_SUCCESS;
    u32 i = 0;

    if (can[can_id].is_ready != FT_COMPONENT_IS_READY)
    {
        FCAN_TEST_ERROR("can%d is not ready.", can_id);
        return FCAN_NOT_READY;
    }
    for (i = 0; i < times; i++)
    {
        status = RecvFrame(&can[can_id]);
        if (status != 0)
        {
            FCAN_TEST_ERROR("can0 recv %d error.", i);
            return status;
        }
        fsleep_millisec(1);
    }


    return status;
}

void FCanDeInitTest(u32 can_id)
{
    FASSERT(can_id < FCAN_NUM);
    FCanDeInitialize(&can[can_id]);
}

static u32 SendFrame(FCanCtrl *instance_p, u32 is_eff)
{
    u8 i = 0;
    u32 status;
    FCanFrame frame;

    memset(&frame, 0, sizeof(FCanFrame));

    if (is_eff)
    {
        frame.canid = FCAN_SEND_ID + 0x7700;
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
    if (timeout <= 0)
    {
        FCAN_TEST_ERROR("Can recv wait timeout, please send can frame.\r\n");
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
    FCAN_TEST_DEBUG("Can%d irq send frame is ok.", instance_p->config.instance_id);
}

static void FCanRxIrqCallback(void *args)
{
    FCanCtrl *instance_p = (FCanCtrl *)args;
    FCAN_TEST_DEBUG("Can%d irq recv frame callback", instance_p->config.instance_id);
    FCanFrame recv_frame;
    u8 i;
    u32 status = 0;
    static u16 can0_recv_times = 0;
    static u16 can1_recv_times = 0;

    if (if_auto_test == TRUE)
    {
        if (instance_p->config.instance_id == FCAN0_ID)
        {
            memset(&recv_frame, 0, sizeof(FCanFrame));
            status = FCanRecv(instance_p, &recv_frame);
            if (FCAN_SUCCESS == status)
            {
                FCAN_TEST_DEBUG("can 0 recv id is %#x\r\n", recv_frame.canid);
                FCAN_TEST_DEBUG("can 0 recv dlc is %d\r\n", recv_frame.candlc);
                FCAN_TEST_DEBUG("can 0 recv data is ");
                for (i = 0; i < recv_frame.candlc; i++)
                {
                    FCAN_TEST_DEBUG("%#x ", recv_frame.data[i]);
                    if (recv_frame.data[i] != send_frame.data[i])
                    {
                        FCAN_TEST_ERROR("\nCan 0 recv is not equal to can 1 send.\r\n");
                        return;
                    }
                }
            }
            can0_recv_times++;
            if (can0_recv_times == AUTO_TEST_TIMES)
            {
                printf("\r\nCan 0 recv is equal to can 1 send, can0_recv_times=%d\r\n", can0_recv_times);
                can0_recv_times = 0;
            }

        }
        else if (instance_p->config.instance_id == FCAN1_ID)
        {
            memset(&recv_frame, 0, sizeof(FCanFrame));
            status = FCanRecv(instance_p, &recv_frame);
            if (FCAN_SUCCESS == status)
            {
                FCAN_TEST_DEBUG("Can 1 recv id is %#x\r\n", recv_frame.canid);
                FCAN_TEST_DEBUG("Can 1 recv dlc is %d\r\n", recv_frame.candlc);
                FCAN_TEST_DEBUG("Can 1 recv data is ");
                for (i = 0; i < recv_frame.candlc; i++)
                {
                    FCAN_TEST_DEBUG("%#x ", recv_frame.data[i]);
                    if (recv_frame.data[i] != send_frame.data[i])
                    {
                        FCAN_TEST_ERROR("Can 1 recv is not equal to can 0 send.\r\n");
                        return;
                    }
                }
            }
            can1_recv_times++;
            if (can1_recv_times == AUTO_TEST_TIMES)
            {
                printf("\r\nCan 1 recv is equal to can 0 send, can1_recv_times=%d\r\n", can1_recv_times);
                can1_recv_times = 0;
            }
        }
    }

}

static void FCanErrorCallback(void *args)
{
    FCanCtrl *instance_p = (FCanCtrl *)args;
    uintptr base_addr = instance_p->config.base_address;

    FCAN_TEST_DEBUG("Can %d is under error", instance_p->config.instance_id);
    FCAN_TEST_DEBUG("error_status is %x", FCAN_READ_REG32(base_addr, FCAN_INTR_OFFSET));
    FCAN_TEST_DEBUG("rxerr_cnt is %x", FCAN_ERR_CNT_RFN_GET(FCAN_READ_REG32(base_addr, FCAN_ERR_CNT_OFFSET)));
    FCAN_TEST_DEBUG("txerr_cnt is %x", FCAN_ERR_CNT_TFN_GET(FCAN_READ_REG32(base_addr, FCAN_ERR_CNT_OFFSET)));
}

static void FCanBusoffCallback(void *args)
{
    FCanCtrl *instance_p = (FCanCtrl *)args;
    FCAN_TEST_DEBUG("Can %d bus off", instance_p->config.instance_id);
}

static void FCanPerrorCallback(void *args)
{
    FCanCtrl *instance_p = (FCanCtrl *)args;
    FCAN_TEST_DEBUG("Can %d passion error callback", instance_p->config.instance_id);
}

static void FCanPwarnCallback(void *args)
{
    FCanCtrl *instance_p = (FCanCtrl *)args;
    FCAN_TEST_DEBUG("Can %d passion warn callback", instance_p->config.instance_id);
}

static void FCanRxFifoFullCallback(void *args)
{
    FCanCtrl *instance_p = (FCanCtrl *)args;
    FCAN_TEST_DEBUG("Can %d rx_fifo full callback", instance_p->config.instance_id);
}

static void FCanTxFifoEmptyCallback(void *args)
{
    FCanCtrl *instance_p = (FCanCtrl *)args;
    FCAN_TEST_DEBUG("Can %d tx_fifo empty callback", instance_p->config.instance_id);
}

static void FCanIrqSet(FCanCtrl *instance_p)
{
    u32 cpu_id;
    GetCpuId(&cpu_id);

    InterruptSetTargetCpus(instance_p->config.irq_num, cpu_id);

    /* Enable interrupts, tx over, rx over, error, bus off, passive error, passive warning*/
    FCanIntrEventConfig intr_event;
    memset(&intr_event, 0, sizeof(intr_event));

    intr_event.type = FCAN_INTR_EVENT_SEND;
    intr_event.handler = FCanTxIrqCallback;
    intr_event.param = (void *)instance_p;
    FCanRegisterInterruptHandler(instance_p, &intr_event);
    FCanInterruptEnable(instance_p, intr_event.type);

    intr_event.type = FCAN_INTR_EVENT_RECV;
    intr_event.handler = FCanRxIrqCallback;
    intr_event.param = (void *)instance_p;
    FCanRegisterInterruptHandler(instance_p, &intr_event);
    FCanInterruptEnable(instance_p, intr_event.type);

    intr_event.type = FCAN_INTR_EVENT_ERROR;
    intr_event.handler = FCanErrorCallback;
    intr_event.param = (void *)instance_p;
    FCanRegisterInterruptHandler(instance_p, &intr_event);
    FCanInterruptEnable(instance_p, intr_event.type);

    intr_event.type = FCAN_INTR_EVENT_BUSOFF;
    intr_event.handler = FCanBusoffCallback;
    intr_event.param = (void *)instance_p;
    FCanRegisterInterruptHandler(instance_p, &intr_event);
    FCanInterruptEnable(instance_p, intr_event.type);

    intr_event.type = FCAN_INTR_EVENT_PERROE;
    intr_event.handler = FCanPerrorCallback;
    intr_event.param = (void *)instance_p;
    FCanRegisterInterruptHandler(instance_p, &intr_event);
    FCanInterruptEnable(instance_p, intr_event.type);

    intr_event.type = FCAN_INTR_EVENT_PWARN;
    intr_event.handler = FCanPwarnCallback;
    intr_event.param = (void *)instance_p;
    FCanRegisterInterruptHandler(instance_p, &intr_event);
    FCanInterruptEnable(instance_p, intr_event.type);

    intr_event.type = FCAN_INTR_EVENT_FIFOFULL;
    intr_event.handler = FCanRxFifoFullCallback;
    intr_event.param = (void *)instance_p;
    FCanRegisterInterruptHandler(instance_p, &intr_event);
    FCanInterruptEnable(instance_p, intr_event.type);

    intr_event.type = FCAN_INTR_EVENT_FIFOEMPTY;
    intr_event.handler = FCanTxFifoEmptyCallback;
    intr_event.param = (void *)instance_p;
    FCanRegisterInterruptHandler(instance_p, &intr_event);
    FCanInterruptEnable(instance_p, intr_event.type);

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
    InterruptMask(can[can_id].config.irq_num);
}

void FCanDebugTest(u32 can_id)
{
    FCanDump(can[can_id].config.base_address);
}

u32 FCanAutoTest(void)
{
    FError status = FCAN_SUCCESS;
    u32 can_id = FCAN0_ID;
    FCanCtrl *instance_p;
    int i = 0;
    if_auto_test = TRUE;

    for (can_id = FCAN0_ID; can_id < FCAN_NUM; can_id++)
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
            status = FCAN_INVAL_PARAM;
            goto auto_exit;
        }
	#elif defined(CONFIG_TARGET_E2000) || defined(TARDIGRADE)
        FIOPadSetCanMux(can_id);
#endif

        status = FCanCfgInitialize(&can[can_id], FCanLookupConfig(can_id));
        if (status != FCAN_SUCCESS)
        {
            FCAN_TEST_DEBUG("Can%d Initialize error.", can_id);
            goto auto_exit;
        }

#if defined(CONFIG_FCAN_USE_CANFD)
        {
            FCanFdEnable(&can[can_id], TRUE);
        }
#else
        {
            FCanFdEnable(&can[can_id], FALSE);
        }
#endif
        FCanSetMode(&can[can_id], FCAN_PROBE_NORMAL_MODE);
    }

    /*  interrupt init, use receive interrupt to get data */
    u32 cpu_id;
    GetCpuId(&cpu_id);
    printf("cpu_id is %d \r\n", cpu_id);

    FCanBaudrateConfig arb_segment_config;
    FCanBaudrateConfig data_segment_config;
    memset(&arb_segment_config, 0, sizeof(arb_segment_config));
    memset(&data_segment_config, 0, sizeof(data_segment_config));

    arb_segment_config.baudrate = AUTO_TEST_ARB_BAUD_RATE;
    arb_segment_config.auto_calc = TRUE;
    arb_segment_config.segment = FCAN_ARB_SEGMENT;

    data_segment_config.baudrate = AUTO_TEST_DATA_BAUD_RATE;
    data_segment_config.auto_calc = TRUE;
    data_segment_config.segment = FCAN_DATA_SEGMENT;

    /* Timing parameters are automatically calculated according to the input baudrate */
    for (can_id = FCAN0_ID; can_id < FCAN_NUM; can_id++)
    {
        status = FCanBaudrateSet(&can[can_id], &arb_segment_config);
        if (status != FCAN_SUCCESS)
        {
            FCAN_TEST_ERROR("Can%d set arb segment baudrate error.", can_id);
            goto auto_exit;
        }

        status = FCanBaudrateSet(&can[can_id], &data_segment_config);
        if (status != FCAN_SUCCESS)
        {
            FCAN_TEST_ERROR("Can%d set data segment baudrate error.", can_id);
            goto auto_exit;
        }

        /* set filter */
        FCanIdMaskConfig id_mask;
        memset(&id_mask, 0, sizeof(id_mask));
        for (int i = 0; i < FCAN_ACC_ID_REG_NUM; i++)
        {
            id_mask.filter_index = i;
            id_mask.id = 0;
            id_mask.mask = FCAN_ACC_IDN_MASK;
            status |= FCanIdMaskFilterSet(&can[can_id], &id_mask);
        }

        if (status != FCAN_SUCCESS)
        {
            FCAN_TEST_ERROR("Can%d set mask filter error", can_id);
            goto auto_exit;
        }

        /* Identifier mask enable */
        FCanIdMaskFilterEnable(&can[can_id]);

        /* init interrupt */

        instance_p = &can[can_id];
        InterruptSetTargetCpus(instance_p->config.irq_num, cpu_id);

        /* Enable interrupts, tx over, rx over, error, bus off, passive error, passive warning*/
        FCanIntrEventConfig intr_event;
        memset(&intr_event, 0, sizeof(intr_event));

        intr_event.type = FCAN_INTR_EVENT_SEND;
        intr_event.handler = FCanTxIrqCallback;
        intr_event.param = (void *)instance_p;
        FCanRegisterInterruptHandler(instance_p, &intr_event);
        FCanInterruptEnable(instance_p, intr_event.type);

        intr_event.type = FCAN_INTR_EVENT_RECV;
        intr_event.handler = FCanRxIrqCallback;
        intr_event.param = (void *)instance_p;
        FCanRegisterInterruptHandler(instance_p, &intr_event);
        FCanInterruptEnable(instance_p, intr_event.type);

        intr_event.type = FCAN_INTR_EVENT_ERROR;
        intr_event.handler = FCanErrorCallback;
        intr_event.param = (void *)instance_p;
        FCanRegisterInterruptHandler(instance_p, &intr_event);
        FCanInterruptEnable(instance_p, intr_event.type);

        intr_event.type = FCAN_INTR_EVENT_BUSOFF;
        intr_event.handler = FCanBusoffCallback;
        intr_event.param = (void *)instance_p;
        FCanRegisterInterruptHandler(instance_p, &intr_event);
        FCanInterruptEnable(instance_p, intr_event.type);

        intr_event.type = FCAN_INTR_EVENT_PERROE;
        intr_event.handler = FCanPerrorCallback;
        intr_event.param = (void *)instance_p;
        FCanRegisterInterruptHandler(instance_p, &intr_event);
        FCanInterruptEnable(instance_p, intr_event.type);

        intr_event.type = FCAN_INTR_EVENT_PWARN;
        intr_event.handler = FCanPwarnCallback;
        intr_event.param = (void *)instance_p;
        FCanRegisterInterruptHandler(instance_p, &intr_event);
        FCanInterruptEnable(instance_p, intr_event.type);

        intr_event.type = FCAN_INTR_EVENT_FIFOFULL;
        intr_event.handler = FCanRxFifoFullCallback;
        intr_event.param = (void *)instance_p;
        FCanRegisterInterruptHandler(instance_p, &intr_event);
        FCanInterruptEnable(instance_p, intr_event.type);

        intr_event.type = FCAN_INTR_EVENT_FIFOEMPTY;
        intr_event.handler = FCanTxFifoEmptyCallback;
        intr_event.param = (void *)instance_p;
        FCanRegisterInterruptHandler(instance_p, &intr_event);
        FCanInterruptEnable(instance_p, intr_event.type);

        InterruptSetPriority(instance_p->config.irq_num, 0);
        InterruptInstall(instance_p->config.irq_num, FCanIntrHandler, instance_p, "can");
        InterruptUmask(instance_p->config.irq_num);

        /* enable can transfer */
        FCanEnable(instance_p, TRUE);
    }

    printf("Can auto test:\r\n");
    printf("First: can0 send, can1 receive;\r\n");
    printf("Second: can1 send, can0 receive;\r\n");
    printf("arb_baud = %d, data_baud = %d, times = %d, send period = %d ms;\r\n", AUTO_TEST_ARB_BAUD_RATE, AUTO_TEST_DATA_BAUD_RATE, AUTO_TEST_TIMES, AUTO_TEST_PERIAD_MS);

    memset(&send_frame, 0, sizeof(FCanFrame));
    send_frame.canid = FCAN_SEND_ID;
    send_frame.canid &= CAN_SFF_MASK;
    send_frame.candlc = FCAN_SEND_LENGTH;
    for (i = 0; i < send_frame.candlc; i++)
    {
        send_frame.data[i] = i;
    }

    /* can 0 send, can 1 receive */
    for (int times = 0; times < AUTO_TEST_TIMES; times++)
    {
        instance_p = &can[FCAN0_ID];
        status = FCanSend(instance_p, &send_frame);
        if (status != 0)
        {
            FCAN_TEST_ERROR("Can%d send %d times error.", FCAN0_ID, times);
            goto auto_exit;
        }
        fsleep_millisec(AUTO_TEST_PERIAD_MS);
    }

    memset(&send_frame, 0, sizeof(FCanFrame));
    send_frame.canid = FCAN_SEND_ID;
    send_frame.canid &= CAN_SFF_MASK;
    send_frame.candlc = FCAN_SEND_LENGTH;
    for (i = 0; i < send_frame.candlc; i++)
    {
        send_frame.data[i] = (i + 0x10);
    }
    for (int times = 0; times < AUTO_TEST_TIMES; times++)
    {

        instance_p = &can[FCAN1_ID];
        status = FCanSend(instance_p, &send_frame);
        if (status != 0)
        {
            FCAN_TEST_ERROR("Can%d send %d times error.", FCAN1_ID, times);
            goto auto_exit;
        }
        fsleep_millisec(AUTO_TEST_PERIAD_MS);
    }

auto_exit:
    if_auto_test = FALSE;
    for (can_id = FCAN0_ID; can_id < FCAN_NUM; can_id++)
    {
        /* interrupt deinit */
        InterruptMask(can[can_id].config.irq_num);

        FCanDeInitialize(&can[can_id]);
    }
    return status;
}

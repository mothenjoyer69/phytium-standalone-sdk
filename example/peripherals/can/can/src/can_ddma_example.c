/*
 * Copyright (C) 2024, Phytium Technology Co., Ltd.   All Rights Reserved.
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
 * FilePath: can_ddma_example.c
 * Date: 2024-05-24 14:53:42
 * LastEditTime: 2024-05-24 17:57:24
 * Description:  This file is for can transfer under control of DDMA example function implementation.
 *
 * Modify History:
 *  Ver     Who          Date            Changes
 * -----   ------      --------      --------------------------------------
 *  1.0    huangjin    2024/5/24     first release
 */

/***************************** Include Files *********************************/
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#include "can_ddma_example.h"
#include "can_common.h"
#include "fio_mux.h"
/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/

/***************** Macros (Inline Functions) Definitions *********************/
#if defined(CONFIG_E2000D_DEMO_BOARD) || defined(CONFIG_E2000Q_DEMO_BOARD)
/* user-defined parameters */
#define FDDMA_TX_RX_BUF_LEN 1024 /* change timeout when face large data */
#define CAN_CONTROLLER_ID   FCAN0_ID
#define DDMA_CONTROLLER_ID  FDDMA0_ID
#define TX_CHAN_ID          0
#define RX_CHAN_ID          1
#define TX_SLAVE_ID         FDDMA0_CAN0_TX_SLAVE_ID
#define RX_SLAVE_ID         FDDMA0_CAN0_RX_SLAVE_ID
#define CAN_IDE             STANDARD_FRAME /* STANDARD_FRAME or EXTEND_FRAME */
#define SEND_CNT            10

/************************** Constant Definitions *****************************/
static u32 tx_buf[FDDMA_TX_RX_BUF_LEN] __attribute__((aligned(FDDMA_DDR_ADDR_ALIGMENT))) = {0};
static u32 rx_buf[FDDMA_TX_RX_BUF_LEN] __attribute__((aligned(FDDMA_DDR_ADDR_ALIGMENT))) = {0};
static FCanConfig can_config;
static FCanCtrl can_instance;
static FDdmaConfig ddma_config;
static FDdma ddma_instance;
static FDdmaChanConfig tx_chan_config;
static FDdmaChanConfig rx_chan_config;

static FCanFrame send_frame;

/* the following counters are used to determine if the entire buffer has been sent and received */
static volatile boolean rx_dma_done = FALSE;
static volatile boolean tx_dma_done = FALSE;
static u32 len = 0;
static u32 send_time = 0;
/************************** Function Prototypes ******************************/

/******************************* Functions ***********************************/
static void FDdmaPl011TxDMADone()
{
    printf("******tx done****** \r\n");
    tx_dma_done = TRUE;
    send_time++;
    FDdmaChanDeactive(&ddma_instance, TX_CHAN_ID);

    return;
}

static void FDdmaPl011RxDMADone()
{
    printf("******rx done****** \r\n");
    rx_dma_done = TRUE;

    return;
}

static FError FCanDdmaTest()
{
    int timeout = 1000;
    int i = 0;
    int count = SEND_CNT;
    u32 buf[FDDMA_TX_RX_BUF_LEN] = {0};

    if (FDdmaIsChanRunning(ddma_instance.config.base_addr, TX_CHAN_ID) || FDdmaIsChanRunning(ddma_instance.config.base_addr, RX_CHAN_ID))
    {
        FCAN_TEST_ERROR("RX or TX chan is already running!");
        return FDDMA_ERR_IS_USED;
    }

    /* enable rx channel and ready for use */
    FDdmaChanActive(&ddma_instance, RX_CHAN_ID);

    /* 启动DDMA控制器，开始传输 */
    FDdmaStart(&ddma_instance);

    while (count--)
    {
        for (i = 0; i < send_frame.candlc; i++)
        {
            send_frame.data[i] = i + count;
        }
        len = FCanFrameToBuf(&can_instance, &send_frame, buf);
        for (i = 0; i < len; i++)
        {
            tx_buf[i] = buf[i];
        }
        FDdmaChanActive(&ddma_instance, TX_CHAN_ID);
        fsleep_millisec(20);
    }

    /* wait in interrupt mode until tx and rx all finished or timeout */
    while (FALSE == tx_dma_done)
    {
        if (--timeout <= 0)
        {
            break;
        }

        fsleep_millisec(1);
    }
    if (0 >= timeout)
    {
        FCAN_TEST_ERROR("Wait DDMA TX end timeout %d!", timeout);
        FDdmaDumpRegisters(ddma_instance.config.base_addr);
        FDdmaDumpChanRegisters(ddma_instance.config.base_addr, TX_CHAN_ID);
        FDdmaDumpChanRegisters(ddma_instance.config.base_addr, RX_CHAN_ID);
        return FDDMA_ERR_WAIT_TIMEOUT;
    }

    printf("Wait for data comming in, put at least %d bytes data to trigger DDMA RX end intr... \r\n", (4 * len));
    while (FALSE == rx_dma_done)
    {
        fsleep_millisec(1);
    }

    return FT_SUCCESS;
}

static FError FCanInit()
{
    FError ret;

    /* CAN init */
    FIOMuxInit();
    FIOPadSetCanMux(CAN_CONTROLLER_ID);
    can_config = *FCanLookupConfig(CAN_CONTROLLER_ID);
    ret = FCanCfgInitialize(&can_instance, &can_config);
    if (ret != FT_SUCCESS)
    {
        FCAN_TEST_ERROR("CAN initialize error!");
        return ERR_GENERAL;
    }

    /* set CAN */
    /*disable canfd, configured as can mode*/
    FCanFdEnable(&can_instance, FALSE);

    /*set to normal mode*/
    FCanSetMode(&can_instance, FCAN_PROBE_NORMAL_MODE);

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

    ret = FCanBaudrateSet(&can_instance, &arb_segment_config);
    if (ret != FCAN_SUCCESS)
    {
        FCAN_TEST_ERROR("Can%d set arb segment baudrate error.", CAN_CONTROLLER_ID);
        return ERR_GENERAL;
    }
    ret = FCanBaudrateSet(&can_instance, &data_segment_config);
    if (ret != FCAN_SUCCESS)
    {
        FCAN_TEST_ERROR("Can%d set data segment baudrate error.", CAN_CONTROLLER_ID);
        return ERR_GENERAL;
    }

    /* set filter */
    FCanIdMaskConfig id_mask;
    FCanEnable(&can_instance, FALSE);
    memset(&id_mask, 0, sizeof(id_mask));
    for (int i = 0; i < FCAN_ACC_ID_REG_NUM; i++)
    {
        id_mask.filter_index = i;
        id_mask.id = 0;
        id_mask.mask = FCAN_ACC_IDN_MASK;
        id_mask.type = CAN_IDE;
        
        ret |= FCanIdMaskFilterSet(&can_instance, &id_mask);
    }
    if (ret != FCAN_SUCCESS)
    {
        FCAN_TEST_ERROR("Can%d set mask filter error", CAN_CONTROLLER_ID);
        return ERR_GENERAL;
    }

    /* Identifier mask enable */
    FCanIdMaskFilterEnable(&can_instance);

    /* enable can dma mode */
    FCanDmaEnable(&can_instance, FCAN_DMA_CTRL_TFRE_SET | FCAN_DMA_CTRL_RFRE_SET);

    /*can enable*/
    FCanEnable(&can_instance, TRUE);

    return FT_SUCCESS;
}

static FError FDdmaInit()
{
    FError ret;

    /* DDMA init */
    ddma_config = *FDdmaLookupConfig(DDMA_CONTROLLER_ID);
    ddma_config.irq_prority = IRQ_PRIORITY_VALUE_0;
    ret = FDdmaCfgInitialize(&ddma_instance, &ddma_config);
    if (FDDMA_SUCCESS != ret)
    {
        FCAN_TEST_ERROR("Init ddma-%d failed, err: 0x%x", DDMA_CONTROLLER_ID, ret);
        return ERR_GENERAL;
    }
    
    /* DDMA chan allocate */
    /* TX */
    tx_chan_config.slave_id = TX_SLAVE_ID;
    tx_chan_config.ddr_addr = (uintptr)tx_buf;
    tx_chan_config.dev_addr = can_instance.config.base_address + FCAN_TX_FIFO_OFFSET; /* can tx fifo */
    tx_chan_config.req_mode = FDDMA_CHAN_REQ_TX;
    tx_chan_config.timeout = 0xffff;
    tx_chan_config.trans_len = 4 * len;    /* u8 data, but u32 register */

    printf("Tx channel: %d, slave id: %d, ddr: 0x%x, dev: 0x%x, req mode: %s, trans len: %d \r\n",
           TX_CHAN_ID,
           tx_chan_config.slave_id,
           tx_chan_config.ddr_addr,
           tx_chan_config.dev_addr,
           (FDDMA_CHAN_REQ_TX == tx_chan_config.req_mode) ? "mem => dev" : "dev => mem",
           tx_chan_config.trans_len);
    
    ret = FDdmaChanConfigure(&ddma_instance, TX_CHAN_ID, &tx_chan_config);
    if (FDDMA_SUCCESS != ret)
    {
        FCAN_TEST_ERROR("Tx channel allocate failed: 0x%x.", ret);
        return ret;
    }

    /* RX */
    rx_chan_config.slave_id = RX_SLAVE_ID;
    rx_chan_config.ddr_addr = (uintptr)rx_buf;
    rx_chan_config.dev_addr = can_instance.config.base_address + FCAN_RX_FIFO_OFFSET; /* can rx fifo */
    rx_chan_config.req_mode = FDDMA_CHAN_REQ_RX;
    rx_chan_config.timeout = 0xffff;
    rx_chan_config.trans_len = 4 * len;

    printf("Rx channel: %d, slave id: %d, ddr: 0x%x, dev: 0x%x, req mode: %s, trans len: %d \r\n",
           RX_CHAN_ID,
           rx_chan_config.slave_id,
           rx_chan_config.ddr_addr,
           rx_chan_config.dev_addr,
           (FDDMA_CHAN_REQ_TX == rx_chan_config.req_mode) ? "mem => dev" : "dev => mem",
           rx_chan_config.trans_len);
    
    ret = FDdmaChanConfigure(&ddma_instance, RX_CHAN_ID, &rx_chan_config);
    if (FDDMA_SUCCESS != ret)
    {
        FCAN_TEST_ERROR("Rx channel allocate failed: 0x%x.", ret);
        return ret;
    }

    tx_dma_done = FALSE;
    rx_dma_done = FALSE;

    /* DDMA interrupt set */
    FDdmaRegisterChanEvtHandler(&ddma_instance, TX_CHAN_ID, FDDMA_CHAN_EVT_REQ_DONE, FDdmaPl011TxDMADone, NULL);
    FDdmaRegisterChanEvtHandler(&ddma_instance, RX_CHAN_ID, FDDMA_CHAN_EVT_REQ_DONE, FDdmaPl011RxDMADone, NULL);

    u32 cpu_id = 0;
    GetCpuId(&cpu_id);
    InterruptSetTargetCpus(ddma_instance.config.irq_num, cpu_id);
    InterruptSetPriority(ddma_instance.config.irq_num, ddma_instance.config.irq_prority);
    InterruptInstall(ddma_instance.config.irq_num, FDdmaIrqHandler, &ddma_instance, NULL); /* register intr callback */
    InterruptUmask(ddma_instance.config.irq_num); /* enable ddma0 irq */

    printf("DDMA interrupt setup done! \r\n");

    return FT_SUCCESS;
}

static FError FCanDdmaDeinit()
{
    FError ret;

    /* stop CAN */
    /*can deinit */
    FCanDeInitialize(&can_instance);
    /*init iomux */
    FIOMuxDeInit();
    /*set is_ready to no_ready*/
    can_instance.is_ready = 0U;
    printf("CAN deinit is ok. \r\n");

    /* DDMA deinit */
    InterruptMask(ddma_instance.config.irq_num);

    FDdmaStop(&ddma_instance);

    ret = FDdmaChanDeactive(&ddma_instance, TX_CHAN_ID);
    ret = FDdmaChanDeconfigure(&ddma_instance, TX_CHAN_ID);
    if (FDDMA_SUCCESS != ret)
    {
        FCAN_TEST_ERROR("TX channel revoke failed: 0x%x", ret);
        return FDDMA_ERR_IS_USED;
    }

    ret = FDdmaChanDeactive(&ddma_instance, RX_CHAN_ID);
    ret = FDdmaChanDeconfigure(&ddma_instance, RX_CHAN_ID);
    if (FDDMA_SUCCESS != ret)
    {
        FCAN_TEST_ERROR("RX channel revoke failed: 0x%x", ret);
        return FDDMA_ERR_IS_USED;
    }

    FDdmaDeInitialize(&ddma_instance);
    
    return FT_SUCCESS;
}

/* function of can under control of DDMA example */
int FCanDdmaExample()
{
    int ret = 0;
    int i = 0;
    u32 buf[FDDMA_TX_RX_BUF_LEN] = {0};

    /* can hardware init */
    ret = FCanInit();
    if (ret != FT_SUCCESS)
    {
        FCAN_TEST_ERROR("FCanInit() error ==> CAN id: %d", CAN_CONTROLLER_ID);
        goto exit;
    }

    /* 准备数据填入内存 */
    memset(&send_frame, 0, sizeof(FCanFrame));
    send_frame.canid = CAN_TEST_SEND_ID;
    send_frame.candlc = CAN_TEST_SEND_STID_LENGTH;
    if ( CAN_IDE == STANDARD_FRAME )
    {
        send_frame.canid &= CAN_SFF_MASK;
    }
    else
    {
        send_frame.canid |= CAN_EFF_FLAG;
    }
    for (i = 0; i < send_frame.candlc; i++)
    {
        send_frame.data[i] = i;
    }
    len = FCanFrameToBuf(&can_instance, &send_frame, buf);
    for (i = 0; i < len; i++)
    {
        tx_buf[i] = buf[i];
    }

    /* ddma hardware init */
    ret = FDdmaInit();
    if (ret != FT_SUCCESS)
    {
        FCAN_TEST_ERROR("FDdmaInit() error ==> DDMA id: %d", DDMA_CONTROLLER_ID);
        goto exit;
    }

    memset(rx_buf, 0, sizeof(rx_buf));

    printf("CAN DDMA test \r\n");
    /* DDMA enable */
    ret = FCanDdmaTest();
    if (ret != FT_SUCCESS)
    {
        FCAN_TEST_ERROR("FCanDdmaTest() error ==> CAN id: %d", CAN_CONTROLLER_ID);
        goto exit;
    }

    /* deinit CAN and DDMA instance */
    ret = FCanDdmaDeinit();
    if (ret != FT_SUCCESS)
    {
        FCAN_TEST_ERROR("FCANDdmaDeinit() erroe ==> CAN id: %d", CAN_CONTROLLER_ID);
        goto exit;
    }

    if ( send_time == SEND_CNT )
    {
        ret = FT_SUCCESS;
        send_time = 0;
    }
    else
    {
        ret = ERR_GENERAL;
        send_time = 0;
    }
    
    /* print message on example run result */
exit:
    if (0 == ret)
    {
        printf("%s@%d: Can ddma example [success].\r\n", __func__, __LINE__);
    }
    else
    {
        printf("%s@%d: CAN ddma example [failure].\r\n", __func__, __LINE__);
    }

    return ret;
}
#endif
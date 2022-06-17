/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc.
 *
 * SPDX-License-Identifier: Apache-2.0.
 *
 * @Date: 2022-01-19 11:39:33
 * LastEditTime: 2022-04-20 16:15:42
 * @Description:  This files is for
 *
 * @Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
/***************************** Include Files *********************************/

#include "fxmac.h"
#include "fxmac_hw.h"
#include "fxmac_bdring.h"
#include "fxmac_bd.h"
#include "fxmac_format.h"
#include "cache.h"
#include "phy_yt.h"
#include "shell.h"
#include "interrupt.h"
#include "ft_types.h"
#include "ft_debug.h"
#include "stdio.h"
#include "string.h"
#include "f_printk.h"
/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/

#define FXMAC_TEST_DEBUG_TAG "FXMAC_TEST"
#define FXMAC_TEST_ERROR(format, ...) FT_DEBUG_PRINT_E(FXMAC_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define FXMAC_TEST_INFO(format, ...) FT_DEBUG_PRINT_I(FXMAC_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define FXMAC_TEST_DEBUG(format, ...) FT_DEBUG_PRINT_D(FXMAC_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define FXMAC_TEST_WARN(format, ...) FT_DEBUG_PRINT_W(FXMAC_TEST_DEBUG_TAG, format, ##__VA_ARGS__)

#define FXAMC_BDRING_LENGTH 0x10000
#define FXMAC_HANDLER_DMASEND 1U
#define FXMAC_HANDLER_DMARECV 2U
#define FXMAC_HANDLER_ERROR 3U

/************************** Variable Definitions *****************************/

FXmac fxmac;
EthFrame tx_frame;
EthFrame rx_frame;

#if defined __aarch64__
u8 bd_space[0x200000] __attribute__((aligned(0x200000)));
#else
u8 bd_space[0x100000] __attribute__((aligned(0x100000)));
#endif

/*
 * Counters to be incremented by callbacks
 */
volatile s32 frames_rx;     /* Frames have been received */
volatile s32 frames_tx;     /* Frames have been sent */
volatile s32 device_errors; /* Number of errors detected in the device */

/************************** Function Prototypes ******************************/

typedef void (*FXmacIrqHandler)(void *args);

void FXmacSendHandler(void *args)
{
    FXmac *fxmac_p = (FXmac *)args;

    /* 检查当前queue 确定使用哪个中断 */
    FXmacQueueIrqDisable(fxmac_p, fxmac_p->tx_bd_queue.queue_id, FXMAC_IXR_TXCOMPL_MASK | FXMAC_IXR_TX_ERR_MASK);

    frames_tx++;
}

void FXmacRecvHandler(void *args)
{
    FXmac *fxmac_p = (FXmac *)args;

    /* 检查当前queue 确定使用哪个中断 */
    FXmacQueueIrqDisable(fxmac_p, fxmac_p->tx_bd_queue.queue_id, FXMAC_IXR_RXCOMPL_MASK | FXMAC_IXR_RX_ERR_MASK);
    frames_rx++;
}

void FXmacErrorHandler(void *args, u32 direction, u32 error_word)
{
    device_errors++;
    switch (direction)
    {
    case FXMAC_RECV:
        if (error_word & FXMAC_RXSR_HRESPNOK_MASK)
        {
            f_printk("Receive DMA error \r\n");
        }
        if (error_word & FXMAC_RXSR_RXOVR_MASK)
        {
            f_printk("Receive over run \r\n");
        }
        if (error_word & FXMAC_RXSR_BUFFNA_MASK)
        {
            f_printk("Receive buffer not available \r\n");
        }
        break;
    case FXMAC_SEND:
        if (error_word & FXMAC_TXSR_HRESPNOK_MASK)
        {
            f_printk("Transmit DMA error \r\n");
        }
        if (error_word & FXMAC_TXSR_URUN_MASK)
        {
            f_printk("Transmit under run \r\n");
        }
        if (error_word & FXMAC_TXSR_BUFEXH_MASK)
        {
            f_printk("Transmit buffer exhausted \r\n");
        }
        if (error_word & FXMAC_TXSR_RXOVR_MASK)
        {
            f_printk("Transmit retry excessed limits \r\n");
        }
        if (error_word & FXMAC_TXSR_FRAMERX_MASK)
        {
            f_printk("Transmit collision \r\n");
        }
        if (error_word & FXMAC_TXSR_USEDREAD_MASK)
        {
            f_printk("Transmit buffer not available \r\n");
        }
        break;
    }
}

static FError FXmacTestIrqInit(FXmac *instance_p)
{

    FXmacSetHandler(instance_p, FXMAC_HANDLER_DMASEND, FXmacSendHandler, &fxmac);
    FXmacSetHandler(instance_p, FXMAC_HANDLER_DMARECV, FXmacRecvHandler, &fxmac);
    FXmacSetHandler(instance_p, FXMAC_HANDLER_ERROR, FXmacErrorHandler, &fxmac);

    InterruptSetPriority(fxmac.config.queue_irq_num[0], 0);
    InterruptInstall(fxmac.config.queue_irq_num[0], FXmacIntrHandler, &fxmac, "fxmac");
    InterruptUmask(fxmac.config.queue_irq_num[0]);
    return FT_SUCCESS;
}

static FError FXmacDmaInit(FXmac *instance_p)
{
    FXmacBdRing *rx_bdring;
    FXmacBdRing *tx_bdring;
    u8 *rxbdspace_p;
    u8 *txbdspace_p;
    volatile uintptr tempaddress;
    FXmacBd temp_bdring;
    FError status;

    rx_bdring = &instance_p->rx_bd_queue.bdring;
    tx_bdring = &instance_p->tx_bd_queue.bdring;

    rxbdspace_p = &bd_space[0];
    txbdspace_p = &bd_space[FXAMC_BDRING_LENGTH];

    memset(&temp_bdring, 0, sizeof(temp_bdring));

    /* Create the RxBD ring */
    status = FXmacBdRingCreate(rx_bdring, (uintptr)rxbdspace_p, (uintptr)rxbdspace_p, FXMAC_BD_ALIGNMENT, 32);

    if (status != FT_SUCCESS)
    {
        f_printk("RxBD create is error \r\n");
        return ERR_GENERAL;
    }

    /* 对bdring 中的内容进行初始化 */
    status = FXmacBdRingClone(rx_bdring, &temp_bdring, FXMAC_RECV);
    if (status != FT_SUCCESS)
    {
        f_printk("Error setting up RxBD space, FXmacBdRingClone \r\n");
        return ERR_GENERAL;
    }

    /* setup TxBD ring */
    memset(&temp_bdring, 0, sizeof(temp_bdring));
    FXmacBdSetStatus(&temp_bdring, FXMAC_TXBUF_USED_MASK);

    status = FXmacBdRingCreate(tx_bdring, (uintptr)txbdspace_p, (uintptr)txbdspace_p, FXMAC_BD_ALIGNMENT, 32);
    if (status != FT_SUCCESS)
    {
        f_printk("Error setting up TxBD space, FXmacBdRingClone \r\n");
        return ERR_GENERAL;
    }

    status = FXmacBdRingClone(tx_bdring, &temp_bdring, FXMAC_SEND);
    if (status != FT_SUCCESS)
    {
        f_printk("Error setting up RxBD space, FXmacBdRingClone \r\n");
        return ERR_GENERAL;
    }

    /* ring init, Note that at least one queue must always remain enabled 
        and only the top indexed queues may ever be disabled. */
    f_printk("tx_bdring->base_bd_addr=%#x\n", tx_bdring->base_bd_addr);
    f_printk("rx_bdring->base_bd_addr=%#x\n", rx_bdring->base_bd_addr);
    FXmacSetQueuePtr(instance_p, tx_bdring->base_bd_addr, 0, (u16)FXMAC_SEND);
    FXmacSetQueuePtr(instance_p, rx_bdring->base_bd_addr, 0, (u16)FXMAC_RECV);

    return FT_SUCCESS;
}

static FError FXmacTestPhyInit(FXmac *instance_p, u32 speed)
{
    FError status;
    status = FXmacPhyInit(instance_p, speed, 0, 1000);

    if (status != FT_SUCCESS)
    {
        FXMAC_TEST_ERROR("FXmacPhyInit is error ");
        return ERR_GENERAL;
    }

    /* 设置mac控制器的loopback 工作模式 */
    FXmacSetOptions(instance_p, FXMAC_LOOPBACK_NO_MII_OPTION, 0);
    
    return FT_SUCCESS;
}

FError FXmac_Init(FXmac *instance_p, u32 instance_id)
{
    FError status;
    const FXmacConfig *config_p;
    FXmacConfig config;
    config_p = FXmacLookupConfig(instance_id);
    config = *config_p;
    status = FXmacCfgInitialize(instance_p, &config);

    if (status != FT_SUCCESS)
    {
        f_printk("FXmacCfgInitialize is error \r\n");
        return ERR_GENERAL;
    }

    /* enable copy all frames */
    FXmacSetOptions(instance_p, FXMAC_PROMISC_OPTION, 0);

    FXmacSetOptions(instance_p, FXMAC_FCS_STRIP_OPTION, 0);

    FXmacSelectClk(instance_p, instance_p->config.speed);

    status = FXmacTestPhyInit(instance_p, 1000);
    if (status != FT_SUCCESS)
    {
        FXMAC_TEST_ERROR("FXmacTestPhyInit is error ");
        return ERR_GENERAL;
    }

    status = FXmacDmaInit(instance_p);
    if (status != FT_SUCCESS)
    {
        FXMAC_TEST_ERROR("FXmacDmaInit is error ");
        return ERR_GENERAL;
    }

    status = FXmacTestIrqInit(instance_p);
    if (status != FT_SUCCESS)
    {
        FXMAC_TEST_ERROR("FXmacTestIrqInit is error ");
        return ERR_GENERAL;
    }

    return FT_SUCCESS;
}

void FXmacDmaSingleFrameIntrExample(FXmac *instance_p)
{
    FXmacBd *tx_bd_p;
    FXmacBd *rx_bd_p;
    u32 payload_size = 1000;
    u32 num_rxbuf = 0;
    u32 rx_frlen;
    u32 tx_frame_len;
    EthMac mac_addr;
    FError status;

    frames_rx = 0;
    frames_tx = 0;
    device_errors = 0;

    /* Calculate the frame length (not including FCS) */
    tx_frame_len = payload_size + FXMAC_HDR_SIZE;

    FXmacGetMacAddress(instance_p, (void *)&mac_addr, 0);

    /* Setup packet to be transmitted */
    FXmacFormatMAC(&tx_frame, (char *)&mac_addr);
    FXmacFormatType(&tx_frame, 0);
    FXmacSetPayloadData(&tx_frame, payload_size);

    FCacheDCacheInvalidateRange((uintptr)&tx_frame, sizeof(EthFrame));

    /*  Clear out receive packet memory area */
    FXmacFrameMemClear(&rx_frame);
    FCacheDCacheInvalidateRange((uintptr)&rx_frame, sizeof(EthFrame));

    status = FXmacBdRingAlloc(&instance_p->rx_bd_queue.bdring, 1, &rx_bd_p);

    if (status != FT_SUCCESS)
    {
        FXMAC_TEST_ERROR("FXmacBdRingAlloc is error ");
        return;
    }

    /*
     * Setup the BD. The FXmacBdRingClone() call will mark the
     * "wrap" field for last RxBD. Setup buffer address to associated
     * BD.
     */
    FXmacBdSetaddressRx(rx_bd_p, (uintptr)&rx_frame);

    /* Enqueue to HW */
    status = FXmacBdRingToHw(&instance_p->rx_bd_queue.bdring, 1, rx_bd_p);

    if (status != FT_SUCCESS)
    {
        FXMAC_TEST_ERROR("FXmacBdRingToHw is error ");
        return;
    }
    FCacheDCacheFlushLine((uintptr)rx_bd_p);

    /*
     * Allocate, setup, and enqueue 1 TxBDs. The first BD will
     * describe the first 32 bytes of TxFrame and the rest of BDs
     * will describe the rest of the frame.
     *
     * The function below will allocate 1 adjacent BDs with Bd1Ptr
     * being set as the lead BD.
     */

    status = FXmacBdRingAlloc(&instance_p->tx_bd_queue.bdring, 1, &tx_bd_p);

    if (status != FT_SUCCESS)
    {
        FXMAC_TEST_ERROR("FXmacBdRingAlloc is error ");
        return;
    }

    FXmacBdSetaddressTx(tx_bd_p, (uintptr)&tx_frame);
    FXmacBdSetLength(tx_bd_p, tx_frame_len);
    FXmacBdClearTxUsed(tx_bd_p);
   
    FXmacBdSetLast(tx_bd_p);

    /* Enqueue to HW */
    status = FXmacBdRingToHw(&instance_p->tx_bd_queue.bdring, 1, tx_bd_p);

    if (status != FT_SUCCESS)
    {
        FXMAC_TEST_ERROR("FXmacBdRingToHw is error ");
        return;
    }
    FCacheDCacheFlushLine((uintptr)tx_bd_p);

    FXmacStart(instance_p);
    FXmacTransmit(instance_p);

    s32 cnt = 0;
    while (!frames_tx)
    {
        if(cnt++ > 10000)
        {
            FXMAC_TEST_ERROR("tx is timeout ");
            cnt = 0;
            break;
        }
    }

    if (FXmacBdRingFromHwTx(&instance_p->tx_bd_queue.bdring, 1, &tx_bd_p) == 0)
    {
        FXMAC_TEST_ERROR("FXmacBdRingAlloc is error ");
        return;
    }

    status = FXmacBdRingFree(&instance_p->tx_bd_queue.bdring, 1, tx_bd_p);

    if (status != FT_SUCCESS)
    {
        FXMAC_TEST_ERROR("FXmacBdRingFree is error ");
        return;
    }

    /*
     * Wait for Rx indication
     */
    while (!frames_rx)
    {
        if(cnt++ > 10000)
        {
            FXMAC_TEST_ERROR("rx is timeout ");
            cnt = 0;
            break;
        }
    }

    if (FXmacBdRingFromHwRx(&instance_p->rx_bd_queue.bdring, 1, &rx_bd_p) == 0)
    {
        FXMAC_TEST_ERROR("FXmacBdRingFromHwRx is error ");
        return;
    }

    rx_frlen = FXmacBdGetLength(rx_bd_p);

    if (rx_frlen != tx_frame_len)
    {
        FXMAC_TEST_ERROR("recive frame length is less");
        return;
    }

    status = FXmacBdRingFree(&instance_p->rx_bd_queue.bdring, 1, rx_bd_p);

    if (status != FT_SUCCESS)
    {
        FXMAC_TEST_ERROR("FXmacBdRingFree is error ");
        return;
    }

    FXmacStop(instance_p);
}

static void FXmacCmdUsage(void)
{
    f_printk("usage:\r\n");
    f_printk("    fxmac test\r\n");
    f_printk("        -- test \r\n");
}

static int FXmacCmdEntry(int argc, char *argv[])
{
    int ret = 0;

    if (argc < 2)
    {
        FXmacCmdUsage();
        return -1;
    }

    if (!strcmp(argv[1], "test"))
    {
        ret = FXmac_Init(&fxmac, 3);
        if (0 == ret)
            FXmacDmaSingleFrameIntrExample(&fxmac);
    }

    return ret;
}

SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), fxmac, FXmacCmdEntry, test fxmac driver);

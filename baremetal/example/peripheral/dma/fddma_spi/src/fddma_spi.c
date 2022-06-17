/*
 * Copyright : (C) 2022 Phytium Information Technology, Inc. 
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
 * FilePath: fddma_spi.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 08:24:52
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

/***************************** Include Files *********************************/
#include <string.h>

#include "ft_assert.h"
#include "ft_debug.h"
#include "parameters.h"
#include "interrupt.h"
#include "fsleep.h"
#include "cache.h"

#include "fpinctrl.h"
#include "fgpio.h"

#include "fddma_spi.h"
#include "fspim_ops.h"
#include "fspim_hw.h" /* to support spi DMA operations */
#include "fddma_hw.h" /* to get DMA low-level status */

/************************** Constant Definitions *****************************/
#define FDDMA_TX_RX_BUF_LEN     64

/**************************** Type Definitions *******************************/
typedef struct
{
    FDdmaChanConfig rx_chan_cfg;
    FDdmaChanConfig tx_chan_cfg;
} FSpimDdmaChanConfig;

typedef struct
{
    FDdmaChan rx_chan;
    FDdmaChan tx_chan;
} FSpimDdmaChan;

typedef struct
{
    FSpim *spim;
    FDdma *ddma;
    boolean poll; /* 轮询等待DMA传输完成 */
} FSpimDdma;

/************************** Variable Definitions *****************************/
static boolean init_ok = FALSE;
static FDdma ddmac;
static FDdmaConfig ddmac_config;
static FSpimDdma spim_ddma =
{
    .ddma = &ddmac,
    .spim = NULL,
    .poll = TRUE
};
static FSpimDdmaChan channels;
static FSpimDdmaChanConfig channel_cfgs;
static u32 tx_buf[FDDMA_TX_RX_BUF_LEN] __attribute__((aligned(FDDMA_DDR_ADDR_ALIGMENT))) = {0};
static u32 rx_buf[FDDMA_TX_RX_BUF_LEN] __attribute__((aligned(FDDMA_DDR_ADDR_ALIGMENT))) = {0};
static volatile boolean rx_dma_done = FALSE;

/***************** Macros (Inline Functions) Definitions *********************/
#define FDDMA_DEBUG_TAG "DDMA-SPIM"
#define FDDMA_ERROR(format, ...)   FT_DEBUG_PRINT_E(FDDMA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FDDMA_WARN(format, ...)    FT_DEBUG_PRINT_W(FDDMA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FDDMA_INFO(format, ...)    FT_DEBUG_PRINT_I(FDDMA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FDDMA_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FDDMA_DEBUG_TAG, format, ##__VA_ARGS__)


/************************** Function Prototypes ******************************/
/**
 * @name: FDdmaSetupInterrupt
 * @msg: 设置DDMA中断，绑定中断处理函数
 * @return {*}
 * @param {FDdma} *instance, DDMA实例
 */
static void FDdmaSetupInterrupt(FDdma *const instance)
{
	FASSERT(instance);
    FDdmaConfig *config = &instance->config;
    uintptr base_addr = config->base_addr;

    InterruptSetPriority(config->irq_num, config->irq_prority);

    /* register intr callback */
    InterruptInstall(config->irq_num, 
                     FDdmaIrqHandler, 
                     instance, 
                     NULL);

    /* enable ddma0 irq */
    InterruptUmask(config->irq_num);

    FDDMA_INFO("ddma interrupt setup done !!!");
    return;
}

/**
 * @name: FDdmaSpimSetupChannel
 * @msg: 设置DDMA的TX和RX通道
 * @return {int}
 * @param {FDdma} *instance, DDMA/SPIM实例
 */
static int FDdmaSpimSetupChannel(FSpimDdma *const instance, 
                                 FSpimDdmaChan *const chan, 
                                 const FSpimDdmaChanConfig *input_config)
{
    FASSERT(instance && input_config);
    FASSERT_MSG(((instance->ddma) && (instance->spim)), "ddma or spim instance not exitst");
    FError err = FT_SUCCESS;
    uintptr ddma_base_addr = instance->ddma->config.base_addr;
    u32 ddma_rx_chan_id = chan->rx_chan.config.id;
    u32 ddma_tx_chan_id = chan->tx_chan.config.id;

    if ((FT_COMPONENT_IS_READY != instance->ddma->is_ready) || 
        (FT_COMPONENT_IS_READY != instance->spim->is_ready))
    {
        FDDMA_ERROR("ddma or spim not ready");
        return FDDMA_OPS_INVALID_STATE;
    }

    err = FDdmaAllocateChan(instance->ddma, &(chan->rx_chan), &(input_config->rx_chan_cfg));
    if (FDDMA_SUCCESS != err)
    {
        FDDMA_ERROR("rx channel bind failed: 0x%x", err);
        return FDDMA_OPS_ALLOCATE_CHAN_FAILED;
    }

    err = FDdmaAllocateChan(instance->ddma, &(chan->tx_chan), &(input_config->tx_chan_cfg));
    if (FDDMA_SUCCESS != err)
    {
        FDDMA_ERROR("tx channel bind failed: 0x%x", err);
        return FDDMA_OPS_ALLOCATE_CHAN_FAILED;
    }

    err = FDdmaActiveChan(&(chan->tx_chan));
    if (FDDMA_SUCCESS != err)
    {
        FDDMA_ERROR("tx channel start failed: 0x%x", err);
        return FDDMA_OPS_START_CHAN_FAILED;
    }

    err = FDdmaActiveChan(&(chan->rx_chan));
    if (FDDMA_SUCCESS != err)
    {
        FDDMA_ERROR("rx channel start failed: 0x%x", err);
        return FDDMA_OPS_START_CHAN_FAILED;
    }

    err = FDdmaStart(instance->ddma);
    if (FDDMA_SUCCESS != err)
    {
        FDDMA_ERROR("start ddma failed: 0x%x", err);
        return FDDMA_OPS_START_DDMA_FAILED;
    }

    FDDMA_DEBUG("ctl(0x0): 0x%x", FDdmaReadReg(ddma_base_addr, FDDMA_CTL_OFFSET));
    FDDMA_DEBUG("chan_0_3(0x4): 0x%x", FDdmaReadReg(ddma_base_addr, FDDMA_CHAN_0_3_CFG_OFFSET));
    FDDMA_DEBUG("mask(0xc): 0x%x", FDdmaReadReg(ddma_base_addr, FDDMA_MASK_INTR_OFFSET));
    FDDMA_DEBUG("status(0x8): 0x%x", FDdmaReadReg(ddma_base_addr, FDDMA_STA_OFFSET));

    FDDMA_DEBUG("upper addr(0x40): 0x%x", FDdmaReadReg(ddma_base_addr, FDDMA_CHAN_DDR_UP_ADDR_OFFSET(ddma_rx_chan_id)));
    FDDMA_DEBUG("lower addr(0x44): 0x%x", FDdmaReadReg(ddma_base_addr, FDDMA_CHAN_DDR_LOW_ADDR_OFFSET(ddma_rx_chan_id)));
    FDDMA_DEBUG("dev addr(0x48): 0x%x", FDdmaReadReg(ddma_base_addr, FDDMA_CHAN_DEV_ADDR_OFFSET(ddma_rx_chan_id)));
    FDDMA_DEBUG("trans bytes(0x4c): 0x%x", FDdmaReadReg(ddma_base_addr, FDDMA_CHAN_TS_OFFSET(ddma_rx_chan_id)));
    FDDMA_DEBUG("chan ctl(0x58): 0x%x", FDdmaReadReg(ddma_base_addr, FDDMA_CHAN_CTL_OFFSET(ddma_rx_chan_id)));
    FDDMA_DEBUG("chan timeout(0x60): 0x%x", FDdmaReadReg(ddma_base_addr, FDDMA_CHAN_TIMEOUT_CNT_OFFSET(ddma_rx_chan_id)));
    
    FDDMA_DEBUG("upper addr(0x40 + 0x40): 0x%x", FDdmaReadReg(ddma_base_addr, FDDMA_CHAN_DDR_UP_ADDR_OFFSET(ddma_tx_chan_id)));
    FDDMA_DEBUG("lower addr(0x44 + 0x40): 0x%x", FDdmaReadReg(ddma_base_addr, FDDMA_CHAN_DDR_LOW_ADDR_OFFSET(ddma_tx_chan_id)));
    FDDMA_DEBUG("dev addr(0x48 + 0x40): 0x%x", FDdmaReadReg(ddma_base_addr, FDDMA_CHAN_DEV_ADDR_OFFSET(ddma_tx_chan_id)));
    FDDMA_DEBUG("trans bytes(0x4c + 0x40): 0x%x", FDdmaReadReg(ddma_base_addr, FDDMA_CHAN_TS_OFFSET(ddma_tx_chan_id)));
    FDDMA_DEBUG("chan ctl(0x58 + 0x40): 0x%x", FDdmaReadReg(ddma_base_addr, FDDMA_CHAN_CTL_OFFSET(ddma_tx_chan_id)));
    FDDMA_DEBUG("chan timeout(0x60 + 0x40): 0x%x", FDdmaReadReg(ddma_base_addr, FDDMA_CHAN_TIMEOUT_CNT_OFFSET(ddma_tx_chan_id)));

    return FDDMA_OPS_OK;
}

/**
 * @name: FDdmaSpimRevokeChannel
 * @msg: 删除DDMA的TX和RX通道
 * @return {int}
 */
static int FDdmaSpimRevokeChannel(FSpimDdma *const instance, 
                                  FSpimDdmaChan *const chan)
{
    FASSERT(instance && chan);
    FASSERT_MSG(((instance->ddma) && (instance->spim)), "ddma or spim instance not exitst");
    FError err = FT_SUCCESS;

    if ((FT_COMPONENT_IS_READY != instance->ddma->is_ready) || 
        (FT_COMPONENT_IS_READY != instance->spim->is_ready))
    {
        FDDMA_ERROR("ddma or spim not ready");
        return FDDMA_OPS_INVALID_STATE;
    }

    err = FDdmaDeactiveChan(&(chan->tx_chan));
    if (FDDMA_SUCCESS != err)
    {
        FDDMA_ERROR("tx channel stop failed: 0x%x", err);
        return FDDMA_OPS_STOP_CHAN_FAILED;
    }

    err = FDdmaDeactiveChan(&(chan->rx_chan));
    if (FDDMA_SUCCESS != err)
    {
        FDDMA_ERROR("rx channel stop failed: 0x%x", err);
        return FDDMA_OPS_STOP_CHAN_FAILED;
    }

    err = FDdmaStop(instance->ddma);
    if (FDDMA_SUCCESS != err)
    {
        FDDMA_ERROR("stop ddma failed: 0x%x", err);
        return FDDMA_OPS_STOP_DDMA_FAILED;
    }

    err = FDdmaDellocateChan(&(chan->rx_chan));
    if (FDDMA_SUCCESS != err)
    {
        FDDMA_ERROR("dellocate rx channel failed: 0x%x", err);
        return FDDMA_OPS_DELLOCATE_CHAN_FAILED;
    }

    err = FDdmaDellocateChan(&(chan->tx_chan));
    if (FDDMA_SUCCESS != err)
    {
        FDDMA_ERROR("dellocate tx channel failed: 0x%x", err);
        return FDDMA_OPS_DELLOCATE_CHAN_FAILED;
    }

    return FDDMA_OPS_OK;
}

/**
 * @name: FDdmaSpimWaitEndPoll
 * @msg: 轮询等待DMA传输完成
 * @return {int}
 */
static int FDdmaSpimWaitEndPoll(void)
{
    int ret = FSPIM_OPS_OK;
    FError err = FSPIM_SUCCESS;    
    FSpim *spim_p = spim_ddma.spim;
    FDdma *ddma_p = spim_ddma.ddma;
    uintptr spi_base_addr = spim_p->config.base_addr;
    uintptr ddma_base_addr = ddma_p->config.base_addr;
    FDdmaChanIndex tx_chan_id = channels.tx_chan.config.id;
    FDdmaChanIndex rx_chan_id = channels.rx_chan.config.id;    
    u32 spi_status, ddma_status;
    int timeout;

    /* wait until spi bus not busy */
    timeout = 1000;
    do
    {
        spi_status = FSpimGetStatus(spi_base_addr);
        if (FSPIM_SR_RFNE & spi_status) /* rx fifo not empty */
        {
            FDDMA_INFO("start rx ...");
        }

        if (--timeout < 0)
            break;

        fsleep_microsec(10);
    } while (FSPIM_SR_BUSY & spi_status); /* wait until spim not busy and tx done */

    if (timeout <= 0)
    {
        FDDMA_ERROR("wait tx done timeout !!!, status: 0x%x", FSpimGetStatus(spi_base_addr));
        return FDDMA_OPS_SPI_TRANS_TIMEOUT;
    }

    /* wait until tx channel acked */
    timeout = 1000;
    do
    {
        ddma_status = FDdmaReadStatus(ddma_base_addr); /* wait for tx DMA ack */
        if (--timeout < 0)
            break;

        fsleep_microsec(10);
    } while (!(ddma_status & FDDMA_STA_CHAN_REQ_DONE(tx_chan_id)));
    
    if (timeout <= 0)
    {
        FDDMA_ERROR("wait tx ack timeout !!!, status: 0x%x", FDdmaReadStatus(ddma_base_addr));
        return FDDMA_OPS_SPI_TRANS_TIMEOUT;
    }

    FDDMA_INFO("tx done ...");

    /* wait until rx channel acked */
    timeout = 1000;
    do
    {
        ddma_status = FDdmaReadStatus(ddma_base_addr); /* wait for rx DMA ack */
        if (--timeout < 0)
            break;

        fsleep_microsec(10);
    } while (!(ddma_status & FDDMA_STA_CHAN_REQ_DONE(rx_chan_id)));

    if (timeout <= 0)
    {
        FDDMA_ERROR("wait rx ack timeout !!!, status: 0x%x", FDdmaReadStatus(ddma_base_addr));
        return FDDMA_OPS_SPI_TRANS_TIMEOUT;
    }

    FDDMA_INFO("rx done ...");

    return ret;
}

void FDdmaSpimRxDMADone(FDdmaChan *const dma_chan, void *arg)
{
    FASSERT(dma_chan);

    FDDMA_INFO("rx done ...");
    rx_dma_done = TRUE;

    return;
}

static int FDdmaSpimTxRx(void)
{
    int ret = FSPIM_OPS_OK;
    FSpim *spim_p = spim_ddma.spim;
    FDdma *ddma_p = spim_ddma.ddma;
    FDdmaChanIndex tx_chan_id = channels.tx_chan.config.id;
    FDdmaChanIndex rx_chan_id = channels.rx_chan.config.id;
    FError err = FSPIM_SUCCESS;
    int timeout = 1000;

    if (FALSE == spim_ddma.poll)
    {
        /* register tx DMA req done handler */
        rx_dma_done = FALSE;
        FDdmaRegisterChanEvtHandler(&channels.rx_chan, FDDMA_CHAN_EVT_REQ_DONE,
                                    FDdmaSpimRxDMADone, NULL);
    }

    FSpimSetCs(FSPIM_CS_ON);

    FDDMA_INFO("start tx bytes ...");
    err = FSpimStartDMATransfer(spim_p, TRUE, TRUE);
    fsleep_millisec(10);
    if (FSPIM_SUCCESS != err)
    {
        ret = FSPIM_OPS_TRANS_FAILED;
        return ret;
    }

    if (spim_ddma.poll)
    {
        /* wait in poll mode */
        ret = FDdmaSpimWaitEndPoll();
    }
    else
    {
        /* wait in interrupt mode until tx and rx all finished or timeout */
        while (FALSE == rx_dma_done)
        {
            if (--timeout <= 0)
                break;

            fsleep_millisec(1);
        }

        if (0 >= timeout)
        {
            FDDMA_ERROR("wait dma end timeout %d !!!, status: 0x%x", timeout, 
                        FDdmaReadStatus(ddma_p->config.base_addr));
            ret = FSPIM_OPS_TRANS_TIMEOUT;
        }
    }

    FSpimSetCs(FSPIM_CS_OFF);
    return ret;
}

int FDdmaSpimLoopback(FDdmaChanIndex tx_chan, FDdmaChanIndex rx_chan, u32 bytes, boolean poll)
{
    FError err = FT_SUCCESS;
    int ret = FDDMA_OPS_OK;

    if (TRUE == init_ok)
    {
        return FDDMA_OPS_INVALID_STATE;
    }

    memset(rx_buf, 0, sizeof(rx_buf));

    for (u32 loop = 0; loop < FDDMA_TX_RX_BUF_LEN; loop++)
    {
        tx_buf[loop] = loop + 1;
    }

    FCacheDCacheInvalidate();
    printf("before loopback ..... \r\n");
    printf("tx buf ===> \r\n");
    FtDumpHexByte((u8 *)tx_buf, bytes);
    printf("rx buf <=== \r\n");
    FtDumpHexByte((u8 *)rx_buf, bytes);

    if (FSPIM_OPS_OK != FSpimOpsInit(FSPI0_ID, FALSE, TRUE))
    {
        FDDMA_ERROR("init spi-%d failed !!!", FSPI0_ID);
        return FDDMA_OPS_INIT_SPI_FAILED;
    }

    spim_ddma.spim = FSpimOpsGetInstance();
    spim_ddma.poll = poll;
    FDDMA_INFO("spim@0x%x, ddma@0x%x, mode: %s", spim_ddma.spim, spim_ddma.ddma, 
              (spim_ddma.poll) ? "poll" : "interrupt");
    FASSERT(NULL != spim_ddma.spim);
    FASSERT(NULL != spim_ddma.ddma);

    ddmac_config = *FDdmaLookupConfig(FDDMA0_ID);
    ddmac_config.irq_prority = IRQ_PRIORITY_VALUE_0;
    err = FDdmaCfgInitialization(spim_ddma.ddma, &ddmac_config);
    if (FDDMA_SUCCESS != err)
    {
        FDDMA_ERROR("init ddma-%d failed, err: 0x%x !!!", FDDMA0_ID, err);
        return FDDMA_OPS_INIT_DDMA_FAILED;
    }

    if (FALSE == spim_ddma.poll)
    {
        FDdmaSetupInterrupt(spim_ddma.ddma);
    }

    memset(&channels, 0, sizeof(channels));
    memset(&channel_cfgs, 0, sizeof(channel_cfgs));

    channel_cfgs.tx_chan_cfg.id = tx_chan;
    channel_cfgs.tx_chan_cfg.slave_id = FDDMA0_SPIM0_TX_SLAVE_ID;
    channel_cfgs.tx_chan_cfg.ddr_addr = (uintptr)(void *)tx_buf;
    channel_cfgs.tx_chan_cfg.dev_addr = FSPI0_BASE + FSPIM_DR_OFFSET; /* spi-0 fifo */
    channel_cfgs.tx_chan_cfg.req_mode = FDDMA_CHAN_REQ_TX;
    channel_cfgs.tx_chan_cfg.timeout = 0xffff;
    channel_cfgs.tx_chan_cfg.trans_len = bytes;

    FDDMA_INFO("tx channel: %d, slave id: %d, ddr: 0x%x, dev: 0x%x, req mode: %s, trans len: %d",
                channel_cfgs.tx_chan_cfg.id,
                channel_cfgs.tx_chan_cfg.slave_id,
                channel_cfgs.tx_chan_cfg.ddr_addr,
                channel_cfgs.tx_chan_cfg.dev_addr,
                (FDDMA_CHAN_REQ_TX == channel_cfgs.tx_chan_cfg.req_mode) ? "mem=>dev" : "dev=>mem",
                channel_cfgs.tx_chan_cfg.trans_len);

    channel_cfgs.rx_chan_cfg.id = rx_chan;
    channel_cfgs.rx_chan_cfg.slave_id = FDDMA0_SPIM0_RX_SLAVE_ID;
    channel_cfgs.rx_chan_cfg.ddr_addr = (uintptr)(void *)rx_buf;
    channel_cfgs.rx_chan_cfg.dev_addr = FSPI0_BASE + FSPIM_DR_OFFSET; /* spi-0 fifo */
    channel_cfgs.rx_chan_cfg.req_mode = FDDMA_CHAN_REQ_RX;
    channel_cfgs.rx_chan_cfg.timeout = 0xffff;
    channel_cfgs.rx_chan_cfg.trans_len = bytes;

    FDDMA_INFO("rx channel: %d, slave id: %d, ddr: 0x%x, dev: 0x%x, req mode: %s, trans len: %d",
                channel_cfgs.rx_chan_cfg.id,
                channel_cfgs.rx_chan_cfg.slave_id,
                channel_cfgs.rx_chan_cfg.ddr_addr,
                channel_cfgs.rx_chan_cfg.dev_addr,
                (FDDMA_CHAN_REQ_TX == channel_cfgs.rx_chan_cfg.req_mode) ? "mem=>dev" : "dev=>mem",
                channel_cfgs.rx_chan_cfg.trans_len);

    ret = FDdmaSpimSetupChannel(&spim_ddma, &channels, &channel_cfgs);
    if (FDDMA_OPS_OK != ret)
    {
        return ret;
    }

    (void)FDdmaSpimTxRx();

    fsleep_millisec(10);

    FCacheDCacheInvalidate();
    printf("after loopback ..... \r\n");
    printf("tx buf ===> \r\n");
    FtDumpHexByte((u8 *)tx_buf, bytes);
    printf("rx buf <=== \r\n");
    FtDumpHexByte((u8 *)rx_buf, bytes);

    for (u32 loop = 0; loop < bytes / sizeof(u32); loop++)
    {
        if (tx_buf[loop] != rx_buf[loop])
        {
            FDDMA_ERROR("loopback test failed !!!");
            ret = FDDMA_OPS_SPI_TEST_FAILED;
            goto err_exit;
        }
    }

    printf("loopback test successful !!!\r\n");

err_exit:
    if (FALSE == spim_ddma.poll)
    {
        /* disable ddma0 irq */
        InterruptMask(spim_ddma.ddma->config.irq_num);        
    }
    FDdmaSpimRevokeChannel(&spim_ddma, &channels);
    (void)FSpimOpsDeInit();
    FDdmaDeInitialization(spim_ddma.ddma);
    return ret;
}

int FDdmaSpimTxRxSeq(u32 trans_byte)
{
    uintptr spi0_base_addr = FSPI0_BASE;
    uintptr ddma0_base_addr = FDDMA0_BASE_ADDR;
    u32 spi0_status, ddma0_status;
    
    static FGpioPinIndex cs_pin =
    {
        .port = FGPIO_PORT_A,
        .pin = FGPIO_PIN_5
    }; /* gpio1_porta_5 */
    static FGpio gpio;

    FASSERT_MSG((0x28003000 == ddma0_base_addr), "invalid ddma0 base 0x%x", ddma0_base_addr);
    FASSERT_MSG((0x2803A000 == spi0_base_addr), "invalid spi0 base 0x%x", ddma0_base_addr);

    static u32 rx_run_buf[256] __attribute__((aligned(1024))) = {0};
    static u32 tx_run_buf[256] __attribute__((aligned(1024))) = {0};

    for (u32 loop = 0; loop < 256; loop++)
    {
        rx_run_buf[loop] = 0;
        tx_run_buf[loop] = loop + 1;
    }

    FGpioConfig input_cfg = *FGpioLookupConfig(FGPIO_ID_1);
    FGpio *gpio_p = &gpio;

    cs_pin.port = FGPIO_PORT_B;
    cs_pin.pin = FGPIO_PIN_1;
    FPinSetFunc(FIOPAD_U49_PAD, FPIN_FUNC3);

    FPinSetFunc(FIOPAD_W51_PAD, FPIN_FUNC2); /* sclk */
    FPinSetFunc(FIOPAD_W49_PAD, FPIN_FUNC2); /* txd */
    FPinSetFunc(FIOPAD_U51_PAD, FPIN_FUNC2); /* rxd */

    memset(gpio_p, 0, sizeof(*gpio_p));

    (void)FGpioCfgInitialize(gpio_p, &input_cfg);
    FGpioSetDirection(gpio_p, cs_pin, FGPIO_DIR_OUTPUT);

    FtOut32(spi0_base_addr + 0x4c, 0); /* disable spi0 DMA */
    FtOut32(ddma0_base_addr + 0x0, 0); /* disable ddma0 */

    u32 rx_chan = 1;
    u32 tx_chan = 0;
    u32 rx_slave_id = 19;
    u32 tx_slave_id = 6;

    FtOut32(ddma0_base_addr + 0x4, FDDMA_CHAN_0_3_SEL_EN(tx_chan) | FDDMA_CHAN_0_3_SEL(tx_chan, tx_slave_id) |
                                   FDDMA_CHAN_0_3_SEL_EN(rx_chan) | FDDMA_CHAN_0_3_SEL(rx_chan, rx_slave_id) );
    FtOut32(ddma0_base_addr + 0xc, 0); /* disable all chan intr */

    FCacheDCacheInvalidate();
    printf("tx buf ...\r\n");
    FtDumpHexByte((u8 *)tx_run_buf, trans_byte);
    printf("rx buf ...\r\n");
    FtDumpHexByte((u8 *)rx_run_buf, trans_byte);

    /* tx */
    FtOut32(ddma0_base_addr + 0x40, 0); /* upper addr */
    FtOut32(ddma0_base_addr + 0x44, (u32)(uintptr)tx_run_buf); /* lower addr */
    FtOut32(ddma0_base_addr + 0x48, (u32)(spi0_base_addr + 0x60));
    FtOut32(ddma0_base_addr + 0x4c, trans_byte); /* 4 * n bytes */
    FtOut32(ddma0_base_addr + 0x58, 1); /* enable chan */
    FtOut32(ddma0_base_addr + 0x60, 0xffff); /* set timeout */

    /* rx */
    FtOut32(ddma0_base_addr + 0x40 + 0x40, 0); /* upper addr */
    FtOut32(ddma0_base_addr + 0x44 + 0x40, (u32)(uintptr)rx_run_buf); /* lower addr */
    FtOut32(ddma0_base_addr + 0x48 + 0x40, (u32)(spi0_base_addr + 0x60));
    FtOut32(ddma0_base_addr + 0x4c + 0x40, trans_byte); /* 4 * n bytes */
    FtOut32(ddma0_base_addr + 0x58 + 0x40, 5); /* enable chan */
    FtOut32(ddma0_base_addr + 0x60 + 0x40, 0xffff); /* set timeout */

    FtOut32(ddma0_base_addr + 0x0, 1); /* enable ddma0 */

    FtOut32(spi0_base_addr + 0x8, 0); /* disable spi0 */
    FtOut32(spi0_base_addr + 0x0, 0x74c7); /* set trans and recv */
    FtOut32(spi0_base_addr + 0x4, 0x3); /* dfs */
    FtOut32(spi0_base_addr + 0x14, 0xf); /* divider */

    FtOut32(spi0_base_addr + 0x1c, 0x8); /* rx fifo threshold */
    FtOut32(spi0_base_addr + 0x18, 0x8); /* tx fifo threshold */
    FtOut32(spi0_base_addr + 0x50, 0x10); /* tx level */
    FtOut32(spi0_base_addr + 0x54, 0xf); /* rx level */

    FDDMA_INFO("start tx...");
    FGpioSetOutputValue(gpio_p, cs_pin, FGPIO_PIN_LOW);

    FtOut32(spi0_base_addr + 0x8, 1); /* enable spim0 */
    FtOut32(spi0_base_addr + 0x4c, 0x3); /* enable dma tx */
    FtOut32(spi0_base_addr + 0x10, 1); /* start up */

    fsleep_millisec(10);

    do
    {
        spi0_status = FtIn32(spi0_base_addr + 0x28);
        if (spi0_status & BIT(3))
        {
            FDDMA_INFO("start rx...");
            //FtOut32(spi0_base_addr + 0x4c, 0x3); /* enable dma tx and rx */
        }
    } while (spi0_status & BIT(0));

    ddma0_status = FtIn32(ddma0_base_addr + 0x8);
    while (0 == (ddma0_status & FDDMA_STA_CHAN_REQ_DONE(tx_chan)))
    {
        ddma0_status = FtIn32(ddma0_base_addr + 0x8);
    }

    FDDMA_INFO("tx done...");

    ddma0_status = FtIn32(ddma0_base_addr + 0x8);
    while (0 == (ddma0_status & FDDMA_STA_CHAN_REQ_DONE(rx_chan)))
    {
        ddma0_status = FtIn32(ddma0_base_addr + 0x8);
    }

    FDDMA_INFO("rx done...");

    FGpioSetOutputValue(gpio_p, cs_pin, FGPIO_PIN_HIGH);

    FCacheDCacheInvalidate();
    printf("tx buf ...\r\n");
    FtDumpHexByte((u8 *)tx_run_buf, trans_byte);
    printf("rx buf ...\r\n");
    FtDumpHexByte((u8 *)rx_run_buf, trans_byte);    

    return 0;
}
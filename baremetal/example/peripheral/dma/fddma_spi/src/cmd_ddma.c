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
 * FilePath: cmd_ddma.c
 * Date: 2022-03-30 13:42:53
 * LastEditTime: 2022-03-30 13:42:54
 * Description:  This files is for
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
/***************************** Include Files *********************************/
#include <string.h>
#include <stdio.h>
#include "strto.h"
#include "fkernel.h"

#include "fassert.h"
#include "fdebug.h"
#include "fparameters.h"
#include "finterrupt.h"
#include "fsleep.h"
#include "fcache.h"
#include "fcpu_info.h"

#include "fpinctrl.h"

#include "../src/shell.h"
#include "fspim_ddma.h"

/************************** Constant Definitions *****************************/
#define FDDMA_TX_RX_BUF_LEN     64

enum
{
    FDDMA_OPS_OK = 0,
    FDDMA_OPS_INVALID_STATE,
    FDDMA_OPS_INIT_SPI_FAILED,
    FDDMA_OPS_INIT_DDMA_FAILED,
    FDDMA_OPS_ALLOCATE_CHAN_FAILED,
    FDDMA_OPS_START_CHAN_FAILED,
    FDDMA_OPS_START_DDMA_FAILED,
    FDDMA_OPS_DELLOCATE_CHAN_FAILED,
    FDDMA_OPS_STOP_DDMA_FAILED,
    FDDMA_OPS_STOP_CHAN_FAILED,
    FDDMA_OPS_SPI_TRANS_FAILED,
    FDDMA_OPS_SPI_TRANS_TIMEOUT,
    FDDMA_OPS_SPI_TEST_FAILED,
};
/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/
#define FDDMA_DEBUG_TAG "DDMA-CMD"
#define FDDMA_ERROR(format, ...)   FT_DEBUG_PRINT_E(FDDMA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FDDMA_WARN(format, ...)    FT_DEBUG_PRINT_W(FDDMA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FDDMA_INFO(format, ...)    FT_DEBUG_PRINT_I(FDDMA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FDDMA_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FDDMA_DEBUG_TAG, format, ##__VA_ARGS__)

/************************** Function Prototypes ******************************/

/************************** Variable Definitions *****************************/
static u32 tx_buf[FDDMA_TX_RX_BUF_LEN] __attribute__((aligned(FDDMA_DDR_ADDR_ALIGMENT))) = {0};
static u32 rx_buf[FDDMA_TX_RX_BUF_LEN] __attribute__((aligned(FDDMA_DDR_ADDR_ALIGMENT))) = {0};
static FSpimConfig spim_config;
static FDdmaConfig ddmac_config;
static FDdma ddmac;
static FSpim spim;
static FSpimDDMA spim_ddma =
{
    .ddma = &ddmac,
    .spim = &spim,
};
static volatile boolean rx_dma_done = FALSE;

/*****************************************************************************/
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
    u32 cpu_id = 0;

    GetCpuId(&cpu_id);
    InterruptSetTargetCpus(config->irq_num, cpu_id);
    InterruptSetPriority(config->irq_num, config->irq_prority);

    /* register intr callback */
    InterruptInstall(config->irq_num,
                     FDdmaIrqHandler,
                     instance,
                     NULL);

    /* enable ddma0 irq */
    InterruptUmask(config->irq_num);

    FDDMA_INFO("The Ddma interrupt setup is complete !!!");
    return;
}

static void FDdmaSpimRxDMADone(FDdmaChan *const dma_chan, void *arg)
{
    FASSERT(dma_chan);

    FDDMA_INFO("Acceptance done");
    rx_dma_done = TRUE;

    return;
}

static int FDdmaSpimTxRx(void)
{
    int ret = FDDMA_OPS_OK;
    FSpim *spim_p = spim_ddma.spim;
    FDdma *ddma_p = spim_ddma.ddma;
    FDdmaChanIndex tx_chan_id = spim_ddma.tx_chan.config.id;
    FDdmaChanIndex rx_chan_id = spim_ddma.rx_chan.config.id;
    FError err = FSPIM_SUCCESS;
    int timeout = 1000;

    /* register tx DMA req done handler */
    rx_dma_done = FALSE;
    FDdmaRegisterChanEvtHandler(&spim_ddma.rx_chan, FDDMA_CHAN_EVT_REQ_DONE,
                                FDdmaSpimRxDMADone, NULL);

    FSpimSetChipSelection(spim_p, TRUE);

    FDDMA_INFO("Data transfer starts");
    err = FSpimStartDMATransfer(&spim_ddma, TRUE, TRUE);
    if (FSPIM_SUCCESS != err)
    {
        ret = FDDMA_OPS_SPI_TRANS_FAILED;
        goto err_exit;
    }

    /* wait in interrupt mode until tx and rx all finished or timeout */
    while (FALSE == rx_dma_done)
    {
        if (--timeout <= 0)
        {
            break;
        }

        fsleep_millisec(1);
    }

    if (0 >= timeout)
    {
        FDDMA_ERROR("Time out for dma to end %d !!!", timeout);
        FDdmaDumpRegisters(spim_ddma.ddma->config.base_addr);
        FDdmaDumpChanRegisters(spim_ddma.ddma->config.base_addr, rx_chan_id);
        FDdmaDumpChanRegisters(spim_ddma.ddma->config.base_addr, tx_chan_id);
        ret = FDDMA_OPS_SPI_TRANS_TIMEOUT;
    }

err_exit:
    FSpimSetChipSelection(spim_p, FALSE);
    return ret;
}

static int FDdmaSpimLoopback(u32 spi_id, FDdmaChanIndex tx_chan_idx, FDdmaChanIndex rx_chan_idx, u32 bytes)
{
    FError err = FT_SUCCESS;
    int ret = FDDMA_OPS_OK;
    const u32 ddma_id = FDDMA0_ID; /* spi use ddma0 only */

    memset(rx_buf, 0, sizeof(rx_buf));

    for (u32 loop = 0; loop < FDDMA_TX_RX_BUF_LEN; loop++)
    {
        tx_buf[loop] = loop + 1;
    }

    FCacheDCacheInvalidateRange((uintptr)tx_buf, bytes);
    FCacheDCacheInvalidateRange((uintptr)rx_buf, bytes);

    printf("Before the loopback test \r\n");
    printf("tx buf ===> \r\n");
    FtDumpHexByte((u8 *)tx_buf, bytes);
    printf("rx buf <=== \r\n");
    FtDumpHexByte((u8 *)rx_buf, bytes);

#ifndef CONFIG_BOARD_TYPE_DEMO
    FIOPadSetSpimMux(spi_id); /* set pin mux for test board */
#endif

    spim_config = *FSpimLookupConfig(spi_id);
    spim_config.slave_dev_id = FSPIM_SLAVE_DEV_0;
    spim_config.cpha = FSPIM_CPHA_2_EDGE;
    spim_config.cpol = FSPIM_CPOL_LOW;
    spim_config.n_bytes = 1;
    spim_config.en_test = FALSE;
    spim_config.en_dma = TRUE;
    err = FSpimCfgInitialize(spim_ddma.spim, &spim_config);
    if (FSPIM_SUCCESS != err)
    {
        FDDMA_ERROR("Failed to initialize spi-%d err code: 0x%x !!!", spi_id, err);
        return FDDMA_OPS_INIT_SPI_FAILED;
    }

    uintptr spi_base = spim_ddma.spim->config.base_addr;

    ddmac_config = *FDdmaLookupConfig(ddma_id);
    ddmac_config.irq_prority = IRQ_PRIORITY_VALUE_0;
    err = FDdmaCfgInitialization(spim_ddma.ddma, &ddmac_config);
    if (FDDMA_SUCCESS != err)
    {
        FDDMA_ERROR("Failed to initialize ddma-%d, err code: 0x%x !!!", ddma_id, err);
        return FDDMA_OPS_INIT_DDMA_FAILED;
    }

    memset(&spim_ddma.rx_chan, 0, sizeof(spim_ddma.rx_chan));
    memset(&spim_ddma.tx_chan, 0, sizeof(spim_ddma.tx_chan));

    FDdmaSetupInterrupt(spim_ddma.ddma);

    err = FSpimSetupRxDMAChannel(&spim_ddma, rx_chan_idx, (void *)rx_buf, bytes);
    if (FDDMA_SUCCESS != err)
    {
        FDDMA_ERROR("Failed to set rx chan-%d, err code: 0x%x !!!", rx_chan_idx, err);
        return FDDMA_OPS_ALLOCATE_CHAN_FAILED;
    }

    err = FSpimSetupTxDMAChannel(&spim_ddma, tx_chan_idx, (void *)tx_buf, bytes);
    if (FDDMA_SUCCESS != err)
    {
        FDDMA_ERROR("Failed to set tx chan-%d, err code: 0x%x !!!", tx_chan_idx, err);
        return FDDMA_OPS_ALLOCATE_CHAN_FAILED;
    }

    ret = FDdmaSpimTxRx();
    if (FDDMA_OPS_OK != ret)
    {
        return ret;
    }

    FCacheDCacheInvalidateRange((uintptr)tx_buf, bytes);
    FCacheDCacheInvalidateRange((uintptr)rx_buf, bytes);
    printf("After the loopback test ..... \r\n");
    printf("tx buf ===> \r\n");
    FtDumpHexByte((u8 *)tx_buf, bytes);
    printf("rx buf <=== \r\n");
    FtDumpHexByte((u8 *)rx_buf, bytes);

    for (u32 loop = 0; loop < bytes / sizeof(u32); loop++)
    {
        if (tx_buf[loop] != rx_buf[loop])
        {
            ret = FDDMA_OPS_SPI_TEST_FAILED;
            break;
        }
    }

    if (FDDMA_OPS_OK == ret)
    {
        printf("The loopback test succeeded !!!\r\n");
    }
    else
    {
        FDDMA_ERROR("The loopback test failed !!!");
    }

    /* disable ddma0 irq */
    InterruptMask(spim_ddma.ddma->config.irq_num);
    FSpimStopDMATransfer(&spim_ddma);
    FSpimRevokeRxDMAChannel(&spim_ddma);
    FSpimRevokeTxDMAChannel(&spim_ddma);
    FSpimDeInitialize(spim_ddma.spim);
    FDdmaDeInitialization(spim_ddma.ddma);
    return ret;
}

static void FDdmaCmdUsage()
{
    printf("usage:\r\n");
    printf("    ddma spi-loopback <rx channel> <tx channel> <bytes> <intr>\r\n");
    printf("        -- ddma spi loopback test, data will be transferred from 'tx' to 'rx' channel\r\n");
    printf("           <rx channel>: 0 ~ 7\r\n");
    printf("           <tx channel>: 0 ~ 7\r\n");
    printf("           <bytes>: 0 ~ 64\r\n");
    printf("           <intr>: 1 = wait end in interrupt\r\n");
}

static int FDdmaCmdEntry(int argc, char *argv[])
{
    int ret = 0;

    if (argc < 2)
    {
        FDdmaCmdUsage();
        return -1;
    }

    if (!strcmp(argv[1], "spi-loopback"))
    {
        u32 rx_chan = 0;
        u32 tx_chan = 1;
        u32 bytes = 32;
        u32 spi_id = FSPI2_ID;

        if (argc >= 3)
        {
            spi_id = (u32)simple_strtoul(argv[2], NULL, 10);
        }

        if (argc >= 4)
        {
            rx_chan = (u32)simple_strtoul(argv[3], NULL, 10);
        }

        if (argc >= 5)
        {
            tx_chan = (u32)simple_strtoul(argv[4], NULL, 10);
        }

        if (argc >= 6)
        {
            bytes = (u32)simple_strtoul(argv[5], NULL, 10);
        }

        ret = FDdmaSpimLoopback(spi_id, tx_chan, rx_chan, bytes);
    }

    return ret;
}

SHELL_EXPORT_EXIT_MSG(ddma) =
{
    {0, "success"},
    {-1, "Not enough input parameters"},
    {FDDMA_OPS_INVALID_STATE, "Invalid state"},
    {FDDMA_OPS_INIT_SPI_FAILED, "Failed to initialize spi"},
    {FDDMA_OPS_INIT_DDMA_FAILED, "Failed to initialize ddma"},
    {FDDMA_OPS_ALLOCATE_CHAN_FAILED, "Failed channel allocation"},
    {FDDMA_OPS_START_DDMA_FAILED, "Failed to start ddma"},
    {FDDMA_OPS_START_CHAN_FAILED, "Failed to start the ddma channel"},
    {FDDMA_OPS_DELLOCATE_CHAN_FAILED, "deallocate channel failed"},
    {FDDMA_OPS_STOP_DDMA_FAILED, "Failed to release channel"},
    {FDDMA_OPS_STOP_DDMA_FAILED, "Failure to stop the ddma channel"},
    {FDDMA_OPS_SPI_TRANS_FAILED, "Spi transmission failure"},
    {FDDMA_OPS_SPI_TRANS_TIMEOUT, "Spi transmission timeout"},
    {FDDMA_OPS_SPI_TEST_FAILED, "The loopback test failed"}
};

SHELL_EXPORT_CMD_MSG(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), ddma, FDdmaCmdEntry, test ddma driver);
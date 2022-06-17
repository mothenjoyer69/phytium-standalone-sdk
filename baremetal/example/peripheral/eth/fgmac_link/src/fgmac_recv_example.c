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
 * FilePath: fgmac_recv_example.c
 * Date: 2022-02-10 14:53:41
 * LastEditTime: 2022-02-17 17:40:14
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */


#include <string.h>
#include "parameters.h"
#include "ft_debug.h"
#include "fsleep.h"

#include "interrupt.h"

#include "fgmac.h"
#include "fgmac_phy.h"
#include "fgmac_hw.h"
#include "fgamc_recv_example.h"

#define FGMAC_DEBUG_TAG "FGMAC-RX"
#define FGMAC_ERROR(format, ...)   FT_DEBUG_PRINT_E(FGMAC_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGMAC_WARN(format, ...)    FT_DEBUG_PRINT_W(FGMAC_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGMAC_INFO(format, ...)    FT_DEBUG_PRINT_I(FGMAC_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGMAC_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FGMAC_DEBUG_TAG, format, ##__VA_ARGS__)

static FGmac gmac;
static FGmacConfig gmac_config;
static const u32 gmac_instance_id = GMAC_INSTANCE_0;
static boolean rx_data_flag = FALSE;

/* align buf and descriptor by 128 */
#define FGMAC_RX_DESCNUM         16U
#define FGMAC_TX_DESCNUM         16U
static u8 tx_buf[FGMAC_TX_DESCNUM * GMAC_MAX_PACKET_SIZE] __aligned(GMAC_DMA_MIN_ALIGN);
static u8 rx_buf[FGMAC_RX_DESCNUM * GMAC_MAX_PACKET_SIZE] __aligned(GMAC_DMA_MIN_ALIGN);
static volatile FGmacDmaDesc tx_desc[FGMAC_TX_DESCNUM] __aligned(GMAC_DMA_MIN_ALIGN);
static volatile FGmacDmaDesc rx_desc[FGMAC_RX_DESCNUM] __aligned(GMAC_DMA_MIN_ALIGN);

void EthLinkInternalProbe(uintptr base_addr);

static void EthLinkPhyStatusChecker(void *param)
{
    FASSERT(param != NULL);
    FGmac *instance_p = (FGmac *)param;
    uintptr base_addr = instance_p->config.base_addr;

    u32 phy_status = FGMAC_READ_REG32(base_addr, FGMAC_MAC_PHY_STATUS);
    
    if (FGMAC_RGSMIIIS_LNKSTS_UP == (FGMAC_RGSMIIIS_LNKSTS & phy_status))
    {
        FGMAC_INFO("EthLinkPhyStatusChecker link is up");
        FGmacPhyCfgInitialize(instance_p);
    }
    else
    {
        FGMAC_INFO("EthLinkPhyStatusChecker link is down");
    }

    return;
}

static void EthLinkDmaErrChecker(void *param)
{
    FASSERT(param != NULL);
    FGmac *instance_p = (FGmac *)param;
    uintptr base_addr = instance_p->config.base_addr;

    u32 reg_val = FGMAC_READ_REG32(base_addr, FGMAC_DMA_INTR_OFFSET);
    u32 status  = FGMAC_READ_REG32(base_addr, FGMAC_DMA_STATUS_OFFSET);

    if ((FGMAC_DMA_STATUS_TPS & status) && (FGMAC_DMA_INTR_ENA_TSE & reg_val))
    {
        FGMAC_ERROR("Transmit process stopped");
    }

    if ((FGMAC_DMA_STATUS_TU & status) && (FGMAC_DMA_INTR_ENA_TUE & reg_val))
    {
        FGMAC_ERROR("Transmit Buffer Unavailable");
    }

    if ((FGMAC_DMA_STATUS_TJT & status) && (FGMAC_DMA_INTR_ENA_THE & reg_val))
    {
        FGMAC_ERROR("Transmit Jabber Timeout");
    }

    if ((FGMAC_DMA_STATUS_OVF & status) && (FGMAC_DMA_INTR_ENA_OVE & reg_val))
    {
        FGMAC_ERROR("Receive Overflow");
    }

    if ((FGMAC_DMA_STATUS_UNF & status) && (FGMAC_DMA_INTR_ENA_UNE & reg_val))
    {
        FGMAC_ERROR("Transmit Underflow");
    }

    if ((FGMAC_DMA_STATUS_RU & status) && (FGMAC_DMA_INTR_ENA_RUE & reg_val))
    {
        FGMAC_ERROR("Receive Buffer Unavailable");
    }

    if ((FGMAC_DMA_STATUS_RPS & status) && (FGMAC_DMA_INTR_ENA_RSE & reg_val))
    {
        FGMAC_ERROR("Receive Process Stopped");
    }

    if ((FGMAC_DMA_STATUS_RWT & status) && (FGMAC_DMA_INTR_ENA_RWE & reg_val))
    {
        FGMAC_ERROR("Receive Watchdog Timeout");
    }

    if ((FGMAC_DMA_STATUS_ETI & status) && (FGMAC_DMA_INTR_ENA_ETE & reg_val))
    {
        FGMAC_ERROR("Early Transmit Interrupt");
    }

    if ((FGMAC_DMA_STATUS_FBI & status) && (FGMAC_DMA_INTR_ENA_FBE & reg_val))
    {
        FGMAC_ERROR("Fatal Bus Error");
    }

    return;
}

void EthLinkStatusChecker(void *param)
{
    FASSERT(param);
    FGmac *instance_p = (FGmac *)param;
    uintptr base_addr = instance_p->config.base_addr;
    u32 status = FGMAC_READ_REG32(base_addr, FGMAC_MAC_PHY_STATUS);
    u32 speed_status, duplex_status;
    u32 speed, duplex;

    /* Check the link status */
    if (FGMAC_RGSMIIIS_LNKSTS_UP == (FGMAC_RGSMIIIS_LNKSTS & status))
    {
        speed_status = FGMAC_RGSMIIIS_SPEED & status;
        duplex_status = FGMAC_RGSMIIIS_LNKMODE & status;

        if (FGMAC_RGSMIIIS_SPEED_125MHZ == speed_status)
            speed = FGMAC_PHY_SPEED_1000;
        else if (FGMAC_RGSMIIIS_SPEED_25MHZ == speed_status)
            speed = FGMAC_PHY_SPEED_100;
        else
            speed = FGMAC_PHY_SPEED_10;

        if (FGMAC_RGSMIIIS_LNKMODE_HALF == duplex_status)
            duplex = FGMAC_PHY_MODE_HALFDUPLEX;
        else
            duplex = FGMAC_PHY_MODE_FULLDUPLEX;

        FGMAC_INFO("link is up --- %d/%s", 
                   speed, (FGMAC_PHY_MODE_FULLDUPLEX == duplex) ? "full" : "half");
    }
    else
    {
        FGMAC_INFO("link is down---");
    }

    (void)speed;
    (void)duplex;
}

static void EthLinkRecvDoneCallback(void *param)
{
    FASSERT(param);
    FGmac *instance_p = (FGmac *)param;

    if (TRUE == rx_data_flag)
    {
        FGMAC_WARN("last rx data has not been handled !!!");
    }

    rx_data_flag = TRUE;
    FGMAC_INFO("recv data");
    return;
}

static void EthLinkTransDoneCallback(void *param)
{
    FASSERT(param);
    FGmac *instance_p = (FGmac *)param;

    FGmacResumeDmaSend(instance_p->config.base_addr);
    FGMAC_INFO("resume trans");
    return;
}

static int EthLinkSetupInterrupt(void)
{
    FGmac *instance_p = &gmac;
    FGmacConfig *config_p = &instance_p->config;
    uintptr base_addr = config_p->base_addr;
    u32 irq_num = config_p->irq_num;
    u32 irq_priority = IRQ_PRIORITY_VALUE_12;

    /* disable gmac & dma interrupts */
    FGmacSetInterruptMask(instance_p, FGMAC_CTRL_INTR, FGMAC_ISR_MASK_ALL_BITS);
    FGmacSetInterruptMask(instance_p, FGMAC_DMA_INTR, FGMAC_DMA_INTR_ENA_ALL_MASK);

    InterruptSetPriority(irq_num, irq_priority);
    InterruptInstall(irq_num, FGmacInterruptHandler, &gmac, "GMAC-IRQ");

    /* register intr callback */
    FGmacRegisterEvtHandler(instance_p, FGMAC_PHY_STATUS_EVT, EthLinkPhyStatusChecker);
    FGmacRegisterEvtHandler(instance_p, FGMAC_DMA_ERR_EVT, EthLinkDmaErrChecker);
    FGmacRegisterEvtHandler(instance_p, FGMAC_LINK_STATUS_EVT, EthLinkStatusChecker);
    FGmacRegisterEvtHandler(instance_p, FGMAC_RX_COMPLETE_EVT, EthLinkRecvDoneCallback);
    FGmacRegisterEvtHandler(instance_p, FGMAC_TX_COMPLETE_EVT, EthLinkTransDoneCallback);

    /* umask intr */
    InterruptUmask(irq_num);

    /* enable gmac & dma interrupts */
    FGmacSetInterruptUmask(instance_p, FGMAC_CTRL_INTR, FGMAC_ISR_MASK_RSIM);
    FGmacSetInterruptUmask(instance_p, FGMAC_DMA_INTR,  FGMAC_DMA_INTR_ENA_ALL_MASK);

    FGMAC_INFO("gmac setup done");
    return 0;
}

int EthLinkRecvSetup(void)
{
    FError ret = FGMAC_SUCCESS;
    const FGmacConfig *def_config_p = NULL;

    memset(&gmac_config, 0, sizeof(gmac_config));
    def_config_p = FGmacLookupConfig(gmac_instance_id);
    if (NULL == def_config_p)
    {
        FGMAC_ERROR("get config failed");
        return -7;        
    }

    gmac_config = *def_config_p;

    gmac_config.speed = FGMAC_PHY_SPEED_1000;
    gmac_config.mdc_clk_hz = FGMAC_PHY_MII_ADDR_CR_250_300MHZ;
    gmac_config.en_auto_negtiation = TRUE;
    gmac_config.duplex_mode = FGMAC_PHY_MODE_FULLDUPLEX;
    /* initialize gmac */
    ret = FGmacCfgInitialize(&gmac, &gmac_config);
    if (FGMAC_SUCCESS != ret)
    {
        FGMAC_ERROR("init gmac failed 0x%x", ret);
        return -1;
    }
    
    ret = FGmacPhyCfgInitialize(&gmac);
    if (FGMAC_SUCCESS != ret)
    {
        FGMAC_ERROR("init phy failed");
        return -2;
    }
    
    /* setup TX/RX DMA buffer */
    ret = FGmacSetupTxDescRing(&gmac, &tx_desc[0], &tx_buf[0], GMAC_MAX_PACKET_SIZE, FGMAC_TX_DESCNUM);
    if (FGMAC_SUCCESS != ret)
    {
        FGMAC_ERROR("setup TX DMA ring failed");
        return -3;
    }
    
    ret = FGmacSetupRxDescRing(&gmac, &rx_desc[0], &rx_buf[0], GMAC_MAX_PACKET_SIZE, FGMAC_RX_DESCNUM);
    if (FGMAC_SUCCESS != ret)
    {
        FGMAC_ERROR("setup RX DMA ring failed");
        return -4;
    }    

    if (0 != EthLinkSetupInterrupt())
    {
        FGMAC_ERROR("setup interrupt failed");
        return -5;
    }
    
    return 0;
}

int EthLinkInput(void)
{
    FGmac *instance_p = &gmac;
    FError ret = FGMAC_SUCCESS;
    u32 buf_idx, length, bytes_left_cp, buf_offset;
    u8 *rx_buf;
    volatile FGmacDmaDesc *rx_desc_beg = &instance_p->rx_desc[0];
    volatile FGmacDmaDesc *cur_rx_desc;
    FGmacRingDescData *rx_ring = &instance_p->rx_ring;

    /* read rx buffer */
    ret = FGmacRecvFrame(instance_p);
    if (FGMAC_SUCCESS != ret)
    {
        FGMAC_ERROR("recv frame failed !!! 0x%x", ret);
        return -1;
    }

    /* get received frame buffer */
    buf_idx = rx_ring->desc_buf_idx;
    length = (rx_desc_beg[buf_idx].status & FGMAC_DMA_RDES0_FRAME_LEN_MASK) 
                >> FGMAC_DMA_RDES0_FRAME_LEN_SHIFT;
    rx_buf = (u8 *)(uintptr)rx_desc_beg[buf_idx].buf_addr;
    
    /* display received frame */
    FtDumpHexByte(rx_buf, length);
    
    /* return DMA to CPU */
    for (buf_idx = rx_ring->desc_buf_idx; buf_idx != rx_ring->desc_idx; FGMAC_DMA_INC_DESC(buf_idx, rx_ring->desc_max_num))
    {
        cur_rx_desc = &rx_desc_beg[buf_idx];
        cur_rx_desc->status |= FGMAC_DMA_RDES0_OWN;
    }

    return 0;
}

int EthLinkRecvLoop(int exit_time)
{
    FGmac *instance_p = &gmac;
    uintptr base_addr = instance_p->config.base_addr;
    FError ret = FGMAC_SUCCESS;

    if (instance_p->is_ready != FT_COMPONENT_IS_READY)
    {
        FGMAC_ERROR("driver not initialized !!");
        return -1;
    }

    /* enable receive */
    ret = FGmacStartTrans(instance_p);
    if (FGMAC_SUCCESS != ret)
    {
        FGMAC_ERROR("start FGMAC transfer failed");
        return -2;
    }

    while (--exit_time > 0)
    {
        if (rx_data_flag)
        {
            if (0 != EthLinkInput())
            {
                FGMAC_INFO("recv failed \r\n");
                break;
            }

            rx_data_flag = FALSE;
            FGMAC_SET_REG32(base_addr, FGMAC_DMA_STATUS_OFFSET, FGMAC_DMA_STATUS_RI);
            FGmacResumeDmaSend(base_addr);
            FGMAC_INFO("resum rx");
        }

        if (exit_time % 1000 == 0)
        {
            printf(".\r\n");
        }

        fsleep_microsec(100);
    }

    ret = FGmacStopTrans(instance_p);
    if (FGMAC_SUCCESS != ret)
    {
        FGMAC_ERROR("stop FGMAC transfer failed");
        return -2;
    }

    return 0;
}

typedef struct 
{
    uintptr     offset;
    const char *name;
} FGmacRegisterMap;

static FGmacRegisterMap reg_info[] =
{
    {FGMAC_CONF_OFFSET, "CONF"},
    {FGMAC_FRAME_FILTER_OFFSET, "FRAME_FILTER"},
    {FGMAC_HASH_HIGH_OFFSET, "HASH_HIGH"},
    {FGMAC_HASH_LOW_OFFSET, "HASH_LOW"},
    {FGMAC_GMII_ADDR_OFFSET, "GMII_ADDR"},
    {FGMAC_GMII_DATA_OFFSET, "GMII_DATA"},
    {FGMAC_FLOW_CTRL_OFFSET, "FLOW_CTRL"},
    {FGMAC_VLAN_TAG_OFFSET, "VLAN_TAG"},
    {FGMAC_VERSION_OFFSET, "VERSION"},
    {FGMAC_DEBUG_STATUS_OFFSET, "DEBUG_STATUS"},
    {FGMAC_LPI_CTRL_STATUS_OFFSET, "LPI_CTRL_STATUS"},
    {FGMAC_LPI_TIMER_CTRL_OFFSET, "LPI_TIMER_CTRL"},
    {FGMAC_INTR_STATUS_OFFSET, "INTR_STATUS"},
    {FGMAC_INTR_MASK_OFFSET, "INTR_MASK"},
    {FGMAC_MAC_ADDR0_UPPER16BIT_OFFSET, "MAC_ADDR0_UPPER16BIT"},
    {FGMAC_MAC_ADDR0_LOWER32BIT_OFFSET, "MAC_ADDR0_LOWER32BIT"},
    {FGMAC_MAC_ADDR1_UPPER16BIT_OFFSET, "MAC_ADDR1_UPPER16BIT"},
    {FGMAC_MAC_ADDR1_LOWER32BIT_OFFSET, "MAC_ADDR1_LOWER32BIT"},
    {FGMAC_MAC_PHY_STATUS, "MAC_PHY_STATUS"},
    {FGMAC_DMA_BUS_MODE_OFFSET, "DMA_BUS_MODE"},
    {FGMAC_DMA_TX_POLL_REQ_OFFSET, "DMA_TX_POLL_REQ"},
    {FGMAC_DMA_RX_POLL_REQ_OFFSET, "DMA_RX_POLL_RE"},
    {FGMAC_DMA_RX_LIST_BASE_OFFSET, "DMA_RX_LIST_BASE"},
    {FGMAC_DMA_TX_LIST_BASE_OFFSET, "DMA_TX_LIST_BASE"},
    {FGMAC_DMA_STATUS_OFFSET, "DMA_STATUS"},
    {FGMAC_DMA_OP_OFFSET, "DMA_OP"},
    {FGMAC_DMA_INTR_OFFSET, "DMA_INTR"},
    {FGMAC_DMA_MISSED_FRAME_CNT_OFFSET, "DMA_MISSED_FRAME_CNT"},
    {FGMAC_DMA_RX_WATCHDOG_OFFSET, "DMA_RX_WATCHDOG"},
    {FGMAC_DMA_AXI_BUS_MOD_OFFSET, "DMA_AXI_BUS_MOD"},
    {FGMAC_DMA_AXI_BUS_STATUS_OFFSET, "DMA_AXI_BUS_STATUS"},
    {FGMAC_DMA_HOST_TX_DESC_OFFSET, "DMA_HOST_TX_DESC"},
    {FGMAC_DMA_HOST_RX_DESC_OFFSET, "DMA_HOST_RX_DESC"},
    {FGMAC_DMA_HOST_TX_BUF_ADDR_OFFSET, "DMA_HOST_TX_BUF_ADDR"},
    {FGMAC_DMA_HOST_RX_BUF_ADDR_OFFSET, "DMA_HOST_RX_BUF_ADDR"},
    {FGMAC_DMA_HW_FUNC_OFFSET, "DMA_HW_FUNC"}
};

void EthLinkInternalProbe(uintptr base_addr)
{
    size_t loop;
    const size_t reg_num = sizeof(reg_info) / sizeof(reg_info[0]);

    FGMAC_INFO("===internal probe beg===");

    for (loop = 0; loop < reg_num; loop++)
    {
        FGMAC_INFO("    [%s] : 0x%x", 
                        reg_info[loop].name, 
                        FGMAC_READ_REG32(base_addr, reg_info[loop].offset));
    }

    FGMAC_INFO("===internal probe end===");   
}

void EthLinkDumpInfo(void)
{
    FError err;

    printf("Error code \r\n");
    printf("    prefix: 0x%x\r\n", FGMAC_ERR_CODE_PREFIX);
    printf("    num: %d\r\n", FGMAC_NUM_OF_ERR_CODE);
    printf("    ==========\r\n");
    printf("        [0x%x] %s \r\n", FGMAC_SUCCESS, "FGMAC: Success");
    printf("        [0x%x] %s \r\n", FGMAC_ERR_TIMEOUT, "FGMAC: Wait timeout");
    printf("        [0x%x] %s \r\n", FGMAC_ERR_INVALID_DMA_MEM, "FGMAC: DMA address invalid");
    printf("        [0x%x] %s \r\n", FGMAC_ERR_NOT_READY, "FGMAC: Driver not ready");
    printf("        [0x%x] %s \r\n", FGMAC_ERR_TRANS_FAILED, "FGMAC: Data transaction failed");
    printf("        [0x%x] %s \r\n", FGMAC_ERR_PHY_NOT_SUPPORT, "FGMAC: PHY type not support");
    printf("    ==========\r\n");

    return;    
}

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
 * FilePath: fxmac.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 08:33:10
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */


#include "fxmac.h"
#include "ft_types.h"
#include "fxmac_hw.h"

static void FXmacReset(FXmac *instance_p);

/*****************************************************************************/
/**
* Start the Ethernet controller as follows:
*   - Enable transmitter if XTE_TRANSMIT_ENABLE_OPTION is set
*   - Enable receiver if XTE_RECEIVER_ENABLE_OPTION is set
*   - Start the SG DMA send and receive channels and enable the device
*     interrupt
*
* @param instance_p is a pointer to the instance to be worked on.
*
* @return N/A
*
* @note
* Hardware is configured with scatter-gather DMA, the driver expects to start
* the scatter-gather channels and expects that the user has previously set up
* the buffer descriptor lists.
*
* This function makes use of internal resources that are shared between the
* Start, Stop, and Set/ClearOptions functions. So if one task might be setting
* device options while another is trying to start the device, the user is
* required to provide protection of this shared data (typically using a
* semaphore).
*
* This function must not be preempted by an interrupt that may service the
* device.
*
******************************************************************************/
void FXmacStart(FXmac *instance_p)
{
    u32 reg_val;

    /* Assert bad arguments and conditions */
    FASSERT(instance_p != NULL);
    FASSERT(instance_p->is_ready == (u32)FT_COMPONENT_IS_READY);

    /* Start DMA */
    /* When starting the DMA channels, both transmit and receive sides
	 * need an initialized BD list.
	 */

    FASSERT(instance_p->rx_bd_queue.bdring.base_bd_addr != 0);
    FASSERT(instance_p->tx_bd_queue.bdring.base_bd_addr != 0);
    FXMAC_WRITEREG32(instance_p->config.base_address,
                     FXMAC_RXQBASE_OFFSET,
                     instance_p->rx_bd_queue.bdring.base_bd_addr);

    FXMAC_WRITEREG32(instance_p->config.base_address,
                     FXMAC_TXQBASE_OFFSET,
                     instance_p->tx_bd_queue.bdring.base_bd_addr);

    /* clear any existed int status */
    FXMAC_WRITEREG32(instance_p->config.base_address, FXMAC_ISR_OFFSET,
                     FXMAC_IXR_ALL_MASK);

    /* Enable transmitter if not already enabled */
    if ((instance_p->options & (u32)FXMAC_TRANSMITTER_ENABLE_OPTION) != 0x00000000U)
    {
        reg_val = FXMAC_READREG32(instance_p->config.base_address,
                              FXMAC_NWCTRL_OFFSET);
        if ((!(reg_val & FXMAC_NWCTRL_TXEN_MASK)) == TRUE)
        {
            FXMAC_WRITEREG32(instance_p->config.base_address,
                             FXMAC_NWCTRL_OFFSET,
                             reg_val | (u32)FXMAC_NWCTRL_TXEN_MASK);
        }
    }

    /* Enable receiver if not already enabled */
    if ((instance_p->options & FXMAC_RECEIVER_ENABLE_OPTION) != 0x00000000U)
    {
        reg_val = FXMAC_READREG32(instance_p->config.base_address,
                              FXMAC_NWCTRL_OFFSET);
        if ((!(reg_val & FXMAC_NWCTRL_RXEN_MASK)) == TRUE)
        {
            FXMAC_WRITEREG32(instance_p->config.base_address,
                             FXMAC_NWCTRL_OFFSET,
                             reg_val | (u32)FXMAC_NWCTRL_RXEN_MASK);
        }
    }

    /* Enable TX and RX interrupts */
    FXMAC_INT_ENABLE(instance_p, (FXMAC_IXR_TX_ERR_MASK |
                                  FXMAC_IXR_RX_ERR_MASK | (u32)FXMAC_IXR_FRAMERX_MASK |
                                  (u32)FXMAC_IXR_TXCOMPL_MASK));

    /* Enable TX Q1 Interrupts */
    FXMAC_INT_Q1ENABLE(instance_p, FXMAC_INTQ1_IXR_ALL_MASK);

    /* Mark as started */
    instance_p->is_started = FT_COMPONENT_IS_STARTED;

    return;
}

/*****************************************************************************/
/**
* Gracefully stop the Ethernet MAC as follows:
*   - Disable all interrupts from this device
*   - Stop DMA channels
*   - Disable the tansmitter and receiver
*
* Device options currently in effect are not changed.
*
* This function will disable all interrupts. Default interrupts settings that
* had been enabled will be restored when FXmacStart() is called.
*
* @param instance_p is a pointer to the instance to be worked on.
*
* @note
* This function makes use of internal resources that are shared between the
* Start, Stop, Setoptions, and Clearoptions functions. So if one task might be
* setting device options while another is trying to start the device, the user
* is required to provide protection of this shared data (typically using a
* semaphore).
*
* Stopping the DMA channels causes this function to block until the DMA
* operation is complete.
*
******************************************************************************/
void FXmacStop(FXmac *instance_p)
{
    u32 reg_val;

    FASSERT(instance_p != NULL);
    FASSERT(instance_p->is_ready == (u32)FT_COMPONENT_IS_READY);

    /* Disable all interrupts */
    FXMAC_WRITEREG32(instance_p->config.base_address, FXMAC_IDR_OFFSET,
                     FXMAC_IXR_ALL_MASK);

    /* Disable the receiver & transmitter */
    reg_val = FXMAC_READREG32(instance_p->config.base_address,
                          FXMAC_NWCTRL_OFFSET);
    reg_val &= (u32)(~FXMAC_NWCTRL_RXEN_MASK);
    reg_val &= (u32)(~FXMAC_NWCTRL_TXEN_MASK);
    FXMAC_WRITEREG32(instance_p->config.base_address,
                     FXMAC_NWCTRL_OFFSET, reg_val);

    /* Mark as stopped */
    instance_p->is_started = 0U;
}

/*****************************************************************************/
/**
* Perform a graceful reset of the Ethernet MAC. Resets the DMA channels, the
* transmitter, and the receiver.
*
* Steps to reset
* - Stops transmit and receive channels
* - Stops DMA
* - Configure transmit and receive buffer size to default
* - Clear transmit and receive status register and counters
* - Clear all interrupt sources
* - Clear phy (if there is any previously detected) address
* - Clear MAC addresses (1-4) as well as Type IDs and hash value
*
* All options are placed in their default state. Any frames in the
* descriptor lists will remain in the lists. The side effect of doing
* this is that after a reset and following a restart of the device, frames
* were in the list before the reset may be transmitted or received.
*
* The upper layer software is responsible for re-configuring (if necessary)
* and restarting the MAC after the reset. Note also that driver statistics
* are not cleared on reset. It is up to the upper layer software to clear the
* statistics if needed.
*
* When a reset is required, the driver notifies the upper layer software of
* this need through the ErrorHandler callback and specific status codes.
* The upper layer software is responsible for calling this Reset function
* and then re-configuring the device.
*
* @param instance_p is a pointer to the instance to be worked on.
*
******************************************************************************/
static void FXmacReset(FXmac *instance_p)
{
    u32 reg_val;
    u8 i;
    s8 mac_addr[6] = {0};
    u32 rx_buf_num;

    FASSERT(instance_p != NULL);
    FASSERT(instance_p->is_ready == (u32)FT_COMPONENT_IS_READY);

    /* Stop the device and reset hardware */
    FXmacStop(instance_p);
    instance_p->options = FXMAC_DEFAULT_OPTIONS;

    instance_p->max_mtu_size = FXMAC_MTU;
    instance_p->max_frame_size = FXMAC_MTU + FXMAC_HDR_SIZE + FXMAC_TRL_SIZE;
    instance_p->max_vlan_frame_size = instance_p->max_frame_size +
                                      FXMAC_HDR_VLAN_SIZE;
    instance_p->rx_buf_mask = FXMAC_RXBUF_LEN_MASK;

    /* Setup hardware with default values
       clear stats, enable port manage, disable local loopback */
    FXMAC_WRITEREG32(instance_p->config.base_address,
                     FXMAC_NWCTRL_OFFSET,
                     (FXMAC_NWCTRL_STATCLR_MASK | FXMAC_NWCTRL_MDEN_MASK) & (u32)(~FXMAC_NWCTRL_LOOPEN_MASK));

    reg_val = FXMAC_READREG32(instance_p->config.base_address,
                          FXMAC_NWCFG_OFFSET);
    reg_val &= FXMAC_NWCFG_MDCCLKDIV_MASK;

    reg_val = reg_val | (u32)FXMAC_NWCFG_100_MASK |
          (u32)FXMAC_NWCFG_FDEN_MASK |
          (u32)FXMAC_NWCFG_UCASTHASHEN_MASK;

    FXMAC_WRITEREG32(instance_p->config.base_address, FXMAC_NWCFG_OFFSET, reg_val);

    FXMAC_WRITEREG32(instance_p->config.base_address, FXMAC_NWCFG_OFFSET,
                     (FXMAC_READREG32(instance_p->config.base_address, FXMAC_NWCFG_OFFSET) |
                      FXMAC_NWCFG_DWIDTH_64_MASK));

    rx_buf_num  = FXMAC_RX_BUF_SIZE / FXMAC_RX_BUF_UNIT;
    rx_buf_num += ((FXMAC_RX_BUF_SIZE % FXMAC_RX_BUF_UNIT) != 0) ? 1 : 0;
    reg_val     = ((u32)FXMAC_DMACR_RXBUF_MASK & (rx_buf_num << FXMAC_DMACR_RXBUF_SHIFT));
    /* rx size: 0b11 tx size: 0b1, use full configured addressable space (4Kb) */
    reg_val    |= FXMAC_DMACR_RXSIZE_MASK | FXMAC_DMACR_TXSIZE_MASK;
    FXMAC_WRITEREG32(instance_p->config.base_address, FXMAC_DMACR_OFFSET, reg_val);

#if 0
    FXMAC_WRITEREG32(instance_p->config.base_address,
                     FXMAC_DMACR_OFFSET,
                     (((((u32)FXMAC_RX_BUF_SIZE / (u32)FXMAC_RX_BUF_UNIT) +
                        (((((u32)FXMAC_RX_BUF_SIZE %
                            (u32)FXMAC_RX_BUF_UNIT)) != (u32)0)
                             ? 1U
                             : 0U))
                       << (u32)(FXMAC_DMACR_RXBUF_SHIFT)) &
                      (u32)(FXMAC_DMACR_RXBUF_MASK)) |
                         (u32)FXMAC_DMACR_RXSIZE_MASK |
                         (u32)FXMAC_DMACR_TXSIZE_MASK);
#endif

    FXMAC_WRITEREG32(instance_p->config.base_address, FXMAC_DMACR_OFFSET,
                     (FXMAC_READREG32(instance_p->config.base_address, FXMAC_DMACR_OFFSET) |
#if defined(__aarch64__) || defined(__arch64__)
                      (u32)FXMAC_DMACR_ADDR_WIDTH_64 |
#endif
                      (u32)FXMAC_DMACR_INCR16_AHB_AXI_BURST)); /* burst length */

    FXMAC_WRITEREG32(instance_p->config.base_address,
                     FXMAC_TXSR_OFFSET, FXMAC_SR_ALL_MASK);

    FXmacSetQueuePtr(instance_p, 0, 0x00U, (u16)FXMAC_SEND);
    FXmacSetQueuePtr(instance_p, 0, 0x01U, (u16)FXMAC_SEND);
    FXmacSetQueuePtr(instance_p, 0, 0x00U, (u16)FXMAC_RECV);

    FXMAC_WRITEREG32(instance_p->config.base_address,
                     FXMAC_RXSR_OFFSET, FXMAC_SR_ALL_MASK);

    FXMAC_WRITEREG32(instance_p->config.base_address, FXMAC_IDR_OFFSET,
                     FXMAC_IXR_ALL_MASK);

    reg_val = FXMAC_READREG32(instance_p->config.base_address,
                          FXMAC_ISR_OFFSET);
    FXMAC_WRITEREG32(instance_p->config.base_address, FXMAC_ISR_OFFSET,
                     reg_val);

    FXmacClearHash(instance_p);

    for (i = 0U; i < 4U; i++)
    {
        (void)FXmacGetMacAddress(instance_p, mac_addr, i);
        (void)FXmacSetMacAddress(instance_p, mac_addr, i);
        (void)FXmacSetTypeIdCheck(instance_p, 0x00000000U, i);
    }

    /* clear all counters */
    for (i = 0U; i < (u8)((FXMAC_LAST_OFFSET - FXMAC_OCTTXL_OFFSET) / 4U);
         i++)
    {
        (void)FXMAC_READREG32(instance_p->config.base_address,
                              FXMAC_OCTTXL_OFFSET + (u32)(((u32)i) * ((u32)4)));
    }

    /* Disable the receiver */
    reg_val = FXMAC_READREG32(instance_p->config.base_address,
                          FXMAC_NWCTRL_OFFSET);
    reg_val &= (u32)(~FXMAC_NWCTRL_RXEN_MASK);
    FXMAC_WRITEREG32(instance_p->config.base_address,
                     FXMAC_NWCTRL_OFFSET, reg_val);

    /* Sync default options with hardware but leave receiver and
         * transmitter disabled. They get enabled with FXmacStart() if
	 * FXMAC_TRANSMITTER_ENABLE_OPTION and
         * FXMAC_RECEIVER_ENABLE_OPTION are set.
	 */
    (void)FXmacSetOptions(instance_p, instance_p->options &
                                          ~((u32)FXMAC_TRANSMITTER_ENABLE_OPTION |
                                            (u32)FXMAC_RECEIVER_ENABLE_OPTION));

    (void)FXmacClearOptions(instance_p, ~instance_p->options);
}

FError FXmacCfgInitialize(FXmac *instance_p, const FXmacConfig *config_p)
{
    /* Verify arguments */
    FASSERT(instance_p != NULL);
    FASSERT(config_p != NULL);

    instance_p->config = *config_p;

    /* Reset the hardware and set default options */
    instance_p->is_ready = FT_COMPONENT_IS_READY;
    FXmacResetHw(instance_p->config.base_address);
    FXmacReset(instance_p);

    return (FError)(FT_SUCCESS);
}

/*****************************************************************************/
/**
* This function sets the start address of the transmit/receive buffer queue.
*
* @param	instance_p is a pointer to the instance to be worked on.
* @param	queue_p is the address of the Queue to be written
* @param	queue_num is the Buffer Queue Index
* @param	direction indicates Transmit/Receive
*
* @note
* The buffer queue addresses has to be set before starting the transfer, so
* this function has to be called in prior to FXmacStart()
*
******************************************************************************/
void FXmacSetQueuePtr(FXmac *instance_p, uintptr queue_p, u8 queue_num,
                      u16 direction)
{
    /* Assert bad arguments and conditions */
    FASSERT(instance_p != NULL);
    FASSERT(instance_p->is_ready == (u32)FT_COMPONENT_IS_READY);

    /* If already started, then there is nothing to do */
    if (instance_p->is_started == (u32)FT_COMPONENT_IS_STARTED)
    {
        return;
    }

    if (queue_num == 0x00U)
    {
        if (direction == FXMAC_SEND)
        {
            /* set base start address of TX buffer queue (tx buffer descriptor list) */
            FXMAC_WRITEREG32(instance_p->config.base_address,
                             FXMAC_TXQBASE_OFFSET,
                             (queue_p & ULONG64_LO_MASK));
        }
        else
        {
            /* set base start address of RX buffer queue (rx buffer descriptor list) */
            FXMAC_WRITEREG32(instance_p->config.base_address,
                             FXMAC_RXQBASE_OFFSET,
                             (queue_p & ULONG64_LO_MASK));
        }
    }
    else
    {
        if (direction == FXMAC_SEND)
        {
            FXMAC_WRITEREG32(instance_p->config.base_address,
                             FXMAC_QUEUE_REGISTER_OFFSET(FXMAC_TXQ1BASE_OFFSET, instance_p->config.tx_queue_id),
                             (queue_p & ULONG64_LO_MASK));
        }
        else
        {
            FXMAC_WRITEREG32(instance_p->config.base_address,
                             FXMAC_QUEUE_REGISTER_OFFSET(FXMAC_TXQ1BASE_OFFSET, instance_p->config.rx_queue_id),
                             (queue_p & ULONG64_LO_MASK));
        }
    }
#ifdef __aarch64__
    if (direction == FXMAC_SEND)
    {
        /* Set the MSB of TX Queue start address */
        FXMAC_WRITEREG32(instance_p->config.base_address,
                         FXMAC_MSBBUF_TXQBASE_OFFSET,
                         (u32)((queue_p & ULONG64_HI_MASK) >> 32U));
    }
    else
    {
        /* Set the MSB of RX Queue start address */
        FXMAC_WRITEREG32(instance_p->config.base_address,
                         FXMAC_MSBBUF_RXQBASE_OFFSET,
                         (u32)((queue_p & ULONG64_HI_MASK) >> 32U));
    }
#endif
}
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
 * FilePath: fxmac_bd.h
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 08:32:23
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#ifndef DRIVERS_ETH_F_XMAC_BD_H
#define DRIVERS_ETH_F_XMAC_BD_H

#ifdef __cplusplus
extern "C"
{
#endif

#include "ft_types.h"

/****************************************************************************/
/**
*
* Read the given Buffer Descriptor word.
*
* @param    BaseAddress is the base address of the BD to read
* @param    Offset is the word offset to be read
*
* @return   The 32-bit value of the field
*
* @note
* C-style signature:
*    u32 FXmacBdRead(uintptr BaseAddress, uintptr Offset)
*
*****************************************************************************/
#define FXmacBdRead(BaseAddress, Offset) \
    (*(u32 *)((uintptr)((void *)(BaseAddress)) + (u32)(Offset)))

/*****************************************************************************/
/**
 * Determine the new bit of the receive BD.
 *
 * @param  bd_ptr is the BD pointer to operate on
 *
 * @note
 * C-style signature:
 *    UINTPTR FXmacBdIsRxNew(FXmacBd* bd_ptr)
 *
 *****************************************************************************/
#define FXmacBdIsRxNew(bd_ptr)                      \
    ((FXmacBdRead((bd_ptr), FXMAC_BD_ADDR_OFFSET) & \
      FXMAC_RXBUF_NEW_MASK) != 0U                   \
         ? TRUE                                     \
         : FALSE)

/*****************************************************************************/
/**
 * Determine the wrap bit of the transmit BD which indicates end of the
 * BD list.
 *
 * @param  BdPtr is the BD pointer to operate on
 *
 * @note
 * C-style signature:
 *    u8 FXmacBdGetTxWrap(FXmacBd* BdPtr)
 *
 *****************************************************************************/
#define FXmacBdIsTxWrap(BdPtr)                     \
    ((FXmacBdRead((BdPtr), FXMAC_BD_STAT_OFFSET) & \
      FXMAC_TXBUF_WRAP_MASK) != 0U                 \
         ? TRUE                                    \
         : FALSE)

/*****************************************************************************/
/**
 * Determine the wrap bit of the receive BD which indicates end of the
 * BD list.
 *
 * @param  BdPtr is the BD pointer to operate on
 *
 * @note
 * C-style signature:
 *    u8 FXmacBdIsRxWrap(FXmacBd* BdPtr)
 *
 *****************************************************************************/
#define FXmacBdIsRxWrap(BdPtr)                     \
    ((FXmacBdRead((BdPtr), FXMAC_BD_ADDR_OFFSET) & \
      FXMAC_RXBUF_WRAP_MASK) != 0U                 \
         ? TRUE                                    \
         : FALSE)

    /************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/
#ifdef __aarch64__
/* Minimum BD alignment */
#define FXMAC_DMABD_MINIMUM_ALIGNMENT 64U
#define FXMAC_BD_NUM_WORDS 4U
#else
/* Minimum BD alignment */
#define FXMAC_DMABD_MINIMUM_ALIGNMENT 4U
#define FXMAC_BD_NUM_WORDS 2U
#endif

/**
 * The FXMAC_Bd is the type for buffer descriptors (BDs).
 */
typedef u32 FXmacBd[FXMAC_BD_NUM_WORDS];

#ifdef __cplusplus
}
#endif

#endif // !
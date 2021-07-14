/*
 * @[H]:  Copyright (c) 2021 Phytium Information Technology, Inc. 
 * 
 *  SPDX-License-Identifier: Apache-2.0. 
 * 
 * @Date: 2021-07-13 16:37:29
 * @LastEditTime: 2021-07-14 09:26:03
 * @Description:  Description of file
 * @Modify History: 
 * * * Ver   Who        Date         Changes
 * * ----- ------     --------    --------------------------------------
 */

#ifndef BSP_DRIVERS_F_SPI_HW_H
#define BSP_DRIVERS_F_SPI_HW_H

#ifdef __cplusplus
extern "C"
{
#endif

#include "parameters.h"
#include "ft_io.h"

/* offset map of SPI register */
#define F_SPI_CTRL_R0_OFFSET 0x00       //Ctrl register 0
#define F_SPI_CTRL_R1_OFFSET 0x04       //Ctrl register 1
#define F_SPI_SSI_EN_R_OFFSET 0x08      //SPI enable register
#define F_SPI_MW_CR_OFFSET 0x0c         //Microwire ctrl register
#define F_SPI_SE_R_OFFSET 0x10          //Slave enable register
#define F_SPI_BAUD_R_OFFSET 0x14        //Baudrate set register
#define F_SPI_TXFTL_R_OFFSET 0x18       //Tx threshold register
#define F_SPI_RXFTL_R_OFFSET 0x1c       //Rx threshold register
#define F_SPI_TXFL_R_OFFSET 0x20        //Tx level register
#define F_SPI_RXFL_R_OFFSET 0x24        //Rx level register
#define F_SPI_S_R_OFFSET 0x28           //Status register
#define F_SPI_IM_R_OFFSET 0x2c          //Intr mask register
#define F_SPI_RIS_R_OFFSET 0x34         //Intr status register
#define F_SPI_TXOI_CR_OFFSET 0x38       //TX FIFO overflow intr clear register
#define F_SPI_RXOI_CR_OFFSET 0x3c       //RX FIFO overflow intr clear register
#define F_SPI_RXUI_CR_OFFSET 0x40       //TX FIFO underflow intr clear register
#define F_SPI_MSTI_CR_OFFSET 0x44       //Multi slave intr clear register
#define F_SPI_IC_R_OFFSET 0x48          //Intr clear register
#define F_SPI_DMA_CR_OFFSET 0x4c        //DMA ctrl register
#define F_SPI_DMA_TDL_R_OFFSET 0x50     //DMA TX Data level register
#define F_SPI_DMA_RDL_R_OFFSET 0x54     //DMA RX Data level register
#define F_SPI_ID_R_OFFSET 0x58          //Identification register
#define F_SPI_D_R_OFFSET 0x60           //Data register
#define F_SPI_RX_SAMPLE_DLY_OFFSET 0xfc //RX Data delay register

    /***************** Macros (Inline Functions) Definitions *********************/

#define F_SPI_READREG32(addr, reg_offset) FtIn32(addr + (u32)reg_offset)

#define F_SPI_WRITEREG32(addr, reg_offset, reg_value) FtOut32(addr + (u32)reg_offset, (u32)reg_value)

    static _INLINE void FSpiResetChip(u32 *base_addr)
    {
        F_SPI_WRITEREG32(base_addr, F_SPI_SSI_EN_R_OFFSET, 0);
        F_SPI_WRITEREG32(base_addr, F_SPI_IM_R_OFFSET, 0xff);  // mask irq
        F_SPI_WRITEREG32(base_addr, F_SPI_SSI_EN_R_OFFSET, 1); // Set Microwire mod
    }

    static _INLINE void FSpiShutdownChip(u32 *base_addr)
    {
        F_SPI_WRITEREG32(base_addr, F_SPI_SSI_EN_R_OFFSET, 0);
        F_SPI_WRITEREG32(base_addr, F_SPI_BAUD_R_OFFSET, 0); // mask irq
    }

    static _INLINE void FSpiIrqMask(u32 *base_addr, u32 mask)
    {
        u32 new_mask;
        new_mask = F_SPI_READREG32(base_addr, F_SPI_IM_R_OFFSET) & ~mask;
        F_SPI_WRITEREG32(base_addr, F_SPI_IM_R_OFFSET, new_mask);
    }

    static _INLINE void FSpiIrqUmask(u32 *base_addr, u32 mask)
    {
        u32 new_mask;
        new_mask = F_SPI_READREG32(base_addr, F_SPI_IM_R_OFFSET) | mask;
        F_SPI_WRITEREG32(base_addr, F_SPI_IM_R_OFFSET, new_mask);
    }

#ifdef __cplusplus
}
#endif

#endif // !
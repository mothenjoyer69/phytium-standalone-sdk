/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-08-09 16:58:10
 * @LastEditTime: 2021-08-10 09:04:49
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#ifndef BSP_DRIVERS_F_MCI_HW_H
#define BSP_DRIVERS_F_MCI_HW_H

#ifdef __cplusplus
extern "C"
{
#endif

#include "kernel.h"
#include "ft_io.h"

/*----------------------------------------------------------------------*/
/* Register Offset							*/
/*----------------------------------------------------------------------*/
#define MCI_CNTRL		0x00 /* the controller config reg */
#define MCI_PWREN		0x04 /* the power enable reg */
#define MCI_CLKDIV		0x08 /* the clock divider reg */
#define MCI_CLKENA		0x10 /* the clock enable reg */
#define MCI_TMOUT		0x14 /* the timeout reg */
#define MCI_CTYPE		0x18 /* the card type reg */
#define MCI_BLKSIZ		0x1C /* the block size reg */
#define MCI_BYTCNT		0x20 /* the byte count reg */
#define MCI_INT_MASK    0x24 /* the interrupt mask reg */
#define MCI_CMDARG		0x28 /* the command argument reg */
#define MCI_CMD		    0x2C /* the command reg */
#define MCI_RESP0		0x30 /* the response reg0 */
#define MCI_RESP1		0x34 /* the response reg1 */
#define MCI_RESP2		0x38 /* the response reg2 */
#define MCI_RESP3		0X3C /* the response reg3 */
#define MCI_MASKED_INTS	0x40 /* the masked interrupt status reg */
#define MCI_RAW_INTS	0x44 /* the raw interrupt status reg */
#define MCI_STATUS		0x48 /* the status reg	*/
#define MCI_FIFOTH		0x4C /* the FIFO threshold watermark reg */
#define MCI_CARD_DETECT	0x50 /* the card detect reg */
#define MCI_CARD_WRTPRT	0x54 /* the card write protect reg */
#define MCI_TRAN_CARD_CNT	0x5C /* the transferred CIU card byte count reg */
#define MCI_TRAN_FIFO_CNT	0x60 /* the transferred host to FIFO byte count reg  */
#define MCI_DEBNCE		0x64 /* the debounce count reg */
#define MCI_UID		    0x68 /* the user ID reg */
#define MCI_VID		    0x6C /* the controller version ID reg */
#define MCI_HWCONF		0x70 /* the hardware configuration reg */
#define MCI_UHS_REG		0x74 /* the UHS-I reg */
#define MCI_CARD_RESET		0x78 /* the card reset reg */
#define MCI_BUS_MODE		0x80 /* the bus mode reg */
#define MCI_DESC_LIST_ADDRL	0x88 /* the descriptor list low base address reg */
#define MCI_DESC_LIST_ADDRH	0x8C /* the descriptor list high base address reg */
#define MCI_DMAC_STATUS	0x90 /* the internal DMAC status reg */
#define MCI_DMAC_INT_ENA	0x94 /* the internal DMAC interrupt enable reg */
#define MCI_CUR_DESC_ADDRL	0x98 /* the current host descriptor low address reg */
#define MCI_CUR_DESC_ADDRH	0x9C /* the current host descriptor high address reg */
#define MCI_CUR_BUF_ADDRL	0xA0 /* the current buffer low address reg */
#define MCI_CUR_BUF_ADDRH	0xA4 /* the current buffer high address reg */
#define MCI_CARD_THRCTL	0x100 /* the card threshold control reg */
#define MCI_UHS_REG_EXT	0x108 /* the UHS register extension */
#define MCI_EMMC_DDR_REG	0x10C /* the EMMC DDR reg */
#define MCI_ENABLE_SHIFT	0x110 /* the enable phase shift reg */
#define MCI_DATA		0x200 /* the data FIFO access */

/*------------------------------------------------------*/
/* Register Mask					*/
/*------------------------------------------------------*/
/* Command register defines */
#define MCI_CMD_START			BIT(31)
#define MCI_CMD_USE_HOLD_REG	BIT(29)
#define MCI_CMD_VOLT_SWITCH		BIT(28)
#define MCI_CMD_CCS_EXP		    BIT(23)
#define MCI_CMD_CEATA_RD		BIT(22)
#define MCI_CMD_UPD_CLK		    BIT(21)
#define MCI_CMD_INIT			BIT(15)
#define MCI_CMD_STOP			BIT(14)
#define MCI_CMD_PRV_DAT_WAIT	BIT(13)
#define MCI_CMD_SEND_STOP		BIT(12)
#define MCI_CMD_STRM_MODE		BIT(11)
#define MCI_CMD_DAT_WR			BIT(10)
#define MCI_CMD_DAT_EXP		    BIT(9)
#define MCI_CMD_RESP_CRC		BIT(8)
#define MCI_CMD_RESP_LONG		BIT(7)
#define MCI_CMD_RESP_EXP		BIT(6)
#define MCI_CMD_INDX(n)		    ((n) & 0x1F)

/* MCI_CNTRL mask */
#define MCI_CNTRL_CONTROLLER_RESET	BIT(0) /* RW */
#define MCI_CNTRL_FIFO_RESET		BIT(1) /* RW */
#define MCI_CNTRL_DMA_RESET		    BIT(2) /* RW */
#define MCI_CNTRL_RES			    BIT(3) /*  */
#define MCI_CNTRL_INT_ENABLE		BIT(4) /* RW */
#define MCI_CNTRL_DMA_ENABLE		BIT(5) /* RW */
#define MCI_CNTRL_READ_WAIT		    BIT(6) /* RW */
#define MCI_CNTRL_SEND_IRQ_RESPONSE	BIT(7) /* RW */
#define MCI_CNTRL_ABORT_READ_DATA	BIT(8) /* RW */
#define MCI_CNTRL_ENDIAN		    BIT(11) /* RW */
#define MCI_CNTRL_ENABLE_OD_PULLUP	BIT(24) /* RW */
#define MCI_CNTRL_USE_INTERNAL_DMAC	BIT(25) /* RW */

/* MCI_PWREN mask */
#define MCI_PWREN_ENABLE		    BIT(0)  /* RW */

/* MCI_CLKENA mask */
#define MCI_CLKENA_CCLK_ENABLE		BIT(0) /* RW */
#define MCI_CLKENA_CCLK_LOW_POWER	BIT(16) /* RW */

/* MCI_TMOUT mask */
#define MCI_RESP_TMOUT_MASK     GENMASK(7, 0)
#define MCI_DATA_TMOUT_MASK     GENMASK(31, 8)
#define MCI_DATA_TMOUT_SHIFT    8

#define MCI_DEFAULT_RESP_TMOUT  0x40
#define MCI_DEFAULT_DATA_TMOUT  0xffffff

/* MCI_INT_MASK mask */
#define MCI_INT_MASK_CD		    BIT(0) /* RW */
#define MCI_INT_MASK_RE		    BIT(1) /* RW */
#define MCI_INT_MASK_CMD		BIT(2) /* RW */
#define MCI_INT_MASK_DTO		BIT(3) /* RW */
#define MCI_INT_MASK_TXDR		BIT(4) /* RW */
#define MCI_INT_MASK_RXDR		BIT(5) /* RW */
#define MCI_INT_MASK_RCRC		BIT(6) /* RW */
#define MCI_INT_MASK_DCRC		BIT(7) /* RW */
#define MCI_INT_MASK_RTO		BIT(8) /* RW */
#define MCI_INT_MASK_DRTO		BIT(9) /* RW */
#define MCI_INT_MASK_HTO		BIT(10) /* RW */
#define MCI_INT_MASK_FRUN		BIT(11) /* RW */
#define MCI_INT_MASK_HLE		BIT(12) /* RW */
#define MCI_INT_MASK_SBE_BCI	BIT(13) /* RW */
#define MCI_INT_MASK_ACD		BIT(14) /* RW */
#define MCI_INT_MASK_EBE		BIT(15) /* RW */
#define MCI_INT_MASK_SDIO		BIT(16) /* RW */

/* MCI_MASKED_INTS mask */
#define MCI_MASKED_INTS_CD		BIT(0) /* RO */
#define MCI_MASKED_INTS_RE		BIT(1) /* RO */
#define MCI_MASKED_INTS_CMD		BIT(2) /* RO */
#define MCI_MASKED_INTS_DTO		BIT(3) /* RO */
#define MCI_MASKED_INTS_TXDR	BIT(4) /* RO */
#define MCI_MASKED_INTS_RXDR	BIT(5) /* RO */
#define MCI_MASKED_INTS_RCRC	BIT(6) /* RO */
#define MCI_MASKED_INTS_DCRC	BIT(7) /* RO */
#define MCI_MASKED_INTS_RTO		BIT(8) /* RO */
#define MCI_MASKED_INTS_DRTO	BIT(9) /* RO */
#define MCI_MASKED_INTS_HTO		BIT(10) /* RO */
#define MCI_MASKED_INTS_FRUN	BIT(11) /* RO */
#define MCI_MASKED_INTS_HLE		BIT(12) /* RO */
#define MCI_MASKED_INTS_SBE_BCI	BIT(13) /* RO */
#define MCI_MASKED_INTS_ACD		BIT(14) /* RO */
#define MCI_MASKED_INTS_EBE		BIT(15) /* RO */
#define MCI_MASKED_INTS_SDIO	BIT(16) /* RO */

/* MCI_RAW_INTS mask */
#define MCI_RAW_INTS_CD		    BIT(0) /* W1C */
#define MCI_RAW_INTS_RE		    BIT(1) /* W1C */
#define MCI_RAW_INTS_CMD		BIT(2) /* W1C */
#define MCI_RAW_INTS_DTO		BIT(3) /* W1C */
#define MCI_RAW_INTS_TXDR		BIT(4) /* W1C */
#define MCI_RAW_INTS_RXDR		BIT(5) /* W1C */
#define MCI_RAW_INTS_RCRC		BIT(6) /* W1C */
#define MCI_RAW_INTS_DCRC		BIT(7) /* W1C */
#define MCI_RAW_INTS_RTO		BIT(8) /* W1C */
#define MCI_RAW_INTS_DRTO		BIT(9) /* W1C */
#define MCI_RAW_INTS_HTO		BIT(10) /* W1C */
#define MCI_RAW_INTS_FRUN		BIT(11) /* W1C */
#define MCI_RAW_INTS_HLE		BIT(12) /* W1C */
#define MCI_RAW_INTS_SBE_BCI	BIT(13) /* W1C */
#define MCI_RAW_INTS_ACD		BIT(14) /* W1C */
#define MCI_RAW_INTS_EBE		BIT(15) /* W1C */
#define MCI_RAW_INTS_SDIO		BIT(16)  /* W1C */

/* MCI_STATUS mask */
#define MCI_STATUS_FIFO_RX		BIT(0) /* RO */
#define MCI_STATUS_FIFO_TX		BIT(1) /* RO */
#define MCI_STATUS_FIFO_EMPTY	BIT(2) /* RO */
#define MCI_STATUS_FIFO_FULL	BIT(3) /* RO */
#define MCI_STATUS_CARD_STATUS	BIT(8) /* RO */
#define MCI_STATUS_CARD_BUSY	BIT(9) /* RO */
#define MCI_STATUS_DATA_BUSY	BIT(10) /* RO */
#define MCI_STATUS_DMA_ACK		BIT(31) /* RO */
#define MCI_STATUS_DMA_REQ		BIT(32) /* RO */

/* MCI_UHS_REG mask */
#define MCI_UHS_REG_VOLT		BIT(0)  /* RW */
#define MCI_UHS_REG_DDR		    BIT(16) /* RW */

#define MCI_UHS_3_3_VDD         0x0
#define MCI_UHS_1_8_VDD         0x1

/* MCI_CARD_RESET mask */
#define MCI_CARD_RESET_ENABLE	BIT(0) /* RW */

/* MCI_BUS_MODE mask */
#define MCI_BUS_MODE_SWR	BIT(0) /* RW */
#define MCI_BUS_MODE_FB		BIT(1) /* RW */
#define MCI_BUS_MODE_DE		BIT(7) /* RW */

/* MCI_DMAC_STATUS mask */
#define MCI_DMAC_STATUS_TI		BIT(0) /* RW */
#define MCI_DMAC_STATUS_RI		BIT(1) /* RW */
#define MCI_DMAC_STATUS_FBE		BIT(2) /* RW */
#define MCI_DMAC_STATUS_DU		BIT(4) /* RW */
#define MCI_DMAC_STATUS_NIS		BIT(8) /* RW */
#define MCI_DMAC_STATUS_AIS		BIT(9) /* RW */

/* MCI_DMAC_INT_ENA mask */
#define MCI_DMAC_INT_ENA_TI		BIT(0) /* RW */
#define MCI_DMAC_INT_ENA_RI		BIT(1) /* RW */
#define MCI_DMAC_INT_ENA_FBE	BIT(2) /* RW */
#define MCI_DMAC_INT_ENA_DU		BIT(4) /* RW */
#define MCI_DMAC_INT_ENA_CES		BIT(5) /* RW */
#define MCI_DMAC_INT_ENA_NIS		BIT(8) /* RW */
#define MCI_DMAC_INT_ENA_AIS		BIT(9) /* RW */

/* MCI_CARD_THRCTL mask */
#define MCI_CARD_THRCTL_CARDRD		BIT(0) /* RW */
#define MCI_CARD_THRCTL_BUSY_CLR	BIT(1) /* RW */
#define MCI_CARD_THRCTL_CARDWR		BIT(2) /* RW */

/* MCI_UHS_REG_EXT mask */
#define MCI_UHS_REG_EXT_MMC_VOLT	BIT(0) /* RW */
#define MCI_UHS_REG_EXT_CLK_ENA	    BIT(1) /* RW */

/* MCI Register Operations */
#define MCI_BASEADDR(pHost) ((pHost)->config.baseAddr)
#define MCI_READ_REG(pHost, regOff) FtIn32(MCI_BASEADDR(pHost) + (u32)(regOff))
#define MCI_WRITE_REG(pHost, regOff, regValue) FtOut32(MCI_BASEADDR(pHost) + (u32)(regOff), (u32)(regValue))
#define MCI_SET_BIT(pHost, regOff, bit)  FtSetBit32(MCI_BASEADDR(pHost) + (u32)(regOff), (u32)(bit))
#define MCI_CLR_BIT(pHost, regOff, bit)  FtClearBit32(MCI_BASEADDR(pHost) + (u32)(regOff), (u32)(bit))

#ifdef __cplusplus
}
#endif

#endif
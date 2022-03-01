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
 * FilePath: fpcie_common.h
 * Date: 2022-02-10 14:55:11
 * LastEditTime: 2022-02-18 08:57:24
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */


#ifndef DRIVERS_FPCIE_COMMON_H
#define DRIVERS_FPCIE_COMMON_H

#ifdef __cplusplus
extern "C"
{
#endif

#include "fpcie_hw.h"
#include "kernel.h"

/******************** Macros (Inline Functions) Definitions *******************/

/* Command register offsets */

/* PCIe Configuration registers offsets */

/* Vendor ID/Device ID offset */
#define FPCIE_CFG_ID_REG 0x0000

/*  Independent element register */

#define FPCIE_VENDOR_REG            0x0
#define FPCIE_DEVICE_ID_REG		    0x02
#define FPCIE_STATUS_REG            0x6 	
#define PCI_CLASS_DEVICE_REG	    0x0a	/* Device class */
#define FPCIE_CACHE_LINE_SIZE_REG	0x0c	/* 8 bits */
#define FPCIE_LATENCY_TIMER_REG	    0x0d	/* 8 bits */
#define FPCIE_HEADER_TYPE_REG		0x0e	/* Header Type */
#define  FPCIE_HEADER_TYPE_NORMAL   0 
#define  FPCIE_HEADER_TYPE_BRIDGE   1         
#define  FPCIE_HEADER_TYPE_CARDBUS  2
#define FPCIE_SECONDARY_BUS_REG	0x19	/* Secondary bus number */
#define FPCIE_SUBORDINATE_BUS_REG	0x1a	/* Highest bus number behind the bridge */
#define FPCIE_IO_BASE_REG		0x1c	/* I/O range behind the bridge */
#define FPCIE_IO_LIMIT_REG		0x1d
#define FPCIE_IO_LIMIT_UPPER16_REG	0x32

#define FPCIE_MEMORY_BASE_REG		0x20	/* Memory range behind */
#define FPCIE_MEMORY_LIMIT_REG	0x22
#define FPCIE_PREF_BASE_UPPER32_REG	0x28	/* Upper half of prefetchable memory range */
#define FPCIE_PREF_LIMIT_UPPER32_REG	0x2c

#define FPCIE_IO_BASE_UPPER16_REG	0x30	/* Upper half of I/O addresses */
#define FPCIE_CLASS_REVISION	0x0a	/* High 24 bits are class, low 8 revision */

#define FPCIE_INTERRUPT_PIN_REG         0x3d
#define FPCIE_INTERRUPT_LINE_REG        0x3c


#define  FPCIE_COMMAND_REG		    0x04	/* 16 bits */
#define  FPCIE_COMMAND_IO		    0x1	/* Enable response in I/O space */
#define  FPCIE_COMMAND_MEMORY	    0x2	/* Enable response in Memory space */
#define  FPCIE_COMMAND_MASTER	    0x4	/* Enable bus mastering */
#define  FPCIE_COMMAND_SPECIAL	    0x8	/* Enable response to special cycles */
#define  FPCIE_COMMAND_INVALIDATE   0x10	/* Use memory write and invalidate */
#define  FPCIE_COMMAND_VGA_PALETTE  0x20	/* Enable palette snooping */
#define  FPCIE_COMMAND_PARITY	    0x40	/* Enable parity checking */
#define  FPCIE_COMMAND_WAIT	        0x80	/* Enable address/data stepping */
#define  FPCIE_COMMAND_SERR	        0x100	/* Enable SERR */
#define  FPCIE_COMMAND_FAST_BACK	0x200	/* Enable back-to-back writes */

#define FPCIE_HEADER_TYPE_REG		0x0e	/* 8 bits */


#define FPCIE_REVISION_ID_REG		0x08	/* Revision ID */
#define FPCIE_CLASS_PROG_REG		0x09	/* Reg. Level Programming Interface */
#define FPCIE_CLASS_DEVICE_REG	    0x0a	/* Device class */
#define FPCIE_CLASS_CODE_REG		0x0b	/* Device class code */

#define FPCIE_PREF_MEMORY_BASE_REG	0x24	/* Prefetchable memory range behind */
#define FPCIE_PREF_MEMORY_LIMIT_REG	    0x26
#define FPCIE_PREF_LIMIT_UPPER32_REG	    0x2c
#define FPCIE_PREF_RANGE_TYPE_MASK  0x0f
#define FPCIE_PREF_RANGE_TYPE_32    0x00
#define FPCIE_PREF_RANGE_TYPE_64    0x01
#define FPCIE_PREF_RANGE_MASK	    ~0x0f



#define FPCIE_CFG_FUN_NOT_IMP_MASK 0xFFFF
#define FPCIE_CFG_HEADER_TYPE_MASK 0x007F0000


/*
 * Base addresses specify locations in memory or I/O space.
 * Decoded size can be determined by writing a value of
 * 0xffffffff to the register, and reading it back.  Only
 * 1 bits are decoded.
 */
#define FPCIE_BASE_ADDRESS_0	0x10	/* 32 bits */
#define FPCIE_BASE_ADDRESS_1	0x14	/* 32 bits [htype 0,1 only] */
#define FPCIE_BASE_ADDRESS_2	0x18	/* 32 bits [htype 0 only] */
#define FPCIE_BASE_ADDRESS_3	0x1c	/* 32 bits */
#define FPCIE_BASE_ADDRESS_4	0x20	/* 32 bits */
#define FPCIE_BASE_ADDRESS_5	0x24	/* 32 bits */
#define  FPCIE_BASE_ADDRESS_SPACE 0x01	/* 0 = memory, 1 = I/O */
#define  FPCIE_BASE_ADDRESS_SPACE_IO 0x01
#define  FPCIE_BASE_ADDRESS_SPACE_MEMORY 0x00
#define  FPCIE_BASE_ADDRESS_MEM_TYPE_MASK 0x06
#define  FPCIE_BASE_ADDRESS_MEM_TYPE_32	0x00	/* 32 bit address */
#define  FPCIE_BASE_ADDRESS_MEM_TYPE_1M	0x02	/* Below 1M [obsolete] */
#define  FPCIE_BASE_ADDRESS_MEM_TYPE_64	0x04	/* 64 bit address */
#define  FPCIE_BASE_ADDRESS_MEM_PREFETCH	0x08	/* prefetchable? */
#define  FPCIE_BASE_ADDRESS_MEM_MASK	(~0x0fULL)
#define  FPCIE_BASE_ADDRESS_IO_MASK	(~0x03ULL)
#define FPCIE_EP_MIN_APERTURE 128

/* BAR control values applicable to both Endpoint Function and Root Complex */
#define FPCIE_LM_BAR_CFG_CTRL_DISABLED 0x0
#define FPCIE_LM_BAR_CFG_CTRL_IO_32BITS 0x1
#define FPCIE_LM_BAR_CFG_CTRL_MEM_32BITS 0x4
#define FPCIE_LM_BAR_CFG_CTRL_PREFETCH_MEM_32BITS 0x5
#define FPCIE_LM_BAR_CFG_CTRL_MEM_64BITS 0x6
#define FPCIE_LM_BAR_CFG_CTRL_PREFETCH_MEM_64BITS 0x7


/* Header type 0 (normal devices) */
#define FPCIE_CARDBUS_CIS		0x28
#define FPCIE_SUBSYSTEM_VENDOR_ID 0x2c
#define FPCIE_SUBSYSTEM_ID	0x2e
#define FPCIE_ROM_ADDRESS		0x30	/* Bits 31..11 are address, 10..1 reserved */
#define FPCIE_ROM_ADDRESS_ENABLE 0x01
#define FPCIE_ROM_ADDRESS_MASK	(~0x7ffULL)


#define FPCIE_BASE_CLASS_DISPLAY		0x03
#define FPCIE_CLASS_DISPLAY_VGA		0x0300
#define FPCIE_CLASS_DISPLAY_XGA		0x0301
#define FPCIE_CLASS_DISPLAY_3D		0x0302
#define FPCIE_CLASS_DISPLAY_OTHER		0x0380

/* 0x34 same as for htype 0 */
/* 0x35-0x3b is reserved */
#define FPCIE_ROM_ADDRESS1	0x38	/* Same as PCI_ROM_ADDRESS, but for htype 1 */

/*
 * Address Translation Registers
 */
#define FPCIE_AT_BASE FPCIE_REG_OUTBOUND_R0_PATR0_OFFSET
/*
 * Local Management Registers
 */
#define FPCIE_LM_BASE 0x2000

#define FPCIE_CFG_HEADER_O_TYPE 0x0000

/* Endpoint Function BAR Inbound PCIe to AXI Address Translation Register */
#define FPCIE_AT_IB_EP_FUNC_BAR_ADDR0(fn, bar) \
    (FPCIE_AT_BASE + 0x0840 + (fn)*0x0040 + (bar)*0x0008)
#define FPCIE_AT_IB_EP_FUNC_BAR_ADDR1(fn, bar) \
    (FPCIE_AT_BASE + 0x0844 + (fn)*0x0040 + (bar)*0x0008)

/* Endpoint Function f BAR b Configuration Registers */
#define FPCIE_LM_EP_FUNC_BAR_CFG0(fn) \
    (FPCIE_LM_BASE + 0x0240 + (fn)*0x0008)
#define FPCIE_LM_EP_FUNC_BAR_CFG1(fn) \
    (FPCIE_LM_BASE + 0x0244 + (fn)*0x0008)

#define FPCIE_LM_EP_FUNC_BAR_CFG_BAR_APERTURE_MASK(b) \
    (GENMASK(4, 0) << ((b)*8))
#define FPCIE_LM_EP_FUNC_BAR_CFG_BAR_APERTURE(b, a) \
    (((a) << ((b)*8)) & FPCIE_LM_EP_FUNC_BAR_CFG_BAR_APERTURE_MASK(b))
#define FPCIE_LM_EP_FUNC_BAR_CFG_BAR_CTRL_MASK(b) \
    (GENMASK(7, 5) << ((b)*8))
#define FPCIE_LM_EP_FUNC_BAR_CFG_BAR_CTRL(b, c) \
    (((c) << ((b)*8 + 5)) & FPCIE_LM_EP_FUNC_BAR_CFG_BAR_CTRL_MASK(b))

#define FPCIE_REG_EP_C0_PREF_BASE_LIMIT_OFFSET_GET(config_addr, peu_num) \
    (u32)(config_addr + FPCIE_REG_EP_C0_PREF_BASE_LIMIT_OFFSET + ((peu_num + 3) % 3) * 16)

#define FPCIE_REG_EP_C0_MEM_BASE_LIMIT_OFFSET_GET(config_addr, peu_num) \
    (u32)(config_addr + FPCIE_REG_EP_C0_MEM_BASE_LIMIT_OFFSET + ((peu_num + 3) % 3) * 16)

#define FPCIE_BAR_MEM_TYPE_64 1
#define FPCIE_BAR_MEM_TYPE_32 0
#define FPCIE_PRIMARY_BUS_REG 0x18

#ifdef __cplusplus
}
#endif

#endif // !

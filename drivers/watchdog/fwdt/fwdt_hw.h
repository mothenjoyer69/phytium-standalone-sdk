/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-08-25 10:27:42
 * @LastEditTime: 2021-08-26 16:45:20
 * @Description:  This files is for ctrl of watchdog timer functions
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   wangxiaodong 2021/8/25   init
 */
#ifndef BSP_DRIVERS_FWDT_HW_H
#define BSP_DRIVERS_FWDT_HW_H

#ifdef __cplusplus
extern "C"
{
#endif

#include "kernel.h"
#include "ft_io.h"

/* SBSA Generic Watchdog register definitions */

/* refresh frame */
#define FWDT_SBSA_GWDT_WRR		0x000

/* control frame */
#define FWDT_SBSA_GWDT_WCS		0x000  /* WCS register */
#define FWDT_SBSA_GWDT_WOR		0x008
#define FWDT_SBSA_GWDT_WCVL		0x010
#define FWDT_SBSA_GWDT_WCVH		0x014

/* refresh/control frame */
#define FWDT_SBSA_GWDT_W_IIDR	0xfcc
#define FWDT_SBSA_GWDT_IDR		0xfd0

/* Watchdog Control and Status Register */
#define FWDT_SBSA_GWDT_WCS_EN	BIT(0)
#define FWDT_SBSA_GWDT_WCS_WS0	BIT(1)
#define FWDT_SBSA_GWDT_WCS_WS1	BIT(2)

#define FWDT_REFRESH_VALUE  0

#define FWDT_STOP_VALUE  0

/***************** Macros (Inline Functions) Definitions *********************/

/**
 * @name: WDT_READ_REG32
 * @msg:  读取WDT寄存器
 * @param {u32} addr 定时器的基地址
 * @param {u32} reg_offset   定时器的寄存器的偏移
 * @return {u32} 寄存器参数
 */
#define FWDT_READ_REG32(addr, reg_offset) FtIn32((addr) + (u32)(reg_offset))

/**
 * @name: WDT_READ_REG64
 * @msg:  读取WDT寄存器
 * @param {u32} addr 定时器的基地址
 * @param {u32} reg_offset   定时器的寄存器的偏移
 * @return {u64} 寄存器参数
 */
#define FWDT_READ_REG64(addr, reg_offset) FtIn64((addr) + (u64)(reg_offset))

/**
 * @name: WDT_WRITE_REG32
 * @msg:  写入WDT寄存器
 * @param {u32} addr 定时器的基地址
 * @param {u32} reg_offset   定时器的寄存器的偏移
 * @param {u32} reg_value    写入寄存器参数
 * @return {void}
 */
#define FWDT_WRITE_REG32(addr, reg_offset, reg_value) FtOut32((addr) + (u32)(reg_offset), (u32)(reg_value))

#define FWDT_START(addr, regVal)        FWDT_WRITE_REG32(addr, FWDT_SBSA_GWDT_WCS, (regVal))
#define FWDT_STOP(addr, regVal)         FWDT_WRITE_REG32(addr, FWDT_SBSA_GWDT_WCS, (regVal))

#define FWDT_SET_TIMEOUT(addr, regVal)  FWDT_WRITE_REG32(addr, FWDT_SBSA_GWDT_WOR, (u32)((WDT_CLK) * (regVal)))

#define FWDT_REFRESH(addr, regVal)      FWDT_WRITE_REG32(addr, FWDT_SBSA_GWDT_WRR, (regVal))

#define FWDT_READ_WCS(addr)  FWDT_READ_REG32(addr, FWDT_SBSA_GWDT_WCS)
#define FWDT_READ_WOR(addr)  FWDT_READ_REG32(addr, FWDT_SBSA_GWDT_WOR)
#define FWDT_READ_WCV(addr)  FWDT_READ_REG64(addr, FWDT_SBSA_GWDT_WCVL)

/**
 * @name: FWdtReadWCVH
 * @msg:  Read wdt wcvh register value. wcvl and wclh register stores the comparison value of the watchdog count. 
 *          timeout value = comparison value - sys_cnt.
 * @return {void} 
 * @param {uintptr} addr,  pointer to a WdtCtrl base addr.
 */

static inline u32 FWdtReadWCVH(uintptr addr)
{
    return FWDT_READ_REG32(addr, FWDT_SBSA_GWDT_WCVH);
}

/**
 * @name: FWdtReadWCVL
 * @msg:  Read wdt wcvl register value. wcvl and wclh register stores the comparison value of the watchdog count. 
 *          timeout value = comparison value - sys_cnt.
 * @return {void} 
 * @param {uintptr} addr,  pointer to a WdtCtrl base addr.
 */
static inline u32 FWdtReadWCVL(uintptr addr)
{
    return FWDT_READ_REG32(addr, FWDT_SBSA_GWDT_WCVL);
}

/**
 * @name: FWdtReadWOR
 * @msg:  Read wdt wor register value. used to set timeout value, wor + sys_cnt = wcv.
 * @return {void} 
 * @param {uintptr} addr,  pointer to a WdtCtrl base addr.
 */
static inline u32 FWdtReadWOR(uintptr addr)
{
    return FWDT_READ_REG32(addr, FWDT_SBSA_GWDT_WOR);
}

/**
 * @name: FWdtReadWCS
 * @msg:  Read wdt wcs register value. wcs is control and state register. bit0 enable(1) or disable(0) wdt.
 * @return {void} 
 * @param {uintptr} addr,  pointer to a WdtCtrl base addr.
 */
static inline u32 FWdtReadWCS(uintptr addr)
{
    return FWDT_READ_REG32(addr, FWDT_SBSA_GWDT_WCS);
}

#ifdef __cplusplus
}
#endif

#endif
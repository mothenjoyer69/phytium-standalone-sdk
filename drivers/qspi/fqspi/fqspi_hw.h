/*
 * Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-07-19 11:13:54
 * @LastEditTime: 2021-11-12 09:37:25
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 
 * 1.1    wangxiaodong  2021.11.12  re-construct
 */

#ifndef BSP_DRIVERS_NOR_FQSPI_HW_H
#define BSP_DRIVERS_NOR_FQSPI_HW_H

#ifdef __cplusplus
extern "C"
{
#endif

#include "ft_io.h"
#include "kernel.h"

/* register definition */
#define FQSPI_REG_CAP_OFFSET (0x00)       /* Flash capacity setting register */
#define FQSPI_REG_RD_CFG_OFFSET (0x04)    /* Address access reads configuration registers */
#define FQSPI_REG_WR_CFG_OFFSET (0x08)    /* Write buffer flush register */
#define FQSPI_REG_FLUSH_OFFSET (0x0C)     /* Write buffer flush register */
#define FQSPI_REG_CMD_PORT_OFFSET (0x10)  /* Command port register */
#define FQSPI_REG_ADDR_PORT_OFFSET (0x14) /* Address port register */
#define FQSPI_REG_HD_PORT_OFFSET (0x18)   /* Upper bit port register */
#define FQSPI_REG_LD_PORT_OFFSET (0x1C)   /* low bit port register */
#define FQSPI_REG_FUN_SET_OFFSET (0x20)   /* CS setting register  */
#define FQSPI_REG_WIP_RD_OFFSET (0x24)    /* WIP reads the Settings register */
#define FQSPI_REG_WP_OFFSET (0x28)        /* WP register */
#define FQSPI_REG_MODE_OFFSET (0x2C)      /* Mode setting register */

/* FQSPI_CAP */
#define FQSPI_CAP_FLASH_NUM(data) ((data) << 3) /* Flash number */
#define FQSPI_CAP_FLASH_CAP(data) ((data) << 0) /*  The flash capacity */

#define FQSPI_CAP_FLASH_NUM_MASK   GENMASK(4, 3)
#define FQSPI_CAP_FLASH_CAP_MASK   GENMASK(2, 0)

/* RD_CFG */
#define FQSPI_RD_CFG_CMD(data) ((data) << 24)       /* Read Command */
#define FQSPI_RD_CFG_THROUGH(data) ((data) << 23)   /* The programming flag in the status register */
#define FQSPI_RD_CFG_TRANSFER(data) ((data) << 20)  /* rd_tranfer region */
#define FQSPI_RD_CFG_ADDR_SEL(data) ((data) << 19)  /* rd_addr_sel region*/
#define FQSPI_RD_CFG_LATENCY(data) ((data) << 18)   /* rd_latency region*/
#define FQSPI_RD_CFG_MODE_BYTE(data) ((data) << 17) /* mode byte region*/
#define FQSPI_RD_CFG_CMD_SIGN(data) ((data) << 9)   /* cmd_sign region*/
#define FQSPI_RD_CFG_DUMMY(data) ((data) << 4)      /* dummy region*/
#define FQSPI_RD_CFG_D_BUFFER(data) ((data) << 3)   /* d_buffer region*/
#define FQSPI_RD_CFG_SCK_SEL(data) ((data) << 0)    /* rd_sck_sel region*/

#define FQSPI_RD_CFG_CMD_MASK        GENMASK(31, 24)
#define FQSPI_RD_CFG_SCK_SEL_MASK    GENMASK(2, 0)
#define FQSPI_RD_CFG_TRANSFER_MASK   GENMASK(22, 20)
#define FQSPI_RD_CFG_ADDR_SEL_MASK   FQSPI_RD_CFG_ADDR_SEL(0x1)
#define FQSPI_RD_CFG_DUMMY_MASK      GENMASK(8, 4)

/* FQSPI_WR_CFG */
#define FQSPI_WR_CFG_CMD(data) ((data) << 24)
#define FQSPI_WR_CFG_WAIT(data) ((data) << 9)
#define FQSPI_WR_CFG_THROUGH(data) ((data) << 8)
#define FQSPI_WR_CFG_TRANSFER(data) ((data) << 5)
#define FQSPI_WR_CFG_ADDRSEL(data) ((data) << 4)
#define FQSPI_WR_CFG_MODE(data) ((data) << 3)
#define FQSPI_WR_CFG_SCK_SEL(data) ((data) << 0)

#define FQSPI_WR_CFG_CMD_MASK        GENMASK(31, 24)
#define FQSPI_WR_CFG_SCK_SEL_MASK    GENMASK(2, 0)
#define FQSPI_WR_CFG_ADDRSEL_MASK    FQSPI_WR_CFG_ADDRSEL(0x1)

/* FQSPI_CMD_PORT */
#define FQSPI_CMD_PORT_CMD(data) ((data) << 24)
#define FQSPI_CMD_PORT_WAIT(data) ((data) << 22)
#define FQSPI_CMD_PORT_THROUGH(data) ((data) << 21)
#define FQSPI_CMD_PORT_CS(data) ((data) << 19)
#define FQSPI_CMD_PORT_TRANSFER(data) ((data) << 16)
#define FQSPI_CMD_PORT_CMD_ADDR(data) ((data) << 15)
#define FQSPI_CMD_PORT_LATENCY(data) ((data) << 14)
#define FQSPI_CMD_PORT_DATA_TRANS(data) ((data) << 13)
#define FQSPI_CMD_PORT_ADDR_SEL(data) ((data) << 12)
#define FQSPI_CMD_PORT_DUMMY(data) ((data) << 7)
#define FQSPI_CMD_PORT_P_BUFFER(data) ((data) << 6)
#define FQSPI_CMD_PORT_RW_NUM(data) ((data) << 3)
#define FQSPI_CMD_PORT_CLK_SEL(data) ((data) << 0)

#define FQSPI_CMD_PORT_RW_NUM_MASK   GENMASK(5, 3)
#define FQSPI_CMD_PORT_CLK_SEL_MASK  GENMASK(2, 0)
#define FQSPI_CMD_PORT_CS_MASK       GENMASK(20, 19)
#define FQSPI_CMD_PORT_CMD_MASK      GENMASK(31, 24)
#define FQSPI_CMD_PORT_ADDR_SEL_MASK FQSPI_CMD_PORT_ADDR_SEL(0x1)

/* FQSPI_FUN_SET */
#define FQSPI_FUN_SET_CS_HOLD(data) ((data) << 24)
#define FQSPI_FUN_SET_CS_SETUP(data) ((data) << 16)
#define FQSPI_FUN_SET_CS_DELAY(data) ((data) << 0)

/* FQSPI_WIP_RD */
#define FQSPI_WIP_RD_CMD(data) ((data) << 24)
#define FQSPI_WIP_RD_TRANSFER(data) ((data) << 3)
#define FQSPI_WIP_RD_SCK_SEL(data) ((data) << 0)

/* FQSPI_WP */
#define FQSPI_WP_EN(data) ((data) << 17)
#define FQSPI_WP_WP(data) ((data) << 16)
#define FQSPI_WP_HOLD(data) ((data) << 8)
#define FQSPI_WP_SETUP(data) ((data) << 0)

/* FQSPI_MODE */
#define FQSPI_MODE_VALID(data) ((data) << 8)
#define FQSPI_MODE_MODE(data) ((data) << 0)

typedef enum
{
    FQSPI_CMD_READ = 0x01,
    FQSPI_CMD_WRITE = 0x02,
}FQspiCmdFlags;

/**
 * @name: FQSPI_READ_REG32
 * @msg:  读取FQSPI寄存器
 * @param {u32} addr 定时器的基地址
 * @param {u32} reg_offset   定时器的寄存器的偏移
 * @return {u32} 寄存器参数
 */
#define FQSPI_READ_REG32(addr, reg_offset) FtIn32((addr) + (u32)(reg_offset))

/**
 * @name: FQSPI_WRITE_REG32
 * @msg:  写入FQSPI寄存器
 * @param {u32} addr 定时器的基地址
 * @param {u32} reg_offset   定时器的寄存器的偏移
 * @param {u32} reg_value    写入寄存器参数
 * @return {void}
 */
#define FQSPI_WRITE_REG32(addr, reg_offset, reg_value) FtOut32(addr + (u32)reg_offset, (u32)reg_value)


/* FQSPI Register Operations */
#define FQSPI_CAP_WRITE(addr, reg_val)          FQSPI_WRITE_REG32(addr, FQSPI_REG_CAP_OFFSET, reg_val)
#define FQSPI_CAP_READ(addr)                    FQSPI_READ_REG32(addr, FQSPI_REG_CAP_OFFSET)
#define FQSPI_CMD_WRITE(addr, reg_val)          FQSPI_WRITE_REG32(addr, FQSPI_REG_CMD_PORT_OFFSET, reg_val) 
#define FQSPI_CMD_READ(addr)                   FQSPI_READ_REG32(addr, FQSPI_REG_CMD_PORT_OFFSET)
#define FQSPI_LD_WRITE(addr, reg_val)          FQSPI_WRITE_REG32(addr, FQSPI_REG_LD_PORT_OFFSET, reg_val)  
#define FQSPI_LD_READ(addr)                    FQSPI_READ_REG32(addr, FQSPI_REG_LD_PORT_OFFSET)
#define FQSPI_RD_CFG_WRITE(addr, reg_val)      FQSPI_WRITE_REG32(addr, FQSPI_REG_RD_CFG_OFFSET, reg_val)  
#define FQSPI_RD_CFG_READ(addr)                FQSPI_READ_REG32(addr, FQSPI_REG_RD_CFG_OFFSET)
#define FQSPI_WR_CFG_WRITE(addr, reg_val)      FQSPI_WRITE_REG32(addr, FQSPI_REG_WR_CFG_OFFSET, reg_val)
#define FQSPI_WR_CFG_READ(addr)                FQSPI_READ_REG32(addr, FQSPI_REG_WR_CFG_OFFSET)

#define FQSPI_FLUSH(addr)                      FQSPI_WRITE_REG32(addr, FQSPI_REG_FLUSH_OFFSET, 0x1)
#define FQSPI_CMD_ADDR_WRITE(addr, reg_val)    FQSPI_WRITE_REG32(addr, FQSPI_REG_ADDR_PORT_OFFSET, reg_val)
#define FQSPI_CMD_ADDR_READ(addr)              FQSPI_READ_REG32(addr, FQSPI_REG_ADDR_PORT_OFFSET)

#define FQSPI_MODE_CFG_WRITE(addr, reg_val)       FQSPI_WRITE_REG32(addr, FQSPI_REG_MODE_OFFSET, reg_val)
#define FQSPI_MODE_CFG_READ(addr)               FQSPI_READ_REG32(addr, FQSPI_REG_MODE_OFFSET)
#define FQSPI_WIP_CFG_READ(addr)                FQSPI_READ_REG32(addr, FQSPI_REG_WIP_RD_OFFSET)

#define FQSPI_DAT_WRITE(addr, dat)              FtOut32((addr), (u32)(dat))

/* Lowlayer API */
FError FQspiGetLdPortData(uintptr addr, u8 *buf, size_t len);
FError FQspiSetLdPortData(uintptr addr, const u8 *buf, size_t len);

#ifdef __cplusplus
}
#endif

#endif
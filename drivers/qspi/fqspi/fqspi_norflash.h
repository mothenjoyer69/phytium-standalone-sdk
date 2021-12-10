/*
 * Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-07-20 08:13:49
 * @LastEditTime: 2021-11-12 08:38:05
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.1    wangxiaodong  2021.11.12  re-construct
 */

#ifndef BSP_DRIVERS_FQSPI_H
#define BSP_DRIVERS_FQSPI_H

#ifdef __cplusplus
extern "C"
{
#endif

#include "kernel.h"
#include "ft_types.h"
#include "ft_error_code.h"
#include "ft_debug.h"

#define FQSPI_SUCCESS      FT_SUCCESS  
#define FQSPI_INVAL_PARAM  FT_MAKE_ERRCODE(ErrModBsp, ErrBspQSpi, BIT(1))
#define FQSPI_NOT_READY    FT_MAKE_ERRCODE(ErrModBsp, ErrBspQSpi, BIT(2))
#define FQSPI_NOT_ALLIGN   FT_MAKE_ERRCODE(ErrModBsp, ErrBspQSpi, BIT(3))
#define FQSPI_NOT_SUPPORT  FT_MAKE_ERRCODE(ErrModBsp, ErrBspQSpi, BIT(4))
#define FQSPI_TIMEOUT      FT_MAKE_ERRCODE(ErrModBsp, ErrBspQSpi, BIT(5))

#define FQSPI_DEBUG_TAG "FQSPI"
#define FQSPI_ERROR(format, ...)   FT_DEBUG_PRINT_E(FQSPI_DEBUG_TAG, format, ##__VA_ARGS__)
#define FQSPI_WARN(format, ...)   FT_DEBUG_PRINT_W(FQSPI_DEBUG_TAG, format, ##__VA_ARGS__)
#define FQSPI_INFO(format, ...) FT_DEBUG_PRINT_I(FQSPI_DEBUG_TAG, format, ##__VA_ARGS__)
#define FQSPI_DEBUG(format, ...) FT_DEBUG_PRINT_D(FQSPI_DEBUG_TAG, format, ##__VA_ARGS__)

/* FQSPI Trasnfer mode */
typedef enum
{
    FQSPI_TRANSFER_1_1_1 = 0x0,
    FQSPI_TRANSFER_1_1_2 = 0x1,
    FQSPI_TRANSFER_1_1_4 = 0x2,
    FQSPI_TRANSFER_1_2_2 = 0x3,
    FQSPI_TRANSFER_1_4_4 = 0x4,
    FQSPI_TRANSFER_2_2_2 = 0x5,
    FQSPI_TRANSFER_4_4_4 = 0x6
}FQspiTransferMode;

/* FQSPI Flash Capcity type */
typedef enum
{
    FQSPI_FLASH_CAP_4MB = 0b000,
    FQSPI_FLASH_CAP_8MB = 0b001,
    FQSPI_FLASH_CAP_16MB = 0b010,
    FQSPI_FLASH_CAP_32MB = 0b011,
    FQSPI_FLASH_CAP_64MB = 0b100,
    FQSPI_FLASH_CAP_128MB = 0b101,
    FQSPI_FLASH_CAP_256MB = 0b110,
} FQspiFlashCapcityType;

typedef enum
{
    FQSPI_SCK_DIV_128 = 0x0,
    FQSPI_SCK_DIV_2 = 0x1,
    FQSPI_SCK_DIV_4 = 0x2,
    FQSPI_SCK_DIV_8 = 0x3,
    FQSPI_SCK_DIV_16 = 0x4,
    FQSPI_SCK_DIV_32 = 0x5,
    FQSPI_SCK_DIV_64 = 0x6
}FQspiSckDivType;

/* FQSPI Address type */
typedef enum
{
    FQSPI_ADDR_SEL_3 = 0x0,
    FQSPI_ADDR_SEL_4 = 0x1,
}FQspiAddrType;


#define FQSPI_FLASH_CMD_WRR 0x01        /* Write status register */
#define FQSPI_FLASH_CMD_PP 0x02         /* Page program */
#define FQSPI_FLASH_CMD_READ 0x03       /* Normal read data bytes */
#define FQSPI_FLASH_CMD_WRDI 0x04       /* Write disable */
#define FQSPI_FLASH_CMD_RDSR1 0x05      /* Read status register */
#define FQSPI_FLASH_CMD_WREN 0x06       /* Write enable */
#define FQSPI_FLASH_CMD_RDSR2 0x07      /* Read status register */
#define FQSPI_FLASH_CMD_FAST_READ 0x0B  /* Fast read data bytes */
#define FQSPI_FLASH_CMD_4FAST_READ 0x0C /* Fast read data bytes */
#define FQSPI_FLASH_CMD_4PP 0x12        /* Page program */
#define FQSPI_FLASH_CMD_4READ 0x13      /* Normal read data bytes */
#define FQSPI_FLASH_CMD_P4E 0x20        /* Erase 4kb sector */
#define FQSPI_FLASH_CMD_4P4E 0x21       /* Erase 4kb sector */
#define FQSPI_FLASH_CMD_QPP 0x32        /* Quad Page program */
#define FQSPI_FLASH_CMD_4QPP 0x34       /* Quad Page program */
#define FQSPI_FLASH_CMD_RDCR 0x35       /* Read config register */
#define FQSPI_FLASH_CMD_BE 0x60         /* Bulk erase */
#define FQSPI_FLASH_CMD_RDAR 0x65       /* Read Any Register  */
#define FQSPI_FLASH_CMD_QOR 0x6B        /* Quad read data bytes */
#define FQSPI_FLASH_CMD_4QOR 0x6C       /* Quad read data bytes */
#define FQSPI_FLASH_CMD_WRAR 0x71       /* Write Any Register  */
#define FQSPI_FLASH_CMD_RDID 0x9F       /* Read JEDEC ID */
#define FQSPI_FLASH_CMD_4BAM 0xB7       /* Enter 4 Bytes Mode */
#define FQSPI_FLASH_CMD_4BE 0xC7        /* Bulk erase */
#define FQSPI_FLASH_CMD_SE 0xD8         /* Sector erase */
#define FQSPI_FLASH_CMD_4SE 0xDC        /* Sector erase */
#define FQSPI_FLASH_CMD_4BEX 0xE9       /* Exit 4 Bytes Mode */
#define FQSPI_FLASH_CMD_QIOR 0xEB       /* Quad read data bytes */
#define FQSPI_FLASH_CMD_4QIOR 0xEC      /* Quad read data bytes */
#define FQSPI_FLASH_CMD_SFDP 0x5A       /* Read JEDEC Serial Manu ID */
#define FQSPI_CMD_ENABLE_RESET 0x66     /* Software Reset Enable */
#define FQSPI_CMD_RESET 0x99            /* Software Reset */

#define FQSPI_BUSY_TIMEOUT_US    1000000
#define FQSPI_QUAD_READ_MODE_SET    0xF0A0 /* FLASH XIP MODE */
#define FQSPI_QUAD_READ_MODE_CMD    0xA0  /* FLASH XIP MODE CMD SIGN */
#define FQSPI_NOR_FLASH_STATE_BUSY  BIT(0)

typedef enum
{
    FQSPI_READ_STATE_READ = 0x0,
    FQSPI_READ_STATE_QUAD = 0x1
}FQspiReadState;


typedef struct
{
    u32 instance_id;  /* Id of device */
    uintptr base_addr; /* Base address of qspi */
    uintptr mem_start; /* Start address of qspi memory */
    u32 trans_protocol;   /* Transfer protocol */
    u32 capacity;    /* Flash capacity */
    u32 addr_mode;    /* Addr mode: 3 byte/4 byte */
    u32 clk_div;      /* Clock div */
    u32 dev_num;      /* Qspi device number */
    u32 channel;     /* channel number */
    u32 bit_width;    /* Transfer unit width */
    FQspiReadState flash_state;  /* read state of FQSPI flash */
} FQspiConfig;

typedef struct
{
    FQspiConfig config;
    u32 is_ready;         /**< Device is initialized and ready */
    u32 flash_size;  /* size of QSPI flash */
} FQspiCtrl;

/* 获取FQSPI驱动的默认配置参数 */
const FQspiConfig *FQspiLookupConfig(u32 instance_id);

/* 读FQSPI寄存器的值 */
FError FQspiReadReg(FQspiCtrl *pctrl, u8 command, u8 *buf, size_t len);

/* 写FQSPI寄存器的值 */
FError FQspiWriteReg(FQspiCtrl *pctrl, u8 command, const u8 *buf, size_t len);

/* 读norflash数据 */
FError FQspiNorFlashRead(FQspiCtrl *pctrl, u8 command, u32 chip_addr, u8 *buf, size_t len);

/* 写norflash数据 */
FError FQspiNorFlashWrite(FQspiCtrl *pctrl, u8 command, u32 chip_addr, const u8 *buf, size_t len);

/* 擦除norflash数据 */
FError FQspiNorFlashErase(FQspiCtrl *pctrl, u8 command, u32 offset);

/* FQSPI写使能 */
FError FQspiEnableWrite(FQspiCtrl *pctrl);

/* FQSPI写失能 */
FError FQspiDisableWrite(FQspiCtrl *pctrl);

/* 设置FQSPI外接flash容量和连接个数 */
void FQspiSetCapacityAndNum(FQspiCtrl *pctrl);

/* 等待FQSPI指令 */
FError FQspiWaitForCmd(FQspiCtrl *pctrl);

/* FQSPI驱动初始化 */
FError FQspiCfgInitialize(FQspiCtrl *pctrl, const FQspiConfig *input_config_p);

/* FQSPI驱动去初始化，清零实例数据 */
void FQspiDeInitialize(FQspiCtrl *pctrl);

/* 拷贝norflash数据 */
size_t FQspiNorFlashMemcpy(FQspiCtrl *pctrl, void *dst, void *src, size_t len);

/* FQSPI数据传输 */
FError FQspiTransfer(FQspiCtrl *pctrl, const u8 *write_buf, size_t write_size,
                  u8 *read_buf, size_t read_size);

#ifdef __cplusplus
}
#endif

#endif

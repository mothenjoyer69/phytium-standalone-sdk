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
 * FilePath: fqspi_flash.h
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-07-12 16:20:55
 * Description:  
 * This file is for S25FS256, GD25Q256, GD25Q64 norflash program, includes reading and writing registers and data, 
 * Users can refer to this file to adapt chips from other manufacturers.
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.1   wangxiaodong  2021.11.12  re-construct
 * 1.2   wangxiaodong  2022.3.27   re-construct
 * 1.3   wangxiaodong  2022.7.5    adapt to e2000
 */

#ifndef BSP_DRIVERS_FQSPI_FLASH_H
#define BSP_DRIVERS_FQSPI_FLASH_H

#ifdef __cplusplus
extern "C"
{
#endif

#include "kernel.h"
#include "ft_types.h"
#include "ft_error_code.h"
#include "fqspi.h"

#define FQSPI_FLASH_CMD_WRR 0x01        /* Write status register */
#define FQSPI_FLASH_CMD_PP 0x02         /* Page program */
#define FQSPI_FLASH_CMD_READ 0x03       /* Normal read data bytes */
#define FQSPI_FLASH_CMD_WRDI 0x04       /* Write disable */
#define FQSPI_FLASH_CMD_RDSR1 0x05      /* Read status register */
#define FQSPI_FLASH_CMD_WREN 0x06       /* Write enable */
#define FQSPI_FLASH_CMD_RDSR2 0x07      /* Read status register */
#define FQSPI_FLASH_CMD_FAST_READ 0x0B  /* Fast read data bytes */
#define FQSPI_FLASH_CMD_4FAST_READ 0x0C /* Fast read data bytes */
#define FQSPI_FLASH_CMD_DUAL_READ 0xBB  /* Dual read data bytes */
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

#define FQSPI_BUSY_TIMEOUT_US           1000000
#define FQSPI_NOR_FLASH_STATE_BUSY      BIT(0)

/* Manufacturer and Device ID */
typedef struct
{
    u8 manufacturer_id; /* Manufacturer Id of device */
    u8 device_id_msb;   /* Device Id of device */
    u8 device_id_lsb;   /* Device Id of device */
    u8 id_cfi_length;   /* ID-CFI Length */
    u8 sector_size;     /* Physical Sector Architecture*/
    u8 family_id;       /* family Id of device */
} FQspiFlashId;

/* Read some flash information */
FError FQspiFlashSpecialInstruction(FQspiCtrl *pctrl, u8 cmd, u8 *buf, size_t len);

/* read flash sfdp-Serial Flash Discoverable Parameter */
FError FQspiFlashReadSfdp(FQspiCtrl *pctrl, u32 offset, u8 *buf, size_t len);

/* read flash register */
FError FQspiFlashReadReg(FQspiCtrl *pctrl, u32 offset, u8 *buf, size_t len);

/* write flash register */
FError FQspiFlashWriteReg(FQspiCtrl *pctrl, u8 command, const u8 *buf, size_t len);

/* read flash data config */
FError FQspiFlashReadDataConfig(FQspiCtrl *pctrl, u8 command);

/* read flash data */
size_t FQspiFlashReadData(FQspiCtrl *pctrl, u32 chip_addr, u8 *buf, size_t len);

/* write flash data */
FError FQspiFlashWriteData(FQspiCtrl *pctrl, u8 command, u32 chip_addr, const u8 *buf, size_t len);

/* flash erase */
FError FQspiFlashErase(FQspiCtrl *pctrl, u8 command, u32 offset);

/* flash write enable */
FError FQspiFlashEnableWrite(FQspiCtrl *pctrl);

/* flash write disable */
FError FQspiFlashDisableWrite(FQspiCtrl *pctrl);

/* wait flash command execution complete */
FError FQspiFlashWaitForCmd(FQspiCtrl *pctrl);

/* read flash data use register port */
FError FQspiFlashPortReadData(FQspiCtrl *pctrl, u8 cmd, u32 chip_addr, u8 *buf, size_t len);

/* write flash data use register port */
FError FQspiFlashPortWriteData(FQspiCtrl *pctrl, u8 cmd, u32 chip_addr, u8 *buf, size_t len);


#ifdef __cplusplus
}
#endif

#endif

/*
 * Copyright : (C) 2024 Phytium Information Technology, Inc.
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
 * FilePath: memory_
 * Created Date: 2024-04-29 14:22:47
 * Last Modified: 2024-06-17 19:50:41
 * Description:  This file is for
 * 
 * Modify History:
 *  Ver      Who        Date               Changes
 * -----  ----------  --------  ---------------------------------
 */

#ifndef MEMORY_LAYOUT_H
#define MEMORY_LAYOUT_H



#if defined __cplusplus
extern "C" {
#endif

/*slave core0*/
#define SLAVE00_IMAGE_NUM                0          /*镜像位置与amp_config.json中编译排序对应*/
#define SLAVE00_SOURCE_TABLE_ADDR        0xc0000000
#define SLAVE00_SOURCE_TABLE_SIZE        SLAVE00_KICK_IO_ADDR - SLAVE00_SOURCE_TABLE_ADDR
#define SLAVE00_KICK_IO_ADDR             0xc0020000
#define SLAVE00_KICK_IO_SIZE             SLAVE00_SHARE_MEM_ADDR - SLAVE00_KICK_IO_ADDR
/* MEM = |tx vring|rx vring|share ................ buffer| */
#define SLAVE00_SHARE_MEM_ADDR           0xc1000000
#define SLAVE00_SHARE_MEM_SIZE           0x1000000
#define SLAVE00_VRING_SIZE               (SLAVE00_SHARE_MEM_SIZE >> 2)
#define SLAVE00_VRING_NUM                0x100
#define SLAVE00_TX_VRING_ADDR            0xc1000000
#define SLAVE00_RX_VRING_ADDR            (SLAVE00_TX_VRING_ADDR + SLAVE00_VRING_SIZE/2)

#define SLAVE00_SOURCE_TABLE_ATTRIBUTE   (MT_NORMAL|MT_P_RW_U_RW)
#define SLAVE00_SHARE_BUFFER_ATTRIBUTE   (MT_NORMAL|MT_P_RW_U_RW)

/*slave core1*/
#define SLAVE01_IMAGE_NUM                1          /*镜像位置与amp_config.json中编译排序对应*/
#define SLAVE01_SOURCE_TABLE_ADDR        0xc8000000
#define SLAVE01_SOURCE_TABLE_SIZE        SLAVE01_KICK_IO_ADDR - SLAVE01_SOURCE_TABLE_ADDR
#define SLAVE01_KICK_IO_ADDR             0xc8020000
#define SLAVE01_KICK_IO_SIZE             SLAVE01_SHARE_MEM_ADDR - SLAVE01_KICK_IO_ADDR
/* MEM = |tx vring|rx vring|share buffer| */
#define SLAVE01_SHARE_MEM_ADDR           0xc9000000
#define SLAVE01_SHARE_MEM_SIZE           0x1000000
#define SLAVE01_VRING_SIZE               (SLAVE01_SHARE_MEM_SIZE >> 2)
#define SLAVE01_VRING_NUM                0x100
#define SLAVE01_TX_VRING_ADDR            0xc9000000
#define SLAVE01_RX_VRING_ADDR            (SLAVE01_TX_VRING_ADDR + SLAVE01_VRING_SIZE/2)

#define SLAVE01_SOURCE_TABLE_ATTRIBUTE   (MT_NORMAL|MT_P_RW_U_RW)
#define SLAVE01_SHARE_BUFFER_ATTRIBUTE   (MT_NORMAL|MT_P_RW_U_RW)

#if defined __cplusplus
}
#endif

#endif /* MEMORY_LAYOUT_H */

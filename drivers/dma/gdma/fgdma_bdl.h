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
 * FilePath: fgdma_bdl.h
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 08:29:32
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */


#ifndef DRIVERS_DMA_GDMA_BDL_H
#define DRIVERS_DMA_GDMA_BDL_H

#ifdef __cplusplus
extern "C"
{
#endif

#include "ft_types.h"

    struct FGdmaBdlDesc
    {
        u32 desc_src_addr_l; //0x0
        u32 desc_src_addr_h; //0x4
        u32 desc_dst_addr_l; //0x8
        u32 desc_dst_addr_h; //0xc
        u32 desc_src_tc;     //0x10
        u32 desc_dst_tc;     //0x14
        u32 desc_data_len;   //0x18
        u32 desc_rise_irq;   //0x1c
    } __attribute__((__packed__));

#ifdef __cplusplus
}
#endif

#endif // !
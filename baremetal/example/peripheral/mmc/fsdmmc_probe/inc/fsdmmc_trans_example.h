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
 * FilePath: fsdmmc_trans_example.h
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:42:31
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#ifndef EXAMPLE_MMC_FSDMMC_TRANS_EX_H
#define EXAMPLE_MMC_FSDMMC_TRANS_EX_H

#ifdef __cplusplus
extern "C"
{
#endif

int FSdmmcHostInit(void);
int FSdmmcHostDetectCard(void);
int FSdmmcHostRead(u32 blk_no, u32 blk_num);
int FSdmmcHostWrite(u32 blk_no, u32 blk_num, char *strs[], u32 str_num);

#ifdef __cplusplus
}
#endif

#endif
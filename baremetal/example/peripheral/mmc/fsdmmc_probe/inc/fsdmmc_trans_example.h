/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-11-23 10:12:31
 * @LastEditTime: 2021-12-03 09:40:21
 * @Description:  This files is for 
 * 
 * @Modify History: 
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
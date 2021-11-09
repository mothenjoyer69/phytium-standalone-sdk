/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-11-02 10:18:33
 * @LastEditTime: 2021-11-08 17:51:27
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#ifndef  EXAMPLE_FSPIM_NOR_FLASH_H
#define  EXAMPLE_FSPIM_NOR_FLASH_H

#ifdef __cplusplus
extern "C"
{
#endif

int FSpimNorflashInit();
int FSpimNorflashDump();
int FSpimNorflashDeInit();
int FSpimDriverInfo();

#ifdef __cplusplus
}
#endif

#endif
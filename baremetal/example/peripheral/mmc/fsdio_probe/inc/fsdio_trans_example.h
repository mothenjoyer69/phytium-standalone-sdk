/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-11-23 10:12:31
 * @LastEditTime: 2021-11-23 17:53:35
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#ifndef EXAMPLE_MMC_FSDIO_TRANS_EX_H
#define EXAMPLE_MMC_FSDIO_TRANS_EX_H

#ifdef __cplusplus
extern "C"
{
#endif

int FSdioHostInit(void);
int FSdioHostDetectCard(void);

#ifdef __cplusplus
}
#endif

#endif
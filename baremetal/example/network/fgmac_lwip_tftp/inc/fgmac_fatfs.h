/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-11-12 15:18:07
 * @LastEditTime: 2021-11-12 16:09:51
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#ifndef  EXAMPLE_FGMAC_FATFS_H
#define  EXAMPLE_FGMAC_FATFS_H

#ifdef __cplusplus
extern "C"
{
#endif

#define FGMAC_FATFS_FILE_SIZE       128

int FGmacFatfsSetup(const char *mount_point);
int FGmacFatfsCreateFile(const char *file_name);
int FGmacFatfsReadFile(const char *file_name, size_t len);

#ifdef __cplusplus
}
#endif

#endif
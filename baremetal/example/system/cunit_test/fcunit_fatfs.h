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
#ifndef  EXAMPLE_FCUNIT_FATFS_H
#define  EXAMPLE_FCUNIT_FATFS_H

#ifdef __cplusplus
extern "C"
{
#endif
/* file system */
#include "ff.h"
#include "ft_types.h"
#include "ft_debug.h"

#define FCUNIT_FATFS_FILE_SIZE       4096

#define FCUNIT_DEBUG_TAG "FCUNIT"
#define FCUNIT_ERROR(format, ...)   FT_DEBUG_PRINT_E(FCUNIT_DEBUG_TAG, format, ##__VA_ARGS__)
#define FCUNIT_INFO(format, ...)    FT_DEBUG_PRINT_I(FCUNIT_DEBUG_TAG, format, ##__VA_ARGS__)
#define FCUNIT_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FCUNIT_DEBUG_TAG, format, ##__VA_ARGS__)
#define FCUNIT_WARN(format, ...)    FT_DEBUG_PRINT_W(FCUNIT_DEBUG_TAG, format, ##__VA_ARGS__)


int FCunitFatfsSetup(const char *mount_point);
int FCunitFatfsCreateFile(const char *file_name);
int FCunitFatfsReadFile(const char *file_name, size_t len, u8 *data_buf);
int FCunitFatfsReadFileSize(const char *file_name);
FRESULT FCunitFatfsScanFile(char *path);

#ifdef __cplusplus
}
#endif

#endif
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
 * FilePath: lfs_ops.h
 * Date: 2022-04-06 17:44:08
 * LastEditTime: 2022-04-06 17:44:08
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#ifndef  EXAMPLE_LFS_OPS_H
#define  EXAMPLE_LFS_OPS_H

#ifdef __cplusplus
extern "C"
{
#endif

/***************************** Include Files *********************************/
#include "ft_types.h"

#include "lfs.h"
#include "lfs_port.h"
/**************************** Type Definitions *******************************/

enum
{
    FLFS_OPS_OK = 0,
    FLFS_OPS_ALREADY_MOUNTED,
    FLFS_OPS_INIT_FAILED,
    FLFS_OPS_FORMAT_FAILED,
    FLFS_OPS_NOT_YET_MOUNT,
    FLFS_OPS_OPEN_FILE_FAILED,
    FLFS_OPS_MOUNT_FAILED,
    FLFS_OPS_SEEK_FILE_FAILED,
    FLFS_OPS_WRITE_FILE_FAILED,
    FLFS_OPS_READ_FILE_FAILED,
    FLFS_OPS_REMOVE_FILE_FAILED,
};

/************************** Variable Definitions *****************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/
int FLfsOpsInit(FLfsPortType type);
void FLfsOpsDeInit(void);
int FLfsOpsMount(boolean do_format);
int FLfsOpsUnmount(void);
int FLfsOpsCreateFile(const char *file_name);
int FLfsOpsWriteFile(const char *file_name, const char *str);
int FLfsOpsReadFile(const char *file_name);
int FLfsOpsRemoveFile(const char *file_name);
int FLfsOpsListAllFiles(void);
int FLfsOpsStatus(void);
int FLfsOpsDryRun(fsize_t run_num, fsize_t cycle_num, boolean details);

#ifdef __cplusplus
}
#endif

#endif
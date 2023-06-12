/*
 * @Copyright : (C) 2022 Phytium Information Technology, Inc. 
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
 * @FilePath: spiffs_ops.h
 * @Date: 2023-05-04 14:34:05
 * @LastEditTime: 2023-05-04 14:34:06
 * @Description:  This file is for 
 * 
 * @Modify History: 
 *  Ver   Who  Date   Changes
 * ----- ------  -------- --------------------------------------
 */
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
 * FilePath: spiffs_ops.h
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 08:24:52
 * Description:  This file is for providing api for spiffs operations example
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhugengyu   2022/4/15   first commit
 */

#ifndef  SPIFFS_OPS_H
#define  SPIFFS_OPS_H

#include "ftypes.h"
#ifdef __cplusplus
extern "C"
{
#endif
/***************************** Include Files *********************************/



/************************** Constant Definitions *****************************/
enum
{
    FSPIFFS_OPS_OK = 0,
    FSPIFFS_OPS_INIT_FAILED,
    FSPIFFS_OPS_ALREADY_INITED,
    FSPIFFS_OPS_MOUNT_FAILED,
    FSPIFFS_OPS_FORMAT_FAILED,
    FSPIFFS_OPS_NOT_YET_MOUNT,
    FSPIFFS_OPS_OPEN_FILE_FAILED,
    FSPIFFS_OPS_WRITE_FILE_FAILED,
    FSPIFFS_OPS_READ_FILE_FAILED,
    FSPIFFS_OPS_REMOVE_FILE_FAILED,
    FSPIFFS_OPS_CLOSE_FILE_FAILED,
};

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/
int FSpiffsOpsInit(u32 addr_in_flash, u32 size_of_flash);

void FSpiffsOpsDeInit(void);

int FSpiffsOpsMount(boolean do_format);

void FSpiffsOpsUnmount(void);

int FSpiffsOpsCreateFile(const char *file_name);

int FSpiffsOpsWriteFile(const char *file_name, const char *str);

int FSpiffsOpsReadFile(const char *file_name);

int FSpiffsOpsRemoveFile(const char *file_prefix_name);

int FSpiffsOpsListAll(void);

int FSpiffsOpsStatus(void);

#ifdef __cplusplus
}
#endif

#endif
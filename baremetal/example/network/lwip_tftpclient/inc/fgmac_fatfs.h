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
 * FilePath: fgmac_fatfs.h
 * Date: 2022-02-10 14:53:41
 * LastEditTime: 2022-02-17 17:38:16
 * Description:  This files is for 
 * 
 * Modify History: 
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
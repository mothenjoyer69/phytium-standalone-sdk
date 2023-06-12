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
 * @FilePath: sfud_ops.h
 * @Date: 2023-04-25 13:31:33
 * @LastEditTime: 2023-04-25 13:31:33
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
 * FilePath: sfud_ops.h
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 08:24:52
 * Description:  This file is for the spi and qspi sfud ops functions definition.
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0 wangxiaodong 2022/3/29    first release, add qspi part
 * 1.1 zhugengyu    2022/4/15    add spim part
 * 1.2 liqiaozhong  2023/2/15    merge qspi and spim
 */

#ifndef  SFUD_OPS_H
#define  SFUD_OPS_H

#ifdef __cplusplus
extern "C"
{
#endif
/***************************** Include Files *********************************/
#include "sdkconfig.h"
#include "ftypes.h"
/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/
int FSfudInit(void);
int FSfudRead(u32 addr, size_t device_idx, u8 *read_buf, fsize_t read_sz);
int FSfudWrite(u32 addr, size_t device_idx, const u8 *write_buf, fsize_t write_sz);
int FSfudErase(u32 addr, size_t device_idx, fsize_t erase_sz);
int FSfudReadStatus(u8 *status_p, size_t device_idx);
int FSfudWriteStatus(u8 status, size_t device_idx, boolean is_volatile);
int FSfudBench(size_t device_idx);

#ifdef __cplusplus
}
#endif

#endif
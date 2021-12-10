/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-11-03 11:06:05
 * @LastEditTime: 2021-11-09 10:17:59
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#ifndef  EXAMPLE_FQSPI_SFUD_H
#define  EXAMPLE_FQSPI_SFUD_H

#include "ft_types.h"

#ifdef __cplusplus
extern "C"
{
#endif

int FQspiSfudInit(void);
int FQspiSfudRead(u32 addr, u8 *read_buf, fsize_t read_sz);
int FQspiSfudWrite(u32 addr, const u8 *write_buf, fsize_t write_sz);
int FQspiSfudErase(u32 addr, fsize_t erase_sz);
int FQspiSfudReadStatus(u8 *status_p);
int FQspiSfudWriteStatus(u8 status, boolean is_volatile);
int FQspiSfudBench(void);

void FQspiSetupSystick(void);
u32 FQspiGetTick(void);
u32 FQspiTickCastSeconds(u32 tick);
u32 FQspiTickCastMilliSec(u32 tick);

#ifdef __cplusplus
}
#endif

#endif
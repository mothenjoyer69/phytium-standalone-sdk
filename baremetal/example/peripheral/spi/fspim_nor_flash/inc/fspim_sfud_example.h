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
#ifndef  EXAMPLE_FSPIM_SFUD_H
#define  EXAMPLE_FSPIM_SFUD_H

#ifdef __cplusplus
extern "C"
{
#endif

int FSpimSfudInit();
int FSpimSfudRead(u32 addr, u8 *read_buf, fsize_t read_sz);
int FSpimSfudWrite(u32 addr, const u8 *write_buf, fsize_t write_sz);
int FSpimSfudErase(u32 addr, fsize_t erase_sz);
int FSpimSfudReadStatus(u8 *status_p);
int FSpimSfudWriteStatus(u8 status, boolean is_volatile);
int FSpimSfudBench();

void FSpimSetupSystick();
u32 FSpimGetTick();
u32 FSpimTickCastSeconds(u32 tick);
u32 FSpimTickCastMilliSec(u32 tick);

#ifdef __cplusplus
}
#endif

#endif
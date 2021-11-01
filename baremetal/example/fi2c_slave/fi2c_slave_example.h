/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-10-25 10:56:36
 * @LastEditTime: 2021-10-29 15:12:34
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#ifndef  EXAMPLE_I2C_SLAVE_H
#define  EXAMPLE_I2C_SLAVE_H

#ifdef __cplusplus
extern "C"
{
#endif

int FI2cSlaveInit(u32 instance_id);
int FI2cSlaveDump(void);
#if 0
int FI2cSlaveWrite(const u8 *buf_p, u32 buf_len);
int FI2cSlaveRead(u8 *buf_p, u32 buf_len);
#endif

#ifdef __cplusplus
}
#endif

#endif
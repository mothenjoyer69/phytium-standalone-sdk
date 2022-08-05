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
 * FilePath: can_test_example.h
 * Date: 2022-02-10 14:53:41
 * LastEditTime: 2022-02-17 17:36:39
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */


#ifndef  CAN_TEST_EXAMPLE_H
#define  CAN_TEST_EXAMPLE_H

#ifdef __cplusplus
extern "C"
{
#endif

int FCanPolledExample(void);
int FCanIrqExample(void);
u32 FCanProbe(u32 can_id, u32 arb_baud, u32 data_baud);
u32 FCanSendTest(u32 can_id, u32 times, u32 is_eff);
u32 FCanRecvTest(u32 can_id, u32 times);
void FCanDeInitTest(u32 can_id);
void FCanInterruptInitTest(u32 can_id);
void FCanInterruptDeinitTest(u32 can_id);
void FCanDebugTest(u32 can_id);

#ifdef __cplusplus
}
#endif

#endif
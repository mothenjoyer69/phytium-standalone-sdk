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
 * FilePath: fspin.h
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:58:18
 * Description:  This file is for spinlock function
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 *  1.0   carl       2023-02-28   Use GCC built-in functions to implement spinlock
 */


#ifndef COMMON_FSPIN_H
#define COMMON_FSPIN_H

#include "ftypes.h"


#ifdef __cplusplus
extern "C"
{
#endif

typedef struct  
{
	volatile int flag;
	volatile int lock;
}FSpinLock;

/* Initialize the spinlock */
void SpinLockInit(FSpinLock *lock);
/* Acquire the spinlock */
void SpinLock(FSpinLock *lock);
/* Release the spinlock */
void SpinUnlock(FSpinLock *lock);
/* Try to acquire the spinlock */
int SpinTryLock(FSpinLock *lock);

#ifdef __cplusplus
}
#endif


#endif // DEBUG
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
 * Date: 2024-08-08 14:53:42
 * LastEditTime: 2024-08-08 17:58:18
 * Description:  This file is for spinlock function
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 *  1.0   carl       2023-02-28   Use GCC built-in functions to implement spinlock
 *  1.1   wangxiaodong 2024-08-08   Use mcs lock to implement spinlock
 */


#ifndef COMMON_FSPIN_H
#define COMMON_FSPIN_H

#include "ftypes.h"

#ifdef __cplusplus
extern "C"
{
#endif

/* mcs node struct */
typedef struct mcs_node {
    struct mcs_node *next;
    volatile boolean locked;
} mcs_node_t;

/* mcs lock struct*/
typedef struct {
    volatile mcs_node_t *tail;
    int is_ready;
} mcs_lock_t;

extern mcs_lock_t* mcs_lock_instance;

void FMcsLockInit(mcs_lock_t *lock);
void FMcsLock(mcs_lock_t *lock, mcs_node_t *node);
void FMcsUnlock(mcs_lock_t *lock, mcs_node_t *node);

#ifdef __cplusplus
}
#endif


#endif // COMMON_FSPIN_H
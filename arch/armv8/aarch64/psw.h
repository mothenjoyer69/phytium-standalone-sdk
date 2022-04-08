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
 * FilePath: psw.h
 * Date: 2022-02-10 14:53:41
 * LastEditTime: 2022-02-17 17:34:39
 * Description:  This files is for Processor Status Word  
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#if !defined(_PSW_H)
#define _PSW_H

#include "aarch64.h"

typedef uint64_t psw_t; /* Processor status word */

/* Allow interrupt to CPU unconditionally */
#define psw_enable_interrupt() INTERRUPT_ENABLE()

/* Unconditionally prohibit interrupt to CPU 锟�*/
#define psw_disable_interrupt() INTERRUPT_DISABLE()

/** Save the PSW
锟斤拷锟� @ param [in] psw PSW storage variable
锟�*/
#define __save_psw(psw)        \
    do                         \
    {                          \
        psw = raw_read_daif(); \
    } while (0)

/** Restore PSW
锟斤拷锟� @ param [in] psw PSW storage variable
 */
#define __restore_psw(psw)   \
    do                       \
    {                        \
        raw_write_daif(psw); \
    } while (0)

void psw_disable_and_save_interrupt(psw_t *);
void psw_restore_interrupt(psw_t *);
#endif /*  _PSW_H   */

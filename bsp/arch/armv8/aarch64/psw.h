/**********************************************************************/
/*  OS kernel sample                                                  */
/*  Copyright 2014 Takeharu KATO                                      */
/*                                                                    */
/*  Processor Status Word                                             */
/*                                                                    */
/**********************************************************************/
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

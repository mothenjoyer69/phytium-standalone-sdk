/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-11-25 15:18:57
 * @LastEditTime: 2021-12-03 13:47:53
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 *  1.0   zhugengyu  2021/12/2    init
 */

#ifndef _FT_MEMORY_POOL_H_
#define _FT_MEMORY_POOL_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include "ft_error_code.h"

#include "tlsf.h"
#include "fslink_list.h"

#define FMEMP_SUCCESS           FT_SUCCESS  
#define FMEMP_ERR_INVALID_BUF   FT_MAKE_ERRCODE(ErrorModGeneral, ErrCommMemp, 0)
#define FMEMP_ERR_INIT_TLFS     FT_MAKE_ERRCODE(ErrorModGeneral, ErrCommMemp, 1)
#define FMEMP_ERR_BAD_MALLOC    FT_MAKE_ERRCODE(ErrorModGeneral, ErrCommMemp, 2)

typedef struct
{
    pool_t     pool_addr;
    FSListNode list;
} FMempPoolList; /* 内存池控制数据 */

typedef struct
{
    FMempPoolList *pools_list;   /* 内存池链表 */
    tlsf_t         tlsf_ptr;     /* tlsf内存池 */
    u32            is_ready;     /* 内存池初始化完成标志 */
} FMemp; /* 内存池控制数据 */

/* 初始化内存池, 分配内存池的内存空间 */
FError FMempInit(FMemp *memp, void *begin_addr, void *end_addr);

/* 释放所有分配的内存，删除内存池 */
void FMempRemove(FMemp *memp);

/* 从内存池申请一段空间 */
void *FMempMalloc(FMemp *memp, fsize_t nbytes);

/* 从内存池申请一段数组空间并清零 */
void *FMempCalloc(FMemp *memp, fsize_t count, fsize_t size);

/* 按指定对齐方式申请一段空间 */
void *FMempMallocAlign(FMemp *memp, fsize_t size, fsize_t align);

/* 回收原来申请的空间并重新分配 */
void *FMempRealloc(FMemp *memp, void *ptr, fsize_t nbytes);

/* 释放一段从内存池申请的空间 */
void FMempFree(FMemp *memp, void *ptr);

/* 跟踪当前内存池的使用情况 */
void FMemProbe(FMemp *memp, u32 *total, u32 *used, u32 *max_used);

/* 打印当前分配的内存块信息 */
void FMemListAll(FMemp *memp);

#ifdef __cplusplus
}
#endif

#endif // !

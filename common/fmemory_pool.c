/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc.
 *
 * SPDX-License-Identifier: Apache-2.0.
 *
 * @Date: 2021-11-25 15:19:14
 * @LastEditTime: 2021-12-06 11:51:51
 * @Description:  This files is for
 *
 * @Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 *  1.0   zhugengyu  2021/12/2    init
 */

#include <string.h>
#include <stdio.h>
#include "ft_types.h"
#include "ft_assert.h"
#include "kernel.h"
#include "ft_debug.h"

#include "tlsf.h"

#include "fmemory_pool.h"

#define FMEMP_DEBUG_TAG "FMEMP"
#define FMEMP_ERROR(format, ...)   FT_DEBUG_PRINT_E(FMEMP_DEBUG_TAG, format, ##__VA_ARGS__)
#define FMEMP_WARN(format, ...)    FT_DEBUG_PRINT_W(FMEMP_DEBUG_TAG, format, ##__VA_ARGS__)
#define FMEMP_INFO(format, ...)    FT_DEBUG_PRINT_I(FMEMP_DEBUG_TAG, format, ##__VA_ARGS__)
#define FMEMP_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FMEMP_DEBUG_TAG, format, ##__VA_ARGS__)

/**
 * @name: FMempInit
 * @msg: 初始化内存池, 分配内存池的内存空间
 * @return {FError} FMEMP_SUCCESS表示初始化成功，返回其它值表示初始化失败
 * @param {FMemp} *memp, 内存池的控制数据
 * @param {void} *begin_addr, 分配给内存池的空间起始地址
 * @param {void} *end_addr, 分配给内存池的空间结束地址
 * @note begin_addr end_addr 指向为内存池指定的缓冲区的起止地址
 * 64位需要预留给内存池更大的空间
 */
FError FMempInit(FMemp *memp, void *begin_addr, void *end_addr)
{
    size_t size;
    FError ret = FMEMP_SUCCESS;

    if (FT_COMPONENT_IS_READY == memp->is_ready)
    {
        FMEMP_WARN("memory tlsf_ptr already inited, you may lose access to original memory tlsf_ptr");
    }

    if (begin_addr < end_addr)
    {
        size = (uintptr)end_addr - (uintptr)begin_addr;
    }
    else
    {
        FMEMP_ERROR("invalid input buf beg: %p, end: %p", begin_addr, end_addr);
        return FMEMP_ERR_INVALID_BUF;
    }

    if (!memp->tlsf_ptr)
    {
        memp->tlsf_ptr = (tlsf_t)tlsf_create_with_pool(begin_addr, size);
        if (NULL == memp->tlsf_ptr)
        {
            FMEMP_ERROR("allocate TLSF buf failed");
            return FMEMP_ERR_INIT_TLFS;
        }

        memp->pools_list = FMempMalloc(memp, sizeof(FMempPoolList *));
        if (NULL == memp->pools_list)
        {
            FMEMP_ERROR("allocate TLSF block failed");
            ret = FMEMP_ERR_BAD_MALLOC;
        }

        FSListInit(&memp->pools_list->list);
        memp->pools_list->pool_addr = tlsf_get_pool(memp->tlsf_ptr);
    }
    else
    {
        FMEMP_WARN("TLSF buf aleady exists, skip from allocate !!!");
    }

    memp->is_ready = FT_COMPONENT_IS_READY;

err_ret:
    if (FMEMP_SUCCESS != ret)
    {
        if (memp->tlsf_ptr)
        {
            tlsf_destroy(memp->tlsf_ptr);
            memp->tlsf_ptr = NULL;
        }
    }

    return ret;
}

/**
 * @name: FMempRemove
 * @msg: 释放所有分配的内存，删除内存池
 * @return {*}
 * @param {FMemp} *memp 内存池控制数据
 * @note 需要初始化后才能调用，调用此函数后，内存池分配的空间不再能使用
 */
void FMempRemove(FMemp *memp)
{
    FT_ASSERTNONERETURN(memp != NULL);

    FMempPoolList * pool_node = (FMempPoolList *)memp->pools_list;
    pool_t tlsf_ptr = pool_node->pool_addr;

    if (memp->tlsf_ptr)
    {
        FSListRemove(&memp->pools_list->list, &pool_node->list);
        FMempFree(memp, pool_node);
        tlsf_remove_pool(memp->tlsf_ptr, tlsf_ptr);
    }

    return;
}

/**
 * @name: FMempMallocAlign
 * @msg: 按指定对齐方式申请一段空间
 * @return {void *} 申请到的空间，如果申请失败，返回NULL
 * @param {FMemp} *memp 内存池控制数据
 * @param {fsize_t} size 申请的字节数
 * @param {fsize_t} align 对齐字节数
 * @note 需要初始化后才能调用，申请的空间再不再使用后需要调用FMempFree释放
 */
void *FMempMallocAlign(FMemp *memp, fsize_t size, fsize_t align)
{
    void *ptr = NULL;

    size = (size > 20) ? size : 20;

    if (memp->tlsf_ptr)
    {
        ptr = tlsf_memalign(memp->tlsf_ptr, align, size);
    }

    return ptr;
}

/**
 * @name: FMempMalloc
 * @msg: 从内存池申请一段空间
 * @return {void *} 申请到的空间，如果申请失败，返回NULL
 * @param {FMemp} *memp 内存池控制数据
 * @param {fsize_t} nbytes 申请的字节数
 * @note 需要初始化后才能调用，申请的空间再不再使用后需要调用FMempFree释放
 */
void *FMempMalloc(FMemp *memp, fsize_t nbytes)
{
    void *ptr = NULL;

    nbytes = (nbytes > 20) ? nbytes : 20;

    if (memp->tlsf_ptr)
    {
        ptr = tlsf_malloc(memp->tlsf_ptr, nbytes);
    }

    return ptr;
}

/**
 * @name: FMempFree
 * @msg: 释放一段从内存池申请的空间
 * @return {void} 无
 * @param {FMemp} *memp 内存池控制数据
 * @param {void} *ptr 待释放的空间地址
 * @note 需要初始化后才能调用，传入的指针需要是FMempMalloc/FMempCalloc/FMempMallocAlign/FMempRealloc返回的
 */
void FMempFree(FMemp *memp, void *ptr)
{
    if (memp->tlsf_ptr)
    {
        tlsf_free(memp->tlsf_ptr, ptr);
    }
}

/**
 * @name: FMempRealloc
 * @msg: 回收原来申请的空间并重新分配
 * @return {void *} 替换后空间，如果替换失败，返回NULL
 * @param {FMemp} *memp 内存池控制数据
 * @param {void} *ptr 原来的空间
 * @param {fsize_t} nbytes 新申请的字节数
 * @note 需要初始化后才能调用，申请的空间再不再使用后需要调用FMempFree释放，调用函数后，原来的空间不再能使用，
 *  原空间的数据被移动到返回指针指向的空间
 */
void *FMempRealloc(FMemp *memp, void *ptr, fsize_t nbytes)
{
    if (memp->tlsf_ptr)
    {
        ptr = tlsf_realloc(memp->tlsf_ptr, ptr, nbytes);
    }
    return ptr;
}

/**
 * @name: FMempCalloc
 * @msg: 从内存池申请一段数组空间并清零
 * @return {void *} 申请到的空间，如果申请失败，返回NULL
 * @param {FMemp} *memp 内存池控制数据
 * @param {fsize_t} count 数据成员格式
 * @param {fsize_t} size 单个数据成员的字节数
 * @note 需要初始化后才能调用，申请的空间再不再使用后需要调用FMempFree释放
 */
void *FMempCalloc(FMemp *memp, fsize_t count, fsize_t size)
{
    void *ptr = NULL;
    fsize_t total_size;

    total_size = count * size;
    ptr = FMempMalloc(memp, total_size);
    if (ptr != NULL)
    {
        /* clean memory */
        memset(ptr, 0, total_size);
    }

    return ptr;
}

static size_t used_mem = 0;
static size_t total_mem = 0;
static void FMemInfo(void *ptr, size_t size, int used, void *user)
{
    if (used)
    {
        used_mem += size;
    }

    total_mem += size;
}

/**
 * @name: FMemProbe
 * @msg: 获取当前内存池的使用情况
 * @return {*}
 * @param {FMemp} *memp 内存池控制数据
 * @param {u32} *total 总可用字节数
 * @param {u32} *used 已使用字节数
 * @param {u32} *max_used 已使用字节数的峰值
 * @note 需要初始化后才能调用
 */
void FMemProbe(FMemp *memp, u32 *total, u32 *used, u32 *max_used)
{
    used_mem = 0;
    total_mem = 0;

    tlsf_walk_pool(tlsf_get_pool(memp->tlsf_ptr), FMemInfo, 0);

    *total = total_mem;
    *used = used_mem;
    *max_used = used_mem;
}

/**
 * @name: FMemListAll
 * @msg: 打印当前分配的内存块信息
 * @return {*}
 * @param {FMemp} *memp 内存池控制数据
 * @note 需要初始化后才能调用
 */
void FMemListAll(FMemp *memp)
{
    u8 i = 0;
    u8 len = 0;

    FMempPoolList * pool_node;
    FSListNode *node;
    node = &memp->pools_list->list;

    used_mem = 0;
    total_mem = 0;

    len = FSListLen(node) + 1;
    for (i = 0; i < len; i++)
    {
        pool_node = CONTAINER_OF(node, FMempPoolList, list);
        tlsf_walk_pool(pool_node->pool_addr, FMemInfo, (void *)1);
        node = node->next;
    }

    printf("total memory: %d\n", total_mem);
    printf("used memory : %d\n", used_mem);
    printf("check tlsf: %d\n", tlsf_check(memp->tlsf_ptr));
    printf("check tlsf pool: %d\n", tlsf_check_pool(memp->tlsf_ptr));
}

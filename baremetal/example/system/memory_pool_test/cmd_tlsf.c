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
 * FilePath: cmd_tlsf.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:56:58
 * Description:  This files is for memory pool test shell command
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0  zhugengyu   2022-1-17    init commit
 * 1.1  zhugengyu   2022-2-28    support memroy tag trace
 */


#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "strto.h"
#include "ft_types.h"
#include "ft_debug.h"
#include "../src/shell.h"
#include "fmemory_pool.h"

typedef struct
{
    u32 key;
    u64 val;
    char name[14];
} Dummy;

static void MemoryPoolCmdUsage(void)
{
	printf("usage:\r\n");
	printf("    memorypool test <test_times> <buf_size>\r\n");
    printf("        -- test memory pool\r\n");
}

static void MemoryPoolUsage(FMemp *memp)
{
    u32 total = 0, used = 0, max_used = 0;

    FMemProbe(memp, &total, &used, &max_used);
    printf("used: %d, total: %d, peak: %d\r\n", used, total, max_used);
}

/* 64位需要预留给内存池更大的空间 */
#if defined(__aarch64__)
static u8 tlsf_buf[9000] __attribute__((aligned(4))) = {0};
#else
static u8 tlsf_buf[5000] __attribute__((aligned(4))) = {0};
#endif

static boolean MemoryPoolIsAligned(void *addr, u32 alignment)
{
    printf("%p %s by %d\r\n", addr, 
           ((uintptr)addr % alignment == 0) ? "is aligned" : "is not aligned", 
           alignment);
}

int MemoryPoolTest()
{
    tlsf_t *tlsf;
    u32 loop;
    int ret = 0;
    Dummy *dummy;
    u8 * dummy2;
    u64* dummy3;
    FMemp memp;
    u8 *dummy4;
    u16 *dummy5;
    void *dummy6;
    u32 alignment;
    FError result = FMEMP_SUCCESS;

    memset(&memp, 0, sizeof(memp));

    /* init */
    result = FMempInit(&memp, &tlsf_buf[0], &tlsf_buf[0] + sizeof(tlsf_buf));
    if (FMEMP_SUCCESS != result)
    {
        printf("init failed: 0x%x\r\n", result);
        return -1;
    }

    MemoryPoolUsage(&memp);

    /* allocate by different alignment */
    alignment = 4;
    dummy = FMEMP_MALLOC_ALIGN(&memp, sizeof(Dummy), 4);
    if (NULL == dummy)
    {
        printf("allocate failed (align by %d)\r\n", alignment);
        return -1;
    }
    else
    {
        dummy->key = 17;
        printf("allocate: %p (align by %d)\r\n", dummy, alignment);
        MemoryPoolIsAligned(dummy, alignment);
    }

    MemoryPoolUsage(&memp);

    alignment = 4;
    dummy2 = FMEMP_MALLOC_ALIGN(&memp, 8, alignment);
    if (NULL == dummy2)
    {
        printf("allocate failed (align by %d)\r\n", alignment);
        return -1;
    }
    else
    {
        dummy2[3] = 220;
        printf("allocate: %p (align by %d)\r\n", dummy2, alignment);
        MemoryPoolIsAligned(dummy2, alignment);
    }

    alignment = 32;
    dummy3 = FMEMP_MALLOC_ALIGN(&memp, sizeof(u64) * 5, alignment);
    if (NULL == dummy3)
    {
        printf("allocate failed (align by %d)\r\n", alignment);
        return -1;
    }
    else
    {
        dummy3[2] = 2021;
        printf("allocate: %p (align by %d)\r\n", dummy3, alignment);
        MemoryPoolIsAligned(dummy3, alignment);
    }

    /* continue allocate */
    alignment = 1;
    dummy4 = FMEMP_MALLOC_ALIGN(&memp, sizeof(u8) * 7, alignment);
    if (NULL == dummy4)
    {
        printf("allocate failed (align by %d)\r\n", alignment);
        return -1;
    }
    else
    {
        dummy4[4] = 45;
        printf("allocate: %p (align by %d)\r\n", dummy4, alignment);
        MemoryPoolIsAligned(dummy4, alignment);
    }

    /* reallocate */
    dummy4 =  FMEMP_REALLOC(&memp, dummy4, sizeof(u8) * 8);
    if (NULL == dummy4)
    {
        printf("reallocate failed\r\n");
        return -1;
    } 

    /* allocate zero array */
    dummy5 = FMEMP_CALLOC(&memp, 4, sizeof(u16));
    if (NULL == dummy5)
    {
        printf("allocate failed (align by %d)\r\n", alignment);
        return -1;
    }
    else
    {
        printf("-- %d %d %d %d\r\n", dummy5[0], dummy5[1], dummy5[2], dummy5[3]);
        printf("allocate: %p (align by %d)\r\n", dummy5, alignment);
    }

    FMemListAll(&memp);

    /* free all memroy */
    FMEMP_FREE(&memp, dummy);
    FMEMP_FREE(&memp, dummy2);
    FMEMP_FREE(&memp, dummy3);
    FMEMP_FREE(&memp, dummy4);
    FMEMP_FREE(&memp, dummy5);

    FMemListAll(&memp);

err_ret:

    /* destory memory pool */
    FMempRemove(&memp);
    return ret;
}

static int MemoryPoolCmdEntry(int argc, char *argv[])
{
    int ret = 0;
    
    if (argc < 2)
    {
		MemoryPoolCmdUsage();
        return -1;
	}

    if(!strcmp(argv[1], "test"))
    {
        printf("start memory pool test \r\n");
        ret = MemoryPoolTest();
    }

    return ret;
}
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), memorypool, MemoryPoolCmdEntry, test memory pool);
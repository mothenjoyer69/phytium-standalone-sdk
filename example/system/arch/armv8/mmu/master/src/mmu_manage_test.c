/*
 * Copyright (C) 2024, Phytium Technology Co., Ltd.   All Rights Reserved.
 *
 * Licensed under the BSD 3-Clause License (the "License"); you may not use
 * this file except in compliance with the License. You may obtain a copy of
 * the License at
 *
 *     https://opensource.org/licenses/BSD-3-Clause
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 * 
 * 
 * FilePath: mmu_test.c
 * Created Date: 2024-05-16 10:54:50
 * Last Modified: 2024-06-03 17:42:16
 * Description:  This file is for
 * 
 * Modify History:
 *  Ver      Who        Date               Changes
 * -----  ----------  --------  ---------------------------------
 */

#include "fmmu.h"
#include "ftypes.h"
#include <stdio.h>

#define FMMU_TEST_START_PA 0xc0000000
#define FMMU_TEST_START_VA 0xD0000000
#define FMMU_TEST_SIZE 0x10000000
#define FMMU_TEST_PAGE_CNT (FMMU_TEST_SIZE / MMU_SMALL_PAGE_SIZE)
#define MMU_SMALL_PAGE_SIZE 0x1000
#define FMMU_TEST_SECTION_CNT (FMMU_TEST_SIZE / FMMU_SECTION_SIZE)


#if defined(__aarch64__)
#define FMMU_SECTION_SIZE (2 * 1024 * 1024 )
#define FMMU_TEST_1G_SIZE 0x40000000
#define FMMU_TEST_1G_START_PA 0xa0000000
#define FMMU_TEST_1G_ALIGNED_START_PA 0x2000000000
#define FMMU_TEST_1G_START_VA         0x2000000000
#define FMMU_1G_BLOCK_SIZE 0x40000000
#define FMMU_1G_BLOCK_CNT (FMMU_TEST_1G_SIZE / FMMU_1G_BLOCK_SIZE)
#else
#define FMMU_SECTION_SIZE (1024 * 1024 )
#endif

void MemoryRWTest(uintptr va, size_t size) 
{
    u32 *ptr = (u32 *)va;
    for (size_t i = 0; i < size/4; i++) 
    {
        ptr[i] = (u32)i; /* 写入数据 */
    }

    for (size_t i = 0; i < size/4; i++) 
    {
        if (ptr[i] != (u32)i) 
        { /* 检查数据 */
            printf("Memory check failed at address: %p\n", (void *)(va + i));
            return;
        }
    }
}


void FMmuPageManagerTest(void)
{
    int ret ,ret_acc = 0 ;
    /* 4KB test */
    uintptr pa = FMMU_TEST_START_PA;
    uintptr va = FMMU_TEST_START_VA;
    
    /* 4KB small page test */
    printf("4KB small page map test\n");

    for (size_t i = 0; i < FMMU_TEST_PAGE_CNT; i++)
    {
        ret = FMmuMap(va + i*(MMU_SMALL_PAGE_SIZE),pa + i*(MMU_SMALL_PAGE_SIZE),MMU_SMALL_PAGE_SIZE,MT_NORMAL|MT_P_RW_U_RW|MT_NS) ;
        if(ret)
        {
            printf("va: %p ,pa: %p memmap failed \n",(void *)(va + i*(MMU_SMALL_PAGE_SIZE)),(void *)(pa + i*(MMU_SMALL_PAGE_SIZE)));
            printf("FMemMap failed, ret = %d\n",ret);
            break;
        }
        MemoryRWTest(va + i*(MMU_SMALL_PAGE_SIZE), MMU_SMALL_PAGE_SIZE);
    }
    ret_acc += ret ;

    FMmuPrintReconstructedTables(0) ;
    DisplayMmuUsage() ;

    for (size_t  i = 0; i < FMMU_TEST_PAGE_CNT; i++)
    {
        ret = FMmuUnMap(va + i*(MMU_SMALL_PAGE_SIZE),MMU_SMALL_PAGE_SIZE) ;
        if(ret)
        {
            printf("va: %p ,pa: %p mem unmap failed \n",(void *)(va + i*(MMU_SMALL_PAGE_SIZE)),(void *)(pa + i*(MMU_SMALL_PAGE_SIZE)));
            printf("FMemMap failed, ret = %d\n",ret);
            break;
        }
    }
    ret_acc += ret ;

    printf("********* 2MB section map test ***********\n");
    /* 2MB section test */

    for (size_t i = 0; i < FMMU_TEST_SECTION_CNT; i++)
    {
        /* code */
        ret = FMmuMap(va + i*(FMMU_SECTION_SIZE),pa + i*(FMMU_SECTION_SIZE),FMMU_SECTION_SIZE,MT_NORMAL|MT_P_RW_U_RW|MT_NS) ;
        if(ret)
        {
            printf("va: %p ,pa: %p mem map failed \n",(void *)(va + i*(FMMU_SECTION_SIZE)),(void *)(pa + i*(FMMU_SECTION_SIZE)));
            printf("FMemMap failed, ret = %d\n",ret);
            break;
        }
        MemoryRWTest(va + i*(FMMU_SECTION_SIZE), FMMU_SECTION_SIZE);
    }
    ret_acc += ret ;
    
    FMmuPrintReconstructedTables(0) ;
    DisplayMmuUsage() ;

    for (size_t  i = 0; i < FMMU_TEST_SECTION_CNT; i++)
    {
        ret = FMmuUnMap(va + i*(FMMU_SECTION_SIZE),FMMU_SECTION_SIZE) ;
        if(ret)
        {
            printf("va: %p ,pa: %p mem unmap failed \n",(void *)(va + i*(FMMU_SECTION_SIZE)),(void *)(pa + i*(FMMU_SECTION_SIZE)));
            printf("FMemMap failed, ret = %d\n",ret);
            break;
        }
    }
    ret_acc += ret ;
    
#if defined(__aarch64__)
    
    printf("************** 1GB unaligned block map test *************\n");
    
    /* 1GB block unaligned test */
    pa = FMMU_TEST_1G_START_PA;
    va = FMMU_TEST_1G_START_VA;

    for (size_t i = 0; i < FMMU_1G_BLOCK_CNT; i++)
    {
        /* code */
        ret = FMmuMap(va + i*(FMMU_TEST_SIZE),pa + i*(FMMU_TEST_SIZE),FMMU_TEST_SIZE,MT_NORMAL|MT_P_RW_U_NA) ;
        if(ret)
        {
            printf("va: %p ,pa: %p mem map failed \n",(void *)(va + i*(FMMU_TEST_SIZE)),(void *)(pa + i*(FMMU_TEST_SIZE)));
            printf("FMemMap failed, ret = %d\n",ret);
            break;
        }        
        MemoryRWTest(va + i*(FMMU_TEST_SIZE), FMMU_TEST_SIZE);
    }
    ret_acc += ret ;
    
    FMmuPrintReconstructedTables(0) ;
    DisplayMmuUsage() ;

    for (size_t  i = 0; i < FMMU_TEST_SECTION_CNT; i++)
    {
        ret = FMmuUnMap(va + i*(FMMU_TEST_SIZE),FMMU_TEST_SIZE) ;
        if(ret)
        {
            printf("va: %p ,pa: %p mem unmap failed \n",(void *)(va + i*(FMMU_TEST_SIZE)),(void *)(pa + i*(FMMU_TEST_SIZE)));
            printf("FMmuUnMap failed, ret = %d\n",ret);
            break;
        }
    }
    ret_acc += ret ;

    printf("************** 1GB aligned block map test *************\n");
    
    /* 1GB block unaligned test */
    pa = FMMU_TEST_1G_ALIGNED_START_PA;
    va = FMMU_TEST_1G_START_VA;

    for (size_t i = 0; i < FMMU_1G_BLOCK_CNT; i++)
    {
        /* code */
        ret = FMmuMap(va + i*(FMMU_TEST_1G_SIZE),pa + i*(FMMU_TEST_1G_SIZE),FMMU_TEST_1G_SIZE,MT_NORMAL|MT_P_RW_U_NA) ;
        if(ret)
        {
            printf("va: %p ,pa: %p mem map failed \n",(void *)(va + i*(FMMU_TEST_1G_SIZE)),(void *)(pa + i*(FMMU_TEST_1G_SIZE)));
            printf("FMemMap failed, ret = %d\n",ret);
            break;
        }        
        MemoryRWTest(va + i*(FMMU_TEST_1G_SIZE), FMMU_TEST_1G_SIZE); 
    }
    ret_acc += ret ;
    
    FMmuPrintReconstructedTables(0) ;
    DisplayMmuUsage() ;

    for (size_t  i = 0; i < FMMU_TEST_SECTION_CNT; i++)
    {
        ret = FMmuUnMap(va + i*(FMMU_TEST_1G_SIZE),FMMU_TEST_1G_SIZE) ;
        if(ret)
        {
            printf("va: %p ,pa: %p mem unmap failed \n",(void *)(va + i*(FMMU_TEST_1G_SIZE)),(void *)(pa + i*(FMMU_TEST_1G_SIZE)));
            printf("FMmuUnMap failed, ret = %d\n",ret);
            break;
        }
    }
    ret_acc += ret ;
    
#endif
    if(ret_acc)
    {
        printf("%s@%d: MMU map example [failure].\r\n\r\n", __func__, __LINE__) ;
    }
    else
    {
        printf("%s@%d: MMU map example [success].\r\n\r\n", __func__, __LINE__) ;
    }
    
}


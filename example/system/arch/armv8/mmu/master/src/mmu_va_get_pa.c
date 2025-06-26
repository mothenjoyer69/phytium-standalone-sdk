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
 * FilePath: mmu_va_pa.c
 * Created Date: 2024-05-27 14:59:02
 * Last Modified: 2024-06-03 18:00:34
 * Description:  This file is for
 * 
 * Modify History:
 *  Ver      Who        Date               Changes
 * -----  ----------  --------  ---------------------------------
 */

#include "fmmu.h"
#include "stdio.h"


#define MMU_SMALL_PAGE_SIZE 0x1000

#ifdef  __aarch64__
#define MMU_SECTION_SIZE 0x200000
#else
#define MMU_SECTION_SIZE 0x100000
#endif

#define MMU_VA_RW_NORMAL_MAP_BASE_ADDR 0xa0000000
#define MMU_PA_RW_NORMAL_MAP_BASE_ADDR 0xa0000000
#define MMU_RW_NORMAL_MAP_SIZE 0x10000000
#define MMU_RW_NORMAL_ATTRS     (MT_NS | MT_NORMAL | MT_P_RW_U_NA)


#define MMU_VA_RO_DEVICE_MAP_BASE_ADDR 0xb0000000
#define MMU_PA_RO_DEVICE_MAP_BASE_ADDR 0xa0000000
#define MMU_RO_DEVICE_MAP_SIZE 0x10000000
#define MMU_RO_DEVICE_ATTRS     (MT_NS | MT_DEVICE_NGNRNE | MT_P_RO_U_NA)

#define MMU_ALIASING_VA_RW_NORMAL_MAP_BASE_ADDR 0xc0000000
#define MMU_ALIASING_PA_RW_NORMAL_MAP_BASE_ADDR MMU_PA_RW_NORMAL_MAP_BASE_ADDR
#define MMU_ALIASING_RW_NORMAL_MAP_SIZE 0x10000000
#define MMU_ALIASING_RW_NORMAL_ATTRS     (MT_NS | MT_NORMAL | MT_P_RW_U_NA)


#define MMU_ALIASING_VA_RO_DEVICE_MAP_BASE_ADDR 0xd0000000
#define MMU_ALIASING_PA_RO_DEVICE_MAP_BASE_ADDR MMU_PA_RO_DEVICE_MAP_BASE_ADDR
#define MMU_ALIASING_RO_DEVICE_MAP_SIZE 0x10000000
#define MMU_ALIASING_RO_DEVICE_ATTRS     (MT_NS | MT_DEVICE_NGNRNE | MT_P_RO_U_NA)


#ifdef  __aarch64__

/***********************************/
#define MMU_64_VA_RW_NORMAL_MAP_BASE_ADDR 0x2000000000
#define MMU_64_PA_RW_NORMAL_MAP_BASE_ADDR 0x2000000000
#define MMU_64_RW_NORMAL_MAP_SIZE 0x10000000
#define MMU_64_RW_NORMAL_ATTRS     (MT_NS | MT_NORMAL | MT_P_RW_U_NA)


#define MMU_64_VA_RO_DEVICE_MAP_BASE_ADDR 0x2010000000
#define MMU_64_PA_RO_DEVICE_MAP_BASE_ADDR 0x2010000000
#define MMU_64_RO_DEVICE_MAP_SIZE 0x10000000
#define MMU_64_RO_DEVICE_ATTRS     (MT_NS | MT_DEVICE_NGNRNE | MT_P_RO_U_NA)

#define MMU_64_ALIASING_VA_RW_NORMAL_MAP_BASE_ADDR 0x2020000000
#define MMU_64_ALIASING_PA_RW_NORMAL_MAP_BASE_ADDR MMU_64_PA_RW_NORMAL_MAP_BASE_ADDR
#define MMU_64_ALIASING_RW_NORMAL_MAP_SIZE 0x10000000
#define MMU_64_RW_NORMAL_ATTRS     (MT_NS | MT_NORMAL | MT_P_RW_U_NA)


#define MMU_64_ALIASING_VA_RO_DEVICE_MAP_BASE_ADDR 0x2030000000
#define MMU_64_ALIASING_PA_RO_DEVICE_MAP_BASE_ADDR MMU_64_PA_RO_DEVICE_MAP_BASE_ADDR
#define MMU_64_ALIASING_RO_DEVICE_MAP_SIZE 0x10000000
#define MMU_64_ALIASING_RO_DEVICE_ATTRS     (MT_NS | MT_DEVICE_NGNRNE | MT_P_RO_U_NA)

#endif 



void FMmuVaGetPaSmallPageTest(void)
{
    int ret ,ret_acc = 0;
    int i = 0 ;
    fsize_t region_num = 0 ;
    /* 4KB test */
    uintptr pa = (uintptr)NULL;
    uintptr va = (uintptr)NULL;
    struct ArmMmuRegion region ;
    /* region 4KB map */
    pa = MMU_PA_RW_NORMAL_MAP_BASE_ADDR ;
    va = MMU_VA_RW_NORMAL_MAP_BASE_ADDR ;
    
    printf(" 4KB small page map test for Va Get Pa  \n");
    
    for (i = 0; i < MMU_RW_NORMAL_MAP_SIZE/MMU_SMALL_PAGE_SIZE; i++)
    {
        ret = FMmuMap(va + i*(MMU_SMALL_PAGE_SIZE),pa + i*(MMU_SMALL_PAGE_SIZE),MMU_SMALL_PAGE_SIZE,MMU_RW_NORMAL_ATTRS) ;
        if(ret)
        {
            printf("va: %p ,pa: %p mem map failed \n",(void *)(va + i*(MMU_SMALL_PAGE_SIZE)),(void *)(pa + i*(MMU_SMALL_PAGE_SIZE)));
            printf("FMemMap failed, ret = %d\n",ret);
            break;
        }
    }
    ret_acc += ret ;
     
    pa = MMU_PA_RO_DEVICE_MAP_BASE_ADDR ;
    va = MMU_VA_RO_DEVICE_MAP_BASE_ADDR ;

    for (i = 0; i < MMU_RO_DEVICE_MAP_SIZE/MMU_SMALL_PAGE_SIZE; i++)
    {
        ret = FMmuMap(va + i*(MMU_SMALL_PAGE_SIZE),pa + i*(MMU_SMALL_PAGE_SIZE),MMU_SMALL_PAGE_SIZE,MMU_RO_DEVICE_ATTRS) ;
        if(ret)
        {
            printf("va: %p ,pa: %p mem map failed \n",(void *)(va + i*(MMU_SMALL_PAGE_SIZE)),(void *)(pa + i*(MMU_SMALL_PAGE_SIZE)));
            printf("FMemMap failed, ret = %d\n",ret);
            break;
        }
    }
    ret_acc += ret ;
    
    /* Aliasing region mapping */
    pa = MMU_ALIASING_PA_RW_NORMAL_MAP_BASE_ADDR;
    va = MMU_ALIASING_VA_RW_NORMAL_MAP_BASE_ADDR;

    for (i = 0; i < MMU_ALIASING_RW_NORMAL_MAP_SIZE / MMU_SMALL_PAGE_SIZE; i++)
    {
        ret = FMmuMap(va + i * (MMU_SMALL_PAGE_SIZE), pa + i * (MMU_SMALL_PAGE_SIZE), MMU_SMALL_PAGE_SIZE, MMU_ALIASING_RW_NORMAL_ATTRS);
        if (ret)
        {
            printf("va: %p ,pa: %p mem map failed \n", (void *)(va + i * (MMU_SMALL_PAGE_SIZE)), (void *)(pa + i * (MMU_SMALL_PAGE_SIZE)));
            printf("FMemMap failed, ret = %d\n", ret);
            break;
        }
    }
    ret_acc += ret ;
    
    pa = MMU_ALIASING_PA_RO_DEVICE_MAP_BASE_ADDR;
    va = MMU_ALIASING_VA_RO_DEVICE_MAP_BASE_ADDR;

    for (i = 0; i < MMU_ALIASING_RO_DEVICE_MAP_SIZE / MMU_SMALL_PAGE_SIZE; i++)
    {
        ret = FMmuMap(va + i * (MMU_SMALL_PAGE_SIZE), pa + i * (MMU_SMALL_PAGE_SIZE), MMU_SMALL_PAGE_SIZE, MMU_ALIASING_RO_DEVICE_ATTRS);
        if (ret)
        {
            printf("va: %p ,pa: %p mem map failed \n", (void *)(va + i * (MMU_SMALL_PAGE_SIZE)), (void *)(pa + i * (MMU_SMALL_PAGE_SIZE)));
            printf("FMemMap failed, ret = %d\n", ret);
            break;
        }
    }
    ret_acc += ret ;
    
#ifdef __aarch64__

    /* AArch64 mappings */
    pa = MMU_64_PA_RW_NORMAL_MAP_BASE_ADDR;
    va = MMU_64_VA_RW_NORMAL_MAP_BASE_ADDR;
    
    for (i = 0; i < MMU_64_RW_NORMAL_MAP_SIZE / MMU_SMALL_PAGE_SIZE; i++)
    {
        ret = FMmuMap(va + i * (MMU_SMALL_PAGE_SIZE), pa + i * (MMU_SMALL_PAGE_SIZE), MMU_SMALL_PAGE_SIZE, MMU_64_RW_NORMAL_ATTRS);
        if (ret)
        {
            printf("va: %p ,pa: %p mem map failed \n", (void *)(va + i * (MMU_SMALL_PAGE_SIZE)), (void *)(pa + i * (MMU_SMALL_PAGE_SIZE)));
            printf("FMemMap failed, ret = %d\n", ret);
            break;
        }
    }
    ret_acc += ret ;

    pa = MMU_64_PA_RO_DEVICE_MAP_BASE_ADDR;
    va = MMU_64_VA_RO_DEVICE_MAP_BASE_ADDR;

    for (i = 0; i < MMU_64_RO_DEVICE_MAP_SIZE / MMU_SMALL_PAGE_SIZE; i++)
    {
        ret = FMmuMap(va + i * (MMU_SMALL_PAGE_SIZE), pa + i * (MMU_SMALL_PAGE_SIZE), MMU_SMALL_PAGE_SIZE, MMU_64_RO_DEVICE_ATTRS);
        if (ret)
        {
            printf("va: %p ,pa: %p mem map failed \n", (void *)(va + i * (MMU_SMALL_PAGE_SIZE)), (void *)(pa + i * (MMU_SMALL_PAGE_SIZE)));
            printf("FMemMap failed, ret = %d\n", ret);
            break;
        }
    }
    ret_acc += ret ;
    
    /* Aliasing region mapping for AArch64 */
    pa = MMU_64_ALIASING_PA_RW_NORMAL_MAP_BASE_ADDR;
    va = MMU_64_ALIASING_VA_RW_NORMAL_MAP_BASE_ADDR;

    for (i = 0; i < MMU_64_ALIASING_RW_NORMAL_MAP_SIZE / MMU_SMALL_PAGE_SIZE; i++)
    {
        ret = FMmuMap(va + i * (MMU_SMALL_PAGE_SIZE), pa + i * (MMU_SMALL_PAGE_SIZE), MMU_SMALL_PAGE_SIZE, MMU_64_RW_NORMAL_ATTRS);
        if (ret)
        {
            printf("va: %p ,pa: %p mem map failed \n", (void *)(va + i * (MMU_SMALL_PAGE_SIZE)), (void *)(pa + i * (MMU_SMALL_PAGE_SIZE)));
            printf("FMemMap failed, ret = %d\n", ret);
            break;
        }
    }
    ret_acc += ret ;

    pa = MMU_64_ALIASING_PA_RO_DEVICE_MAP_BASE_ADDR;
    va = MMU_64_ALIASING_VA_RO_DEVICE_MAP_BASE_ADDR;

    for (i = 0; i < MMU_64_ALIASING_RO_DEVICE_MAP_SIZE / MMU_SMALL_PAGE_SIZE; i++)
    {
        ret = FMmuMap(va + i * (MMU_SMALL_PAGE_SIZE), pa + i * (MMU_SMALL_PAGE_SIZE), MMU_SMALL_PAGE_SIZE, MMU_64_ALIASING_RO_DEVICE_ATTRS);
        if (ret)
        {
            printf("va: %p ,pa: %p mem map failed \n", (void *)(va + i * (MMU_SMALL_PAGE_SIZE)), (void *)(pa + i * (MMU_SMALL_PAGE_SIZE)));
            printf("FMemMap failed, ret = %d\n", ret);
            break;
        }
    }
    ret_acc += ret ;

#endif
    /* 重新构建mmu table 模型 */
    FMmuMapRetopology() ;

    /* use FMmuGetMappingByVA check */
    pa = MMU_PA_RW_NORMAL_MAP_BASE_ADDR ;
    va = MMU_VA_RW_NORMAL_MAP_BASE_ADDR ;
    for (i = 0; i < MMU_RW_NORMAL_MAP_SIZE/MMU_SMALL_PAGE_SIZE ; i++)
    {
        region_num = FMmuGetMappingByVA(va + i*(MMU_SMALL_PAGE_SIZE),&region) ;

        if(region_num)
        {
            if((region.base_pa == pa + i*(MMU_SMALL_PAGE_SIZE) )  && (region.base_va == va + i*(MMU_SMALL_PAGE_SIZE) 
            && (region.size == MMU_SMALL_PAGE_SIZE ) && (region.attrs == MMU_RW_NORMAL_ATTRS )) )
            {                
                continue;
            }
            else
            {
                printf("Region Base Physical Address: 0x%p\n", (void *)region.base_pa);
                printf("Region Base Virtual Address: 0x%p\n", (void *)region.base_va);
                printf("Region Size: 0x%zx\n", region.size);
                printf("Region Name: %s\n", region.name);
                printf("Region Attributes: 0x%x\n", region.attrs);
                printf("MMU_RW_NORMAL_ATTRS is 0x%x \n",MMU_RW_NORMAL_ATTRS) ;
                printf("va: %p ,pa: %p mem map failed \n",(void *)(va + i*(MMU_SMALL_PAGE_SIZE)),(void *)(pa + i*(MMU_SMALL_PAGE_SIZE)));
                region_num = 0 ;
                break;
            }
        }
        else
        {
            printf("va: %p ,pa: %p. not valid mapping \n",(void *)(va + i*(MMU_SMALL_PAGE_SIZE)),(void *)(pa + i*(MMU_SMALL_PAGE_SIZE))) ;
            break;
        }
    }
    ret_acc += region_num ? 0 : 1   ;

    pa = MMU_PA_RO_DEVICE_MAP_BASE_ADDR ;
    va = MMU_VA_RO_DEVICE_MAP_BASE_ADDR ;
    for (i = 0; i < MMU_RO_DEVICE_MAP_SIZE / MMU_SMALL_PAGE_SIZE; i++) 
    {
        region_num = FMmuGetMappingByVA(va + i * (MMU_SMALL_PAGE_SIZE), &region) ; 
        if (region_num) {
            if ((region.base_pa == pa + i * (MMU_SMALL_PAGE_SIZE)) && 
                (region.base_va == va + i * (MMU_SMALL_PAGE_SIZE)) && 
                (region.size == MMU_SMALL_PAGE_SIZE) && 
                (region.attrs == MMU_RO_DEVICE_ATTRS)) 
            {
                continue;
            }
            else 
            {
                printf("Region Base Physical Address: 0x%p\n", (void *)region.base_pa);
                printf("Region Base Virtual Address: 0x%p\n", (void *)region.base_va);
                printf("Region Size: 0x%zx\n", region.size);
                printf("Region Attributes: 0x%x\n", region.attrs);
                printf("MMU_RO_DEVICE_ATTRS is 0x%x \n`", MMU_RO_DEVICE_ATTRS);
                printf("va: %p ,pa: %p mem map failed \n", (void *)(va + i * (MMU_SMALL_PAGE_SIZE)), (void *)(pa + i * (MMU_SMALL_PAGE_SIZE)));
                region_num = 0 ;
                break;
            }
        }
        else
        {
            printf("va: %p ,pa: %p. not valid mapping \n",(void *)(va + i*(MMU_SMALL_PAGE_SIZE)),(void *)(pa + i*(MMU_SMALL_PAGE_SIZE))) ;
            break;
        }
    }
    ret_acc += region_num ? 0 : 1 ;
    
    pa = MMU_ALIASING_PA_RW_NORMAL_MAP_BASE_ADDR;
    va = MMU_ALIASING_VA_RW_NORMAL_MAP_BASE_ADDR;
    for (i = 0; i < MMU_ALIASING_RW_NORMAL_MAP_SIZE / MMU_SMALL_PAGE_SIZE; i++) 
    {
        region_num = FMmuGetMappingByVA(va + i * (MMU_SMALL_PAGE_SIZE), &region) ; 
        if (region_num) 
        {
            if ((region.base_pa == pa + i * (MMU_SMALL_PAGE_SIZE)) && 
                (region.base_va == va + i * (MMU_SMALL_PAGE_SIZE)) && 
                (region.size == MMU_SMALL_PAGE_SIZE) && 
                (region.attrs == MMU_ALIASING_RW_NORMAL_ATTRS)) 
            {
                continue;
            } 
            else 
            {
                printf("Region Base Physical Address: 0x%p\n", (void *)region.base_pa);
                printf("Region Base Virtual Address: 0x%p\n", (void *)region.base_va);
                printf("Region Size: 0x%zx\n", region.size);
                printf("Region Attributes: 0x%x\n", region.attrs);
                printf("MMU_ALIASING_RW_NORMAL_ATTRS is 0x%x \n", MMU_ALIASING_RW_NORMAL_ATTRS);
                printf("va: %p ,pa: %p mem map failed \n", (void *)(va + i * (MMU_SMALL_PAGE_SIZE)), (void *)(pa + i * (MMU_SMALL_PAGE_SIZE)));
                region_num = 0 ;
                break;
            }
        }
        else
        {
            printf("va: %p ,pa: %p. not valid mapping \n",(void *)(va + i*(MMU_SMALL_PAGE_SIZE)),(void *)(pa + i*(MMU_SMALL_PAGE_SIZE))) ;
            break;
        }
    }
    ret_acc += region_num ? 0 : 1 ;

    pa = MMU_ALIASING_PA_RO_DEVICE_MAP_BASE_ADDR;
    va = MMU_ALIASING_VA_RO_DEVICE_MAP_BASE_ADDR;
    for (i = 0; i < MMU_ALIASING_RO_DEVICE_MAP_SIZE / MMU_SMALL_PAGE_SIZE; i++) 
    {
        region_num = FMmuGetMappingByVA(va + i * (MMU_SMALL_PAGE_SIZE), &region) ; 
        if (region_num) 
        {
            if ((region.base_pa == pa + i * (MMU_SMALL_PAGE_SIZE)) && 
                (region.base_va == va + i * (MMU_SMALL_PAGE_SIZE)) && 
                (region.size == MMU_SMALL_PAGE_SIZE) && 
                (region.attrs == MMU_ALIASING_RO_DEVICE_ATTRS)) 
            {
                continue;
            } 
            else 
            {
                printf("Region Base Physical Address: 0x%p\n", (void *)region.base_pa);
                printf("Region Base Virtual Address: 0x%p\n", (void *)region.base_va);
                printf("Region Size: 0x%zx\n", region.size);
                printf("Region Attributes: 0x%x\n", region.attrs);
                printf("MMU_ALIASING_RO_DEVICE_ATTRS is 0x%x \n", MMU_ALIASING_RO_DEVICE_ATTRS);
                printf("va: %p ,pa: %p mem map failed \n", (void *)(va + i * (MMU_SMALL_PAGE_SIZE)), (void *)(pa + i * (MMU_SMALL_PAGE_SIZE)));
                break;
            }
        }
        else
        {
            printf("va: %p ,pa: %p. not valid mapping \n",(void *)(va + i*(MMU_SMALL_PAGE_SIZE)),(void *)(pa + i*(MMU_SMALL_PAGE_SIZE))) ;
            break;
        }
    }
    ret_acc += region_num ? 0 : 1 ;
    

#ifdef __aarch64__
    /* AArch64 mappings */
    pa = MMU_64_PA_RW_NORMAL_MAP_BASE_ADDR;
    va = MMU_64_VA_RW_NORMAL_MAP_BASE_ADDR;
    for (i = 0; i < MMU_64_RW_NORMAL_MAP_SIZE / MMU_SMALL_PAGE_SIZE; i++) 
    {
        region_num = FMmuGetMappingByVA(va + i * (MMU_SMALL_PAGE_SIZE), &region) ;  
        if (region_num) 
        {
            if ((region.base_pa == pa + i * (MMU_SMALL_PAGE_SIZE)) && 
                (region.base_va == va + i * (MMU_SMALL_PAGE_SIZE)) && 
                (region.size == MMU_SMALL_PAGE_SIZE) && 
                (region.attrs == MMU_64_RW_NORMAL_ATTRS)) 
            {
                continue;
            } 
            else 
            {
                printf("Region Base Physical Address: 0x%p\n", (void *)region.base_pa);
                printf("Region Base Virtual Address: 0x%p\n", (void *)region.base_va);
                printf("Region Size: 0x%zx\n", region.size);
                printf("Region Attributes: 0x%x\n", region.attrs);
                printf("MMU_64_RW_NORMAL_ATTRS is 0x%x \n", MMU_64_RW_NORMAL_ATTRS);
                printf("va: %p ,pa: %p mem map failed \n", (void *)(va + i * (MMU_SMALL_PAGE_SIZE)), (void *)(pa + i * (MMU_SMALL_PAGE_SIZE)));
                region_num = 0 ;
                break;
            }
        }
        else
        {
            printf("va: %p ,pa: %p. not valid mapping \n",(void *)(va + i*(MMU_SMALL_PAGE_SIZE)),(void *)(pa + i*(MMU_SMALL_PAGE_SIZE))) ;
            break;
        }
    }
    
    ret_acc += region_num ? 0 : 1 ;

    pa = MMU_64_PA_RO_DEVICE_MAP_BASE_ADDR;
    va = MMU_64_VA_RO_DEVICE_MAP_BASE_ADDR;
    for (i = 0; i < MMU_64_RO_DEVICE_MAP_SIZE / MMU_SMALL_PAGE_SIZE; i++) 
    {
        region_num = FMmuGetMappingByVA(va + i * (MMU_SMALL_PAGE_SIZE), &region) ; 
        if (region_num) 
        {
            if ((region.base_pa == pa + i * (MMU_SMALL_PAGE_SIZE)) && 
                (region.base_va == va + i * (MMU_SMALL_PAGE_SIZE)) && 
                (region.size == MMU_SMALL_PAGE_SIZE) && 
                (region.attrs == MMU_64_RO_DEVICE_ATTRS)) 
            {
                continue;
            } else {
                printf("Region Base Physical Address: 0x%p\n", (void *)region.base_pa);
                printf("Region Base Virtual Address: 0x%p\n", (void *)region.base_va);
                printf("Region Size: 0x%zx\n", region.size);
                printf("Region Attributes: 0x%x\n", region.attrs);
                printf("MMU_64_RO_DEVICE_ATTRS is 0x%x \n", MMU_64_RO_DEVICE_ATTRS);
                printf("va: %p ,pa: %p mem map failed \n", (void *)(va + i * (MMU_SMALL_PAGE_SIZE)), (void *)(pa + i * (MMU_SMALL_PAGE_SIZE)));
                region_num = 0 ;
                break;
            }
        }
        else
        {
            printf("va: %p ,pa: %p. not valid mapping \n",(void *)(va + i*(MMU_SMALL_PAGE_SIZE)),(void *)(pa + i*(MMU_SMALL_PAGE_SIZE))) ;
            break;
        }
    }
    
    ret_acc += region_num ? 0 : 1 ;

    /* Aliasing region mapping for AArch64 */
    pa = MMU_64_ALIASING_PA_RW_NORMAL_MAP_BASE_ADDR;
    va = MMU_64_ALIASING_VA_RW_NORMAL_MAP_BASE_ADDR;
    for (i = 0; i < MMU_64_ALIASING_RW_NORMAL_MAP_SIZE / MMU_SMALL_PAGE_SIZE; i++) 
    {
        region_num = FMmuGetMappingByVA(va + i * (MMU_SMALL_PAGE_SIZE), &region) ;
        
        if (region_num) 
        {
            if ((region.base_pa == pa + i * (MMU_SMALL_PAGE_SIZE)) && 
                (region.base_va == va + i * (MMU_SMALL_PAGE_SIZE)) && 
                (region.size == MMU_SMALL_PAGE_SIZE) && 
                (region.attrs == MMU_64_RW_NORMAL_ATTRS)) {
                continue;
            } else {
                printf("Region Base Physical Address: 0x%p\n", (void *)region.base_pa);
                printf("Region Base Virtual Address: 0x%p\n", (void *)region.base_va);
                printf("Region Size: 0x%zx\n", region.size);
                printf("Region Attributes: 0x%x\n", region.attrs);
                printf("MMU_64_RW_NORMAL_ATTRS is 0x%x \n", MMU_64_RW_NORMAL_ATTRS);
                printf("va: %p ,pa: %p mem map failed \n", (void *)(va + i * (MMU_SMALL_PAGE_SIZE)), (void *)(pa + i * (MMU_SMALL_PAGE_SIZE)));
                region_num = 0 ;
                break;
            }
        }
        else
        {
            printf("va: %p ,pa: %p. not valid mapping \n",(void *)(va + i*(MMU_SMALL_PAGE_SIZE)),(void *)(pa + i*(MMU_SMALL_PAGE_SIZE))) ;
            break;
        }
    }
    ret_acc += region_num ? 0 : 1 ;

    pa = MMU_64_ALIASING_PA_RO_DEVICE_MAP_BASE_ADDR;
    va = MMU_64_ALIASING_VA_RO_DEVICE_MAP_BASE_ADDR;
    for (i = 0; i < MMU_64_ALIASING_RO_DEVICE_MAP_SIZE / MMU_SMALL_PAGE_SIZE; i++) 
    {
        region_num = FMmuGetMappingByVA(va + i * (MMU_SMALL_PAGE_SIZE), &region) ; 
        if (region_num) 
        {
            if ((region.base_pa == pa + i * (MMU_SMALL_PAGE_SIZE)) && 
                (region.base_va == va + i * (MMU_SMALL_PAGE_SIZE)) && 
                (region.size == MMU_SMALL_PAGE_SIZE) && 
                (region.attrs == MMU_64_ALIASING_RO_DEVICE_ATTRS)) {
                continue;
            } else {
                printf("Region Base Physical Address: 0x%p\n", (void *)region.base_pa);
                printf("Region Base Virtual Address: 0x%p\n", (void *)region.base_va);
                printf("Region Size: 0x%zx\n", region.size);
                printf("Region Attributes: 0x%x\n", region.attrs);
                printf("MMU_64_ALIASING_RO_DEVICE_ATTRS is 0x%x \n", MMU_64_ALIASING_RO_DEVICE_ATTRS);
                printf("va: %p ,pa: %p mem map failed \n", (void *)(va + i * (MMU_SMALL_PAGE_SIZE)), (void *)(pa + i * (MMU_SMALL_PAGE_SIZE)));
                region_num = 0 ;
                break;
            }
        }
        else
        {
            printf("va: %p ,pa: %p. not valid mapping \n",(void *)(va + i*(MMU_SMALL_PAGE_SIZE)),(void *)(pa + i*(MMU_SMALL_PAGE_SIZE))) ;
            break;
        }
    }
    ret_acc += region_num ? 0 : 1 ;

#endif

    /* use FMmuGetPAByVA check */
    pa = MMU_PA_RW_NORMAL_MAP_BASE_ADDR ;
    va = MMU_VA_RW_NORMAL_MAP_BASE_ADDR ;
    for (i = 0; i < MMU_RW_NORMAL_MAP_SIZE/MMU_SMALL_PAGE_SIZE ; i++)
    {
        uintptr_t retrieved_pa;
        region_num = FMmuGetPAByVA(va + i*(MMU_SMALL_PAGE_SIZE), &retrieved_pa) ;
        if(region_num)
        {
            if(retrieved_pa == pa + i*(MMU_SMALL_PAGE_SIZE))
            {
                continue;
            }
            else
            {
                printf("MMU RW Normal PA mismatch: expected 0x%p, got 0x%p\n", (void *)(pa + i*(MMU_SMALL_PAGE_SIZE)), (void *)retrieved_pa);
                region_num = 0 ;
                break;
            }
        }
        else
        {
            printf("MMU RW Normal VA: 0x%p not mapped correctly\n", (void *)(va + i*(MMU_SMALL_PAGE_SIZE)));
            break;
        }
    }

    ret_acc += region_num ? 0 : 1 ;

    pa = MMU_PA_RO_DEVICE_MAP_BASE_ADDR ;
    va = MMU_VA_RO_DEVICE_MAP_BASE_ADDR ;
    for (i = 0; i < MMU_RO_DEVICE_MAP_SIZE / MMU_SMALL_PAGE_SIZE; i++) 
    {
        uintptr_t retrieved_pa;
        region_num = FMmuGetPAByVA(va + i * (MMU_SMALL_PAGE_SIZE), &retrieved_pa) ; 
        if (region_num) 
        {
            if (retrieved_pa == pa + i * (MMU_SMALL_PAGE_SIZE)) 
            {
                continue;
            } 
            else 
            {
                printf("MMU RO Device PA mismatch: expected 0x%p, got 0x%p\n", (void *)(pa + i*(MMU_SMALL_PAGE_SIZE)), (void *)retrieved_pa);
                region_num = 0 ;
                break;
            }
        } 
        else 
        {
            printf("MMU RO Device VA: 0x%p not mapped correctly\n", (void *)(va + i*(MMU_SMALL_PAGE_SIZE)));
            break;
        }
    }
    
    ret_acc += region_num ? 0 : 1 ;

    pa = MMU_ALIASING_PA_RW_NORMAL_MAP_BASE_ADDR;
    va = MMU_ALIASING_VA_RW_NORMAL_MAP_BASE_ADDR;
    for (i = 0; i < MMU_ALIASING_RW_NORMAL_MAP_SIZE / MMU_SMALL_PAGE_SIZE; i++) 
    {
        uintptr_t retrieved_pa;
        region_num = FMmuGetPAByVA(va + i * (MMU_SMALL_PAGE_SIZE), &retrieved_pa) ; 
        if (region_num) 
        {
            if (retrieved_pa == pa + i * (MMU_SMALL_PAGE_SIZE)) 
            {
                continue;
            } 
            else 
            {
                printf("MMU Aliasing RW Normal PA mismatch: expected 0x%p, got 0x%p\n", (void *)(pa + i*(MMU_SMALL_PAGE_SIZE)), (void *)retrieved_pa);
                region_num = 0 ;
                break;
            }
        } 
        else 
        {
            printf("MMU Aliasing RW Normal VA: 0x%p not mapped correctly\n", (void *)(va + i*(MMU_SMALL_PAGE_SIZE)));
            break;
        }
    }
    ret_acc += region_num ? 0 : 1 ;

    pa = MMU_ALIASING_PA_RO_DEVICE_MAP_BASE_ADDR;
    va = MMU_ALIASING_VA_RO_DEVICE_MAP_BASE_ADDR;
    for (i = 0; i < MMU_ALIASING_RO_DEVICE_MAP_SIZE / MMU_SMALL_PAGE_SIZE; i++) 
    {
        uintptr_t retrieved_pa;
        region_num = FMmuGetPAByVA(va + i * (MMU_SMALL_PAGE_SIZE), &retrieved_pa) ; 
        if (region_num) 
        {
            if (retrieved_pa == pa + i * (MMU_SMALL_PAGE_SIZE)) 
            {
                continue;
            } 
            else 
            {
                printf("MMU Aliasing RO Device PA mismatch: expected 0x%p, got 0x%p\n", (void *)(pa + i*(MMU_SMALL_PAGE_SIZE)), (void *)retrieved_pa);
                region_num = 0 ;
                break;
            }
        } 
        else 
        {
            printf("MMU Aliasing RO Device VA: 0x%p not mapped correctly\n", (void *)(va + i*(MMU_SMALL_PAGE_SIZE)));
            break;
        }
    }

    ret_acc += region_num ? 0 : 1 ;

#ifdef __aarch64__
    /* AArch64 mappings */
    pa = MMU_64_PA_RW_NORMAL_MAP_BASE_ADDR;
    va = MMU_64_VA_RW_NORMAL_MAP_BASE_ADDR;
    
    for (i = 0; i < MMU_64_RW_NORMAL_MAP_SIZE / MMU_SMALL_PAGE_SIZE; i++) 
    {
        uintptr_t retrieved_pa;
        region_num = FMmuGetPAByVA(va + i * (MMU_SMALL_PAGE_SIZE), &retrieved_pa);  
        if (region_num) 
        {
            if (retrieved_pa == pa + i * (MMU_SMALL_PAGE_SIZE)) 
            {
                continue;
            } 
            else 
            {
                printf("MMU 64 RW Normal PA mismatch: expected 0x%p, got 0x%p\n", (void *)(pa + i*(MMU_SMALL_PAGE_SIZE)), (void *)retrieved_pa);
                region_num = 0 ;
                break;
            }
        } 
        else 
        {
            printf("MMU 64 RW Normal VA: 0x%p not mapped correctly\n", (void *)(va + i*(MMU_SMALL_PAGE_SIZE)));
            break;
        }
    }

    ret_acc += region_num ? 0 : 1 ;

    pa = MMU_64_PA_RO_DEVICE_MAP_BASE_ADDR;
    va = MMU_64_VA_RO_DEVICE_MAP_BASE_ADDR;
    for (i = 0; i < MMU_64_RO_DEVICE_MAP_SIZE / MMU_SMALL_PAGE_SIZE; i++) 
    {
        uintptr_t retrieved_pa;
        region_num = FMmuGetPAByVA(va + i * (MMU_SMALL_PAGE_SIZE), &retrieved_pa) ; 
        if (region_num) 
        {
            if (retrieved_pa == pa + i * (MMU_SMALL_PAGE_SIZE)) 
            {
                continue;
            } 
            else 
            {
                printf("MMU 64 RO Device PA mismatch: expected 0x%p, got 0x%p\n", (void *)(pa + i*(MMU_SMALL_PAGE_SIZE)), (void *)retrieved_pa);
                region_num = 0 ;
                break;
            }
        } else {
            printf("MMU 64 RO Device VA: 0x%p not mapped correctly\n", (void *)(va + i*(MMU_SMALL_PAGE_SIZE)));
            break;
        }
    }
    
    ret_acc += region_num ? 0 : 1 ;

    /* Aliasing region mapping for AArch64 */
    pa = MMU_64_ALIASING_PA_RW_NORMAL_MAP_BASE_ADDR;
    va = MMU_64_ALIASING_VA_RW_NORMAL_MAP_BASE_ADDR;
    for (i = 0; i < MMU_64_ALIASING_RW_NORMAL_MAP_SIZE / MMU_SMALL_PAGE_SIZE; i++) 
    {
        uintptr_t retrieved_pa;
        region_num = FMmuGetPAByVA(va + i * (MMU_SMALL_PAGE_SIZE), &retrieved_pa) ;  
        if (region_num)
        {
            if (retrieved_pa == pa + i * (MMU_SMALL_PAGE_SIZE)) 
            {
                continue;
            } 
            else 
            {
                printf("MMU 64 Aliasing RW Normal PA mismatch: expected 0x%p, got 0x%p\n", (void *)(pa + i*(MMU_SMALL_PAGE_SIZE)), (void *)retrieved_pa);
                region_num = 0 ;
                break;
            }
        } else {
            printf("MMU 64 Aliasing RW Normal VA: 0x%p not mapped correctly\n", (void *)(va + i*(MMU_SMALL_PAGE_SIZE)));
            break;
        }
    }
    
    ret_acc += region_num ? 0 : 1 ;

    pa = MMU_64_ALIASING_PA_RO_DEVICE_MAP_BASE_ADDR;
    va = MMU_64_ALIASING_VA_RO_DEVICE_MAP_BASE_ADDR;
    for (i = 0; i < MMU_64_ALIASING_RO_DEVICE_MAP_SIZE / MMU_SMALL_PAGE_SIZE; i++) 
    {
        uintptr_t retrieved_pa;
        region_num = FMmuGetPAByVA(va + i * (MMU_SMALL_PAGE_SIZE), &retrieved_pa) ; 
        if (region_num) 
        {
            if (retrieved_pa == pa + i * (MMU_SMALL_PAGE_SIZE)) 
            {
                continue;
            } 
            else 
            {
                printf("MMU 64 Aliasing RO Device PA mismatch: expected 0x%p, got 0x%p\n", (void *)(pa + i*(MMU_SMALL_PAGE_SIZE)), (void *)retrieved_pa);
                region_num = 0 ;
                break;
            }
        } 
        else 
        {
            printf("MMU 64 Aliasing RO Device VA: 0x%p not mapped correctly\n", (void *)(va + i*(MMU_SMALL_PAGE_SIZE)));
            break;
        }
    }
    ret_acc += region_num ? 0 : 1 ;

#endif

    /* unmap region */
    /* Unmap RW normal memory */
    ret = FMmuUnMap(MMU_VA_RW_NORMAL_MAP_BASE_ADDR, MMU_RW_NORMAL_MAP_SIZE);
    if (ret)
    {
        printf("Unmap failed for VA: %p\n", (void *)MMU_VA_RW_NORMAL_MAP_BASE_ADDR);
    }
    ret_acc += ret ;

    /* Unmap RO device memory */
    ret = FMmuUnMap(MMU_VA_RO_DEVICE_MAP_BASE_ADDR, MMU_RO_DEVICE_MAP_SIZE);
    if (ret)
    {
        printf("Unmap failed for VA: %p\n", (void *)MMU_VA_RO_DEVICE_MAP_BASE_ADDR);
    }
    ret_acc += ret ;

    /* Unmap RW normal memory aliasing */
    ret = FMmuUnMap(MMU_ALIASING_VA_RW_NORMAL_MAP_BASE_ADDR, MMU_ALIASING_RW_NORMAL_MAP_SIZE);
    if (ret)
    {
        printf("Unmap failed for VA: %p\n", (void *)MMU_ALIASING_VA_RW_NORMAL_MAP_BASE_ADDR);
    }
    ret_acc += ret ;

    /* Unmap RO device memory aliasing */
    ret = FMmuUnMap(MMU_ALIASING_VA_RO_DEVICE_MAP_BASE_ADDR, MMU_ALIASING_RO_DEVICE_MAP_SIZE);
    if (ret)
    {
        printf("Unmap failed for VA: %p\n", (void *)MMU_ALIASING_VA_RO_DEVICE_MAP_BASE_ADDR);
    }
    ret_acc += ret ;

#ifdef __aarch64__
    /* Unmap 64-bit RW normal memory */
    ret = FMmuUnMap(MMU_64_VA_RW_NORMAL_MAP_BASE_ADDR, MMU_64_RW_NORMAL_MAP_SIZE);
    if (ret)
    {
        printf("Unmap failed for VA: %p\n", (void *)MMU_64_VA_RW_NORMAL_MAP_BASE_ADDR);
    }
    ret_acc += ret ;

    /* Unmap 64-bit RO device memory */
    ret = FMmuUnMap(MMU_64_VA_RO_DEVICE_MAP_BASE_ADDR, MMU_64_RO_DEVICE_MAP_SIZE);
    if (ret)
    {
        printf("Unmap failed for VA: %p\n", (void *)MMU_64_VA_RO_DEVICE_MAP_BASE_ADDR);
    }
    ret_acc += ret ;

    /* Unmap 64-bit RW normal memory aliasing */
    ret = FMmuUnMap(MMU_64_ALIASING_VA_RW_NORMAL_MAP_BASE_ADDR, MMU_64_ALIASING_RW_NORMAL_MAP_SIZE);
    if (ret)
    {
        printf("Unmap failed for VA: %p\n", (void *)MMU_64_ALIASING_VA_RW_NORMAL_MAP_BASE_ADDR);
    }
    ret_acc += ret ;

    /* Unmap 64-bit RO device memory aliasing */
    ret = FMmuUnMap(MMU_64_ALIASING_VA_RO_DEVICE_MAP_BASE_ADDR, MMU_64_ALIASING_RO_DEVICE_MAP_SIZE);
    if (ret)
    {
        printf("Unmap failed for VA: %p\n", (void *)MMU_64_ALIASING_VA_RO_DEVICE_MAP_BASE_ADDR);
    }
    ret_acc += ret ;
#endif
    if(ret_acc)
    {
        printf("%s@%d: Small page for va get pa example [failure].\r\n\r\n", __func__, __LINE__) ;
    }
    else
    {
        printf("%s@%d: Small page for va get pa example [success].\r\n\r\n", __func__, __LINE__) ;
    }

}


void FMmuVaGetPaSectionBlockTest(void)
{
    int ret ,ret_acc = 0;
    int i = 0 ;
    fsize_t region_num = 0 ;
    
    uintptr pa = 0;
    uintptr va = 0;
    struct ArmMmuRegion region;

    printf(" Section/block map for va get pa   \n");
    /* 2MB or 1MB section/block test */
    /* region map */
    pa = MMU_PA_RW_NORMAL_MAP_BASE_ADDR;
    va = MMU_VA_RW_NORMAL_MAP_BASE_ADDR;
    

    for (i = 0; i < MMU_RW_NORMAL_MAP_SIZE / MMU_SECTION_SIZE; i++)
    {
        ret = FMmuMap(va + i * MMU_SECTION_SIZE, pa + i * MMU_SECTION_SIZE, MMU_SECTION_SIZE, MMU_RW_NORMAL_ATTRS);
        if (ret)
        {
            printf("va: %p ,pa: %p mem map failed \n", (void *)(va + i * MMU_SECTION_SIZE), (void *)(pa + i * MMU_SECTION_SIZE));
            printf("FMemMap failed, ret = %d\n", ret);
            break;
        }
    }
    ret_acc += ret ;

    pa = MMU_PA_RO_DEVICE_MAP_BASE_ADDR;
    va = MMU_VA_RO_DEVICE_MAP_BASE_ADDR;

    for (i = 0; i < MMU_RO_DEVICE_MAP_SIZE / MMU_SECTION_SIZE; i++)
    {
        ret = FMmuMap(va + i * MMU_SECTION_SIZE, pa + i * MMU_SECTION_SIZE, MMU_SECTION_SIZE, MMU_RO_DEVICE_ATTRS);
        if (ret)
        {
            printf("va: %p ,pa: %p mem map failed \n", (void *)(va + i * MMU_SECTION_SIZE), (void *)(pa + i * MMU_SECTION_SIZE));
            printf("FMemMap failed, ret = %d\n", ret);
            break;
        }
    }
    ret_acc += ret ;

    /* Aliasing region mapping */
    pa = MMU_ALIASING_PA_RW_NORMAL_MAP_BASE_ADDR;
    va = MMU_ALIASING_VA_RW_NORMAL_MAP_BASE_ADDR;

    for (i = 0; i < MMU_ALIASING_RW_NORMAL_MAP_SIZE / MMU_SECTION_SIZE; i++)
    {
        ret = FMmuMap(va + i * MMU_SECTION_SIZE, pa + i * MMU_SECTION_SIZE, MMU_SECTION_SIZE, MMU_ALIASING_RW_NORMAL_ATTRS);
        if (ret)
        {
            printf("va: %p ,pa: %p mem map failed \n", (void *)(va + i * MMU_SECTION_SIZE), (void *)(pa + i * MMU_SECTION_SIZE));
            printf("FMemMap failed, ret = %d\n", ret);
            break;
        }
    }
    ret_acc += ret ;

    pa = MMU_ALIASING_PA_RO_DEVICE_MAP_BASE_ADDR;
    va = MMU_ALIASING_VA_RO_DEVICE_MAP_BASE_ADDR;

    for (i = 0; i < MMU_ALIASING_RO_DEVICE_MAP_SIZE / MMU_SECTION_SIZE; i++)
    {
        ret = FMmuMap(va + i * MMU_SECTION_SIZE, pa + i * MMU_SECTION_SIZE, MMU_SECTION_SIZE, MMU_ALIASING_RO_DEVICE_ATTRS);
        if (ret)
        {
            printf("va: %p ,pa: %p mem map failed \n", (void *)(va + i * MMU_SECTION_SIZE), (void *)(pa + i * MMU_SECTION_SIZE));
            printf("FMemMap failed, ret = %d\n", ret);
            break;
        }
    }
    ret_acc += ret ;

#ifdef __aarch64__
    /* AArch64 mappings */
    pa = MMU_64_PA_RW_NORMAL_MAP_BASE_ADDR;
    va = MMU_64_VA_RW_NORMAL_MAP_BASE_ADDR;
    
    for (i = 0; i < MMU_64_RW_NORMAL_MAP_SIZE / MMU_SECTION_SIZE; i++)
    {
        ret = FMmuMap(va + i * MMU_SECTION_SIZE, pa + i * MMU_SECTION_SIZE, MMU_SECTION_SIZE, MMU_64_RW_NORMAL_ATTRS);
        if (ret)
        {
            printf("va: %p ,pa: %p mem map failed \n", (void *)(va + i * MMU_SECTION_SIZE), (void *)(pa + i * MMU_SECTION_SIZE));
            printf("FMemMap failed, ret = %d\n", ret);
            break;
        }
    }
    ret_acc += ret ;

    pa = MMU_64_PA_RO_DEVICE_MAP_BASE_ADDR;
    va = MMU_64_VA_RO_DEVICE_MAP_BASE_ADDR;

    for (i = 0; i < MMU_64_RO_DEVICE_MAP_SIZE / MMU_SECTION_SIZE; i++)
    {
        ret = FMmuMap(va + i * MMU_SECTION_SIZE, pa + i * MMU_SECTION_SIZE, MMU_SECTION_SIZE, MMU_64_RO_DEVICE_ATTRS);
        if (ret)
        {
            printf("va: %p ,pa: %p mem map failed \n", (void *)(va + i * MMU_SECTION_SIZE), (void *)(pa + i * MMU_SECTION_SIZE));
            printf("FMemMap failed, ret = %d\n", ret);
            break;
        }
    }
    ret_acc += ret ;

    /* Aliasing region mapping for AArch64 */
    pa = MMU_64_ALIASING_PA_RW_NORMAL_MAP_BASE_ADDR;
    va = MMU_64_ALIASING_VA_RW_NORMAL_MAP_BASE_ADDR;

    for (i = 0; i < MMU_64_ALIASING_RW_NORMAL_MAP_SIZE / MMU_SECTION_SIZE; i++)
    {
        ret = FMmuMap(va + i * MMU_SECTION_SIZE, pa + i * MMU_SECTION_SIZE, MMU_SECTION_SIZE, MMU_64_RW_NORMAL_ATTRS);
        if (ret)
        {
            printf("va: %p ,pa: %p mem map failed \n", (void *)(va + i * MMU_SECTION_SIZE), (void *)(pa + i * MMU_SECTION_SIZE));
            printf("FMemMap failed, ret = %d\n", ret);
            break;
        }
    }
    ret_acc += ret ;

    pa = MMU_64_ALIASING_PA_RO_DEVICE_MAP_BASE_ADDR;
    va = MMU_64_ALIASING_VA_RO_DEVICE_MAP_BASE_ADDR;

    for (i = 0; i < MMU_64_ALIASING_RO_DEVICE_MAP_SIZE / MMU_SECTION_SIZE; i++)
    {
        ret = FMmuMap(va + i * MMU_SECTION_SIZE, pa + i * MMU_SECTION_SIZE, MMU_SECTION_SIZE, MMU_64_ALIASING_RO_DEVICE_ATTRS);
        if (ret)
        {
            printf("va: %p ,pa: %p mem map failed \n", (void *)(va + i * MMU_SECTION_SIZE), (void *)(pa + i * MMU_SECTION_SIZE));
            printf("FMemMap failed, ret = %d\n", ret);
            break;
        }
    }
    ret_acc += ret ;
    
#endif
    FMmuMapRetopology() ;
    
    pa = MMU_PA_RW_NORMAL_MAP_BASE_ADDR;
    va = MMU_VA_RW_NORMAL_MAP_BASE_ADDR;
    
    for (i = 0; i < MMU_RW_NORMAL_MAP_SIZE / MMU_SECTION_SIZE; i++)
    {
        region_num = FMmuGetMappingByVA(va + i * MMU_SECTION_SIZE, &region) ; 
        if (region_num)
        {
            if ((region.base_pa == pa + i * MMU_SECTION_SIZE) && 
                (region.base_va == va + i * MMU_SECTION_SIZE) && 
                (region.size == MMU_SECTION_SIZE) && 
                (region.attrs == MMU_RW_NORMAL_ATTRS))
            {
                continue;
            }
            else
            {
                printf("Region Base Physical Address: 0x%p\n", (void *)region.base_pa);
                printf("Region Base Virtual Address: 0x%p\n", (void *)region.base_va);
                printf("Region Size: 0x%zx\n", region.size);
                printf("Region Attributes: 0x%x\n", region.attrs);
                printf("MMU_RW_NORMAL_ATTRS is 0x%x \n", MMU_RW_NORMAL_ATTRS);
                printf("va: %p ,pa: %p mem map failed \n", (void *)(va + i * MMU_SECTION_SIZE), (void *)(pa + i * MMU_SECTION_SIZE));
                region_num = 0 ;
                break;
            }
        }
        else
        {
            printf("va: %p ,pa: %p. not valid mapping \n", (void *)(va + i * MMU_SECTION_SIZE), (void *)(pa + i * MMU_SECTION_SIZE));
            break;
        }
    }
    ret_acc += region_num ? 0 : 1 ;

    pa = MMU_PA_RO_DEVICE_MAP_BASE_ADDR;
    va = MMU_VA_RO_DEVICE_MAP_BASE_ADDR;
    for (i = 0; i < MMU_RO_DEVICE_MAP_SIZE / MMU_SECTION_SIZE; i++) 
    {
        region_num = FMmuGetMappingByVA(va + i * MMU_SECTION_SIZE, &region) ; 
        if (region_num) 
        {
            if ((region.base_pa == pa + i * MMU_SECTION_SIZE) && 
                (region.base_va == va + i * MMU_SECTION_SIZE) && 
                (region.size == MMU_SECTION_SIZE) && 
                (region.attrs == MMU_RO_DEVICE_ATTRS)) {
                continue;
            } else {
                printf("Region Base Physical Address: 0x%p\n", (void *)region.base_pa);
                printf("Region Base Virtual Address: 0x%p\n", (void *)region.base_va);
                printf("Region Size: 0x%zx\n", region.size);
                printf("Region Attributes: 0x%x\n", region.attrs);
                printf("MMU_RO_DEVICE_ATTRS is 0x%x \n", MMU_RO_DEVICE_ATTRS);
                printf("va: %p ,pa: %p mem map failed \n", (void *)(va + i * MMU_SECTION_SIZE), (void *)(pa + i * MMU_SECTION_SIZE));
                region_num = 0 ;
                break;
            }
        }
        else
        {
            printf("va: %p ,pa: %p. not valid mapping \n", (void *)(va + i * MMU_SECTION_SIZE), (void *)(pa + i * MMU_SECTION_SIZE));
            break;
        }
    }
    ret_acc += region_num ? 0 : 1 ;
    
    pa = MMU_ALIASING_PA_RW_NORMAL_MAP_BASE_ADDR;
    va = MMU_ALIASING_VA_RW_NORMAL_MAP_BASE_ADDR;
    for (i = 0; i < MMU_ALIASING_RW_NORMAL_MAP_SIZE / MMU_SECTION_SIZE; i++) 
    {
        region_num = FMmuGetMappingByVA(va + i * MMU_SECTION_SIZE, &region); 
        if (region_num) 
        {
            if ((region.base_pa == pa + i * MMU_SECTION_SIZE) && 
                (region.base_va == va + i * MMU_SECTION_SIZE) && 
                (region.size == MMU_SECTION_SIZE) && 
                (region.attrs == MMU_ALIASING_RW_NORMAL_ATTRS)) {
                continue;
            } else {
                printf("Region Base Physical Address: 0x%p\n", (void *)region.base_pa);
                printf("Region Base Virtual Address: 0x%p\n", (void *)region.base_va);
                printf("Region Size: 0x%zx\n", region.size);
                printf("Region Attributes: 0x%x\n", region.attrs);
                printf("MMU_ALIASING_RW_NORMAL_ATTRS is 0x%x \n", MMU_ALIASING_RW_NORMAL_ATTRS);
                printf("va: %p ,pa: %p mem map failed \n", (void *)(va + i * MMU_SECTION_SIZE), (void *)(pa + i * MMU_SECTION_SIZE));
                region_num = 0 ;
                break;
            }
        }
        else
        {
            printf("va: %p ,pa: %p. not valid mapping \n", (void *)(va + i * MMU_SECTION_SIZE), (void *)(pa + i * MMU_SECTION_SIZE));
            break;
        }
    }

    ret_acc += region_num ? 0 : 1 ;

    pa = MMU_ALIASING_PA_RO_DEVICE_MAP_BASE_ADDR;
    va = MMU_ALIASING_VA_RO_DEVICE_MAP_BASE_ADDR;
    for (i = 0; i < MMU_ALIASING_RO_DEVICE_MAP_SIZE / MMU_SECTION_SIZE; i++) 
    {
        region_num = FMmuGetMappingByVA(va + i * MMU_SECTION_SIZE, &region) ; 
        if (region_num) 
        {
            if ((region.base_pa == pa + i * MMU_SECTION_SIZE) && 
                (region.base_va == va + i * MMU_SECTION_SIZE) && 
                (region.size == MMU_SECTION_SIZE) && 
                (region.attrs == MMU_ALIASING_RO_DEVICE_ATTRS)) {
                continue;
            } else {
                printf("Region Base Physical Address: 0x%p\n", (void *)region.base_pa);
                printf("Region Base Virtual Address: 0x%p\n", (void *)region.base_va);
                printf("Region Size: 0x%zx\n", region.size);
                printf("Region Attributes: 0x%x\n", region.attrs);
                printf("MMU_ALIASING_RO_DEVICE_ATTRS is 0x%x \n", MMU_ALIASING_RO_DEVICE_ATTRS);
                printf("va: %p ,pa: %p mem map failed \n", (void *)(va + i * MMU_SECTION_SIZE), (void *)(pa + i * MMU_SECTION_SIZE));
                region_num = 0 ;
                break;
            }
        }
        else
        {
            printf("va: %p ,pa: %p. not valid mapping \n", (void *)(va + i * MMU_SECTION_SIZE), (void *)(pa + i * MMU_SECTION_SIZE));
            break;
        }
    }

    ret_acc += region_num ? 0 : 1 ;

#ifdef __aarch64__
    /* AArch64 mappings */
    pa = MMU_64_PA_RW_NORMAL_MAP_BASE_ADDR;
    va = MMU_64_VA_RW_NORMAL_MAP_BASE_ADDR;
    for (i = 0; i < MMU_64_RW_NORMAL_MAP_SIZE / MMU_SECTION_SIZE; i++) 
    {
        region_num = FMmuGetMappingByVA(va + i * MMU_SECTION_SIZE, &region) ; 
        if (region_num)
        {
            if ((region.base_pa == pa + i * MMU_SECTION_SIZE) && 
                (region.base_va == va + i * MMU_SECTION_SIZE) && 
                (region.size == MMU_SECTION_SIZE) && 
                (region.attrs == MMU_64_RW_NORMAL_ATTRS)) 
            {
                continue;
            } 
            else 
            {
                printf("Region Base Physical Address: 0x%p\n", (void *)region.base_pa);
                printf("Region Base Virtual Address: 0x%p\n", (void *)region.base_va);
                printf("Region Size: 0x%zx\n", region.size);
                printf("Region Attributes: 0x%x\n", region.attrs);
                printf("MMU_64_RW_NORMAL_ATTRS is 0x%x \n", MMU_64_RW_NORMAL_ATTRS);
                printf("va: %p ,pa: %p mem map failed \n", (void *)(va + i * MMU_SECTION_SIZE), (void *)(pa + i * MMU_SECTION_SIZE));
                break;
            }
        }
        else
        {
            printf("va: %p ,pa: %p. not valid mapping \n", (void *)(va + i * MMU_SECTION_SIZE), (void *)(pa + i * MMU_SECTION_SIZE));
            break;
        }
    }
    ret_acc += region_num ? 0 : 1 ;

    pa = MMU_64_PA_RO_DEVICE_MAP_BASE_ADDR;
    va = MMU_64_VA_RO_DEVICE_MAP_BASE_ADDR;
    for (i = 0; i < MMU_64_RO_DEVICE_MAP_SIZE / MMU_SECTION_SIZE; i++) 
    {
        region_num = FMmuGetMappingByVA(va + i * MMU_SECTION_SIZE, &region) ; 
        if (region_num) 
        {
            if ((region.base_pa == pa + i * MMU_SECTION_SIZE) && 
                (region.base_va == va + i * MMU_SECTION_SIZE) && 
                (region.size == MMU_SECTION_SIZE) && 
                (region.attrs == MMU_64_RO_DEVICE_ATTRS)) {
                continue;
            } else {
                printf("Region Base Physical Address: 0x%p\n", (void *)region.base_pa);
                printf("Region Base Virtual Address: 0x%p\n", (void *)region.base_va);
                printf("Region Size: 0x%zx\n", region.size);
                printf("Region Attributes: 0x%x\n", region.attrs);
                printf("MMU_64_RO_DEVICE_ATTRS is 0x%x \n", MMU_64_RO_DEVICE_ATTRS);
                printf("va: %p ,pa: %p mem map failed \n", (void *)(va + i * MMU_SECTION_SIZE), (void *)(pa + i * MMU_SECTION_SIZE));
                region_num = 0 ;
                break;
            }
        }
        else
        {
            printf("va: %p ,pa: %p. not valid mapping \n", (void *)(va + i * MMU_SECTION_SIZE), (void *)(pa + i * MMU_SECTION_SIZE));
            break;
        }
    }
    ret_acc += region_num ? 0 : 1 ;

    /* Aliasing region mapping for AArch64 */
    pa = MMU_64_ALIASING_PA_RW_NORMAL_MAP_BASE_ADDR;
    va = MMU_64_ALIASING_VA_RW_NORMAL_MAP_BASE_ADDR;
    for (i = 0; i < MMU_64_ALIASING_RW_NORMAL_MAP_SIZE / MMU_SECTION_SIZE; i++) 
    {
        region_num = FMmuGetMappingByVA(va + i * MMU_SECTION_SIZE, &region) ; 
        if (region_num) 
        {
            if ((region.base_pa == pa + i * MMU_SECTION_SIZE) && 
                (region.base_va == va + i * MMU_SECTION_SIZE) && 
                (region.size == MMU_SECTION_SIZE) && 
                (region.attrs == MMU_64_RW_NORMAL_ATTRS)) {
                continue;
            } else {
                printf("Region Base Physical Address: 0x%p\n", (void *)region.base_pa);
                printf("Region Base Virtual Address: 0x%p\n", (void *)region.base_va);
                printf("Region Size: 0x%zx\n", region.size);
                printf("Region Attributes: 0x%x\n", region.attrs);
                printf("MMU_64_RW_NORMAL_ATTRS is 0x%x \n", MMU_64_RW_NORMAL_ATTRS);
                printf("va: %p ,pa: %p mem map failed \n", (void *)(va + i * MMU_SECTION_SIZE), (void *)(pa + i * MMU_SECTION_SIZE));
                region_num = 0 ;
                break;
            }
        }
        else
        {
            printf("va: %p ,pa: %p. not valid mapping \n", (void *)(va + i * MMU_SECTION_SIZE), (void *)(pa + i * MMU_SECTION_SIZE));
            break;
        }
    }
    ret_acc += region_num ? 0 : 1 ;

    pa = MMU_64_ALIASING_PA_RO_DEVICE_MAP_BASE_ADDR;
    va = MMU_64_ALIASING_VA_RO_DEVICE_MAP_BASE_ADDR;
    for (i = 0; i < MMU_64_ALIASING_RO_DEVICE_MAP_SIZE / MMU_SECTION_SIZE; i++) 
    {
        region_num = FMmuGetMappingByVA(va + i * MMU_SECTION_SIZE, &region) ;
        if (region_num) 
        {
            if ((region.base_pa == pa + i * MMU_SECTION_SIZE) && 
                (region.base_va == va + i * MMU_SECTION_SIZE) && 
                (region.size == MMU_SECTION_SIZE) && 
                (region.attrs == MMU_64_ALIASING_RO_DEVICE_ATTRS)) 
            {
                continue;
            } 
            else 
            {
                printf("Region Base Physical Address: 0x%p\n", (void *)region.base_pa);
                printf("Region Base Virtual Address: 0x%p\n", (void *)region.base_va);
                printf("Region Size: 0x%zx\n", region.size);
                printf("Region Attributes: 0x%x\n", region.attrs);
                printf("MMU_64_ALIASING_RO_DEVICE_ATTRS is 0x%x \n", MMU_64_ALIASING_RO_DEVICE_ATTRS);
                printf("va: %p ,pa: %p mem map failed \n", (void *)(va + i * MMU_SECTION_SIZE), (void *)(pa + i * MMU_SECTION_SIZE));
                region_num = 0 ;
                break;
            }
        }
        else
        {
            printf("va: %p ,pa: %p. not valid mapping \n", (void *)(va + i * MMU_SECTION_SIZE), (void *)(pa + i * MMU_SECTION_SIZE));
            break;
        }
    }
    ret_acc += region_num ? 0 : 1 ;
#endif

    /* use FMmuGetPAByVA check */
    pa = MMU_PA_RW_NORMAL_MAP_BASE_ADDR;
    va = MMU_VA_RW_NORMAL_MAP_BASE_ADDR;
    for (i = 0; i < MMU_RW_NORMAL_MAP_SIZE / MMU_SECTION_SIZE; i++) {
        uintptr_t retrieved_pa;
        region_num = FMmuGetPAByVA(va + i * MMU_SECTION_SIZE, &retrieved_pa); 
        if (region_num) {
            if (retrieved_pa == pa + i * MMU_SECTION_SIZE) 
            {
                continue;
            } else {
                printf("MMU RW Normal PA mismatch: expected 0x%p, got 0x%p\n", (void *)(pa + i * MMU_SECTION_SIZE), (void *)retrieved_pa);
                region_num = 0 ;
                break;
            }
        } 
        else 
        {
            printf("MMU RW Normal VA: 0x%p not mapped correctly\n", (void *)(va + i * MMU_SECTION_SIZE));
            break;
        }
    }
    ret_acc += region_num ? 0 : 1 ;

    pa = MMU_PA_RO_DEVICE_MAP_BASE_ADDR;
    va = MMU_VA_RO_DEVICE_MAP_BASE_ADDR;
    for (i = 0; i < MMU_RO_DEVICE_MAP_SIZE / MMU_SECTION_SIZE; i++) 
    {
        uintptr_t retrieved_pa;
        region_num = FMmuGetPAByVA(va + i * MMU_SECTION_SIZE, &retrieved_pa) ; 
        if (region_num) 
        {
            if (retrieved_pa == pa + i * MMU_SECTION_SIZE) 
            {
                continue;
            }
            else 
            {
                printf("MMU RO Device PA mismatch: expected 0x%p, got 0x%p\n", (void *)(pa + i * MMU_SECTION_SIZE), (void *)retrieved_pa);
                region_num = 0 ;
                break;
            }
        } else {
            printf("MMU RO Device VA: 0x%p not mapped correctly\n", (void *)(va + i * MMU_SECTION_SIZE));
            break;
        }
    }
    ret_acc += region_num ? 0 : 1 ;

    pa = MMU_ALIASING_PA_RW_NORMAL_MAP_BASE_ADDR;
    va = MMU_ALIASING_VA_RW_NORMAL_MAP_BASE_ADDR;
    for (i = 0; i < MMU_ALIASING_RW_NORMAL_MAP_SIZE / MMU_SECTION_SIZE; i++) 
    {
        uintptr_t retrieved_pa;
        region_num = FMmuGetPAByVA(va + i * MMU_SECTION_SIZE, &retrieved_pa) ; 
        if (region_num) 
        {
            if (retrieved_pa == pa + i * MMU_SECTION_SIZE) 
            {
                continue;
            } 
            else 
            {
                printf("MMU Aliasing RW Normal PA mismatch: expected 0x%p, got 0x%p\n", (void *)(pa + i * MMU_SECTION_SIZE), (void *)retrieved_pa);
                region_num = 0 ;
                break;
            }
        } else {
            printf("MMU Aliasing RW Normal VA: 0x%p not mapped correctly\n", (void *)(va + i * MMU_SECTION_SIZE));
            break;
        }
    }
    ret_acc += region_num ? 0 : 1 ;

    pa = MMU_ALIASING_PA_RO_DEVICE_MAP_BASE_ADDR;
    va = MMU_ALIASING_VA_RO_DEVICE_MAP_BASE_ADDR;
    for (i = 0; i < MMU_ALIASING_RO_DEVICE_MAP_SIZE / MMU_SECTION_SIZE; i++) 
    {
        uintptr_t retrieved_pa;
        region_num = FMmuGetPAByVA(va + i * MMU_SECTION_SIZE, &retrieved_pa) ; 
        if (region_num) {
            if (retrieved_pa == pa + i * MMU_SECTION_SIZE) 
            {
                continue;
            } 
            else 
            {
                printf("MMU Aliasing RO Device PA mismatch: expected 0x%p, got 0x%p\n", (void *)(pa + i * MMU_SECTION_SIZE), (void *)retrieved_pa);
                region_num = 0 ;
                break;
            }
        } 
        else 
        {
            printf("MMU Aliasing RO Device VA: 0x%p not mapped correctly\n", (void *)(va + i * MMU_SECTION_SIZE));
            break;
        }
    }
    ret_acc += region_num ? 0 : 1 ;

#ifdef __aarch64__
    /* AArch64 mappings */
    pa = MMU_64_PA_RW_NORMAL_MAP_BASE_ADDR;
    va = MMU_64_VA_RW_NORMAL_MAP_BASE_ADDR;
    for (i = 0; i < MMU_64_RW_NORMAL_MAP_SIZE / MMU_SECTION_SIZE; i++) 
    {
        uintptr_t retrieved_pa;
        region_num = FMmuGetPAByVA(va + i * MMU_SECTION_SIZE, &retrieved_pa) ; 
        if (region_num) 
        {
            if (retrieved_pa == pa + i * MMU_SECTION_SIZE) 
            {
                continue;
            }
            else 
            {
                printf("MMU 64 RW Normal PA mismatch: expected 0x%p, got 0x%p\n", (void *)(pa + i * MMU_SECTION_SIZE), (void *)retrieved_pa);
                region_num = 0 ;
                break;
            }
        } else {
            printf("MMU 64 RW Normal VA: 0x%p not mapped correctly\n", (void *)(va + i * MMU_SECTION_SIZE));
            break;
        }
    }
    ret_acc += region_num ? 0 : 1 ;
    
    pa = MMU_64_PA_RO_DEVICE_MAP_BASE_ADDR;
    va = MMU_64_VA_RO_DEVICE_MAP_BASE_ADDR;
    for (i = 0; i < MMU_64_RO_DEVICE_MAP_SIZE / MMU_SECTION_SIZE; i++) {
        uintptr_t retrieved_pa;
        region_num = FMmuGetPAByVA(va + i * MMU_SECTION_SIZE, &retrieved_pa);  
        if (region_num) 
        {
            if (retrieved_pa == pa + i * MMU_SECTION_SIZE) {
                continue;
            } else {
                printf("MMU 64 RO Device PA mismatch: expected 0x%p, got 0x%p\n", (void *)(pa + i * MMU_SECTION_SIZE), (void *)retrieved_pa);
                break;
            }
        } 
        else 
        {
            printf("MMU 64 RO Device VA: 0x%p not mapped correctly\n", (void *)(va + i * MMU_SECTION_SIZE));
            break;
        }
    }
    ret_acc += region_num ? 0 : 1 ;
    /* Aliasing region mapping for AArch64 */
    pa = MMU_64_ALIASING_PA_RW_NORMAL_MAP_BASE_ADDR;
    va = MMU_64_ALIASING_VA_RW_NORMAL_MAP_BASE_ADDR;
    for (i = 0; i < MMU_64_ALIASING_RW_NORMAL_MAP_SIZE / MMU_SECTION_SIZE; i++) {
        uintptr_t retrieved_pa;
        region_num = FMmuGetPAByVA(va + i * MMU_SECTION_SIZE, &retrieved_pa) ; 
        if (region_num) 
        {
            if (retrieved_pa == pa + i * MMU_SECTION_SIZE) {
                continue;
            } else {
                printf("MMU 64 Aliasing RW Normal PA mismatch: expected 0x%p, got 0x%p\n", (void *)(pa + i * MMU_SECTION_SIZE), (void *)retrieved_pa);
                break;
            }
        } else {
            printf("MMU 64 Aliasing RW Normal VA: 0x%p not mapped correctly\n", (void *)(va + i * MMU_SECTION_SIZE));
            break;
        }
    }
    ret_acc += region_num ? 0 : 1 ;

    pa = MMU_64_ALIASING_PA_RO_DEVICE_MAP_BASE_ADDR;
    va = MMU_64_ALIASING_VA_RO_DEVICE_MAP_BASE_ADDR;
    for (i = 0; i < MMU_64_ALIASING_RO_DEVICE_MAP_SIZE / MMU_SECTION_SIZE; i++) {
        uintptr_t retrieved_pa;
        region_num = FMmuGetPAByVA(va + i * MMU_SECTION_SIZE, &retrieved_pa);
        if (region_num) 
        {
            if (retrieved_pa == pa + i * MMU_SECTION_SIZE) {
                continue;
            } 
            else 
            {
                printf("MMU 64 Aliasing RO Device PA mismatch: expected 0x%p, got 0x%p\n", (void *)(pa + i * MMU_SECTION_SIZE), (void *)retrieved_pa);
                region_num = 0 ;
                break;
            }
        } else {
            printf("MMU 64 Aliasing RO Device VA: 0x%p not mapped correctly\n", (void *)(va + i * MMU_SECTION_SIZE));
            break;
        }
    }
    ret_acc += region_num ? 0 : 1 ;
#endif

    /* unmap region */

    /* Unmap RW normal memory */
    ret = FMmuUnMap(MMU_VA_RW_NORMAL_MAP_BASE_ADDR, MMU_RW_NORMAL_MAP_SIZE);
    if (ret)
    {
        printf("Unmap failed for VA: %p\n", (void *)MMU_VA_RW_NORMAL_MAP_BASE_ADDR);
    }

    /* Unmap RO device memory */
    ret = FMmuUnMap(MMU_VA_RO_DEVICE_MAP_BASE_ADDR, MMU_RO_DEVICE_MAP_SIZE);
    if (ret)
    {
        printf("Unmap failed for VA: %p\n", (void *)MMU_VA_RO_DEVICE_MAP_BASE_ADDR);
    }

    /* Unmap RW normal memory aliasing */
    ret = FMmuUnMap(MMU_ALIASING_VA_RW_NORMAL_MAP_BASE_ADDR, MMU_ALIASING_RW_NORMAL_MAP_SIZE);
    if (ret)
    {
        printf("Unmap failed for VA: %p\n", (void *)MMU_ALIASING_VA_RW_NORMAL_MAP_BASE_ADDR);
    }

    /* Unmap RO device memory aliasing */
    ret = FMmuUnMap(MMU_ALIASING_VA_RO_DEVICE_MAP_BASE_ADDR, MMU_ALIASING_RO_DEVICE_MAP_SIZE);
    if (ret)
    {
        printf("Unmap failed for VA: %p\n", (void *)MMU_ALIASING_VA_RO_DEVICE_MAP_BASE_ADDR);
    }

#ifdef __aarch64__
    /* Unmap 64-bit RW normal memory */
    ret = FMmuUnMap(MMU_64_VA_RW_NORMAL_MAP_BASE_ADDR, MMU_64_RW_NORMAL_MAP_SIZE);
    if (ret)
    {
        printf("Unmap failed for VA: %p\n", (void *)MMU_64_VA_RW_NORMAL_MAP_BASE_ADDR);
    }

    /* Unmap 64-bit RO device memory */
    ret = FMmuUnMap(MMU_64_VA_RO_DEVICE_MAP_BASE_ADDR, MMU_64_RO_DEVICE_MAP_SIZE);
    if (ret)
    {
        printf("Unmap failed for VA: %p\n", (void *)MMU_64_VA_RO_DEVICE_MAP_BASE_ADDR);
    }

    /* Unmap 64-bit RW normal memory aliasing */
    ret = FMmuUnMap(MMU_64_ALIASING_VA_RW_NORMAL_MAP_BASE_ADDR, MMU_64_ALIASING_RW_NORMAL_MAP_SIZE);
    if (ret)
    {
        printf("Unmap failed for VA: %p\n", (void *)MMU_64_ALIASING_VA_RW_NORMAL_MAP_BASE_ADDR);
    }

    /* Unmap 64-bit RO device memory aliasing */
    ret = FMmuUnMap(MMU_64_ALIASING_VA_RO_DEVICE_MAP_BASE_ADDR, MMU_64_ALIASING_RO_DEVICE_MAP_SIZE);
    if (ret)
    {
        printf("Unmap failed for VA: %p\n", (void *)MMU_64_ALIASING_VA_RO_DEVICE_MAP_BASE_ADDR);
    }
#endif
    
    if(ret_acc)
    {
        printf("%s@%d: Section/block map for va get pa example [failure].\r\n\r\n", __func__, __LINE__) ;
    }
    else
    {
        printf("%s@%d: Section/block map for va get pa example [success].\r\n\r\n", __func__, __LINE__) ;
    }

}

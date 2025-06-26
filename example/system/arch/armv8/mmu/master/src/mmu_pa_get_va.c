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
 * FilePath: mmu_pa_get_va.c
 * Created Date: 2024-05-29 17:46:32
 * Last Modified: 2024-06-03 19:00:50
 * Description:  This file is for
 * 
 * Modify History:
 *  Ver      Who        Date               Changes
 * -----  ----------  --------  ---------------------------------
 */
#include "fmmu.h"
#include "stdio.h"
#include "fkernel.h"

#define MMU_REGION_MAX_NUM 10

#define MMU_SMALL_PAGE_SIZE 0x1000

#ifdef  __aarch64__
#define MMU_SECTION_SIZE 0x200000
#else
#define MMU_SECTION_SIZE 0x100000
#endif

#define MMU_VA_RW_NORMAL_MAP_BASE_ADDR 0xa0000000
#define MMU_PA_RW_NORMAL_MAP_BASE_ADDR 0xa0000000
#define MMU_RW_NORMAL_MAP_SIZE 0x200000
#define MMU_RW_NORMAL_ATTRS     (MT_NS | MT_NORMAL | MT_P_RW_U_NA)


#define MMU_VA_RO_DEVICE_MAP_BASE_ADDR 0xb0000000
#define MMU_PA_RO_DEVICE_MAP_BASE_ADDR MMU_PA_RW_NORMAL_MAP_BASE_ADDR
#define MMU_RO_DEVICE_MAP_SIZE 0x200000
#define MMU_RO_DEVICE_ATTRS     (MT_NS | MT_DEVICE_NGNRNE | MT_P_RO_U_NA)

#define MMU_ALIASING_VA_RW_NORMAL_MAP_BASE_ADDR 0xc0000000
#define MMU_ALIASING_PA_RW_NORMAL_MAP_BASE_ADDR MMU_PA_RW_NORMAL_MAP_BASE_ADDR
#define MMU_ALIASING_RW_NORMAL_MAP_SIZE 0x200000
#define MMU_ALIASING_RW_NORMAL_ATTRS     (MT_NS | MT_NORMAL | MT_P_RW_U_NA)


#define MMU_ALIASING_VA_RO_DEVICE_MAP_BASE_ADDR 0xd0000000
#define MMU_ALIASING_PA_RO_DEVICE_MAP_BASE_ADDR MMU_PA_RW_NORMAL_MAP_BASE_ADDR
#define MMU_ALIASING_RO_DEVICE_MAP_SIZE 0x200000
#define MMU_ALIASING_RO_DEVICE_ATTRS     (MT_NS | MT_DEVICE_NGNRNE | MT_P_RO_U_NA)


#ifdef  __aarch64__

/***********************************/
#define MMU_64_VA_RW_NORMAL_MAP_BASE_ADDR 0x2000000000
#define MMU_64_PA_RW_NORMAL_MAP_BASE_ADDR 0x2000000000
#define MMU_64_RW_NORMAL_MAP_SIZE 0x200000
#define MMU_64_RW_NORMAL_ATTRS     (MT_NS | MT_NORMAL | MT_P_RW_U_NA)


#define MMU_64_VA_RO_DEVICE_MAP_BASE_ADDR 0x2010000000
#define MMU_64_PA_RO_DEVICE_MAP_BASE_ADDR 0x2010000000
#define MMU_64_RO_DEVICE_MAP_SIZE 0x200000
#define MMU_64_RO_DEVICE_ATTRS     (MT_NS | MT_DEVICE_NGNRNE | MT_P_RO_U_NA)

#define MMU_64_ALIASING_VA_RW_NORMAL_MAP_BASE_ADDR 0x2020000000
#define MMU_64_ALIASING_PA_RW_NORMAL_MAP_BASE_ADDR MMU_64_PA_RW_NORMAL_MAP_BASE_ADDR
#define MMU_64_ALIASING_RW_NORMAL_MAP_SIZE 0x200000
#define MMU_64_ALIASING_RW_NORMAL_ATTRS     (MT_NS | MT_NORMAL | MT_P_RW_U_NA)


#define MMU_64_ALIASING_VA_RO_DEVICE_MAP_BASE_ADDR 0x2030000000
#define MMU_64_ALIASING_PA_RO_DEVICE_MAP_BASE_ADDR MMU_64_PA_RO_DEVICE_MAP_BASE_ADDR
#define MMU_64_ALIASING_RO_DEVICE_MAP_SIZE 0x200000
#define MMU_64_ALIASING_RO_DEVICE_ATTRS     (MT_NS | MT_DEVICE_NGNRNE | MT_P_RO_U_NA)

#endif 



void FMmuPaGetVaSmallPageTest(void)
{
    int ret ,ret_acc = 0 ;
    int i = 0 , j = 0;
    /* 4KB test */
    uintptr pa = (uintptr)NULL  ;
    uintptr va = (uintptr)NULL  ;
    struct ArmMmuRegion region[MMU_REGION_MAX_NUM] ;
    fsize_t region_num = 0 ;

    printf("4KB small page map for pa get va \n");
    /* region 4KB map */
    pa = MMU_PA_RW_NORMAL_MAP_BASE_ADDR ;
    va = MMU_VA_RW_NORMAL_MAP_BASE_ADDR ;
    
    for (i = 0; i < MMU_RW_NORMAL_MAP_SIZE/MMU_SMALL_PAGE_SIZE; i++)
    {
        ret = FMmuMap(va + i*(MMU_SMALL_PAGE_SIZE),pa + i*(MMU_SMALL_PAGE_SIZE),MMU_SMALL_PAGE_SIZE,MMU_RW_NORMAL_ATTRS) ;
        if(ret)
        {
            printf("va: %p ,pa: %p memmap failed \n",(void *)(va + i*(MMU_SMALL_PAGE_SIZE)),(void *)(pa + i*(MMU_SMALL_PAGE_SIZE)));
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
            printf("va: %p ,pa: %p memmap failed \n",(void *)(va + i*(MMU_SMALL_PAGE_SIZE)),(void *)(pa + i*(MMU_SMALL_PAGE_SIZE)));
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
            printf("va: %p ,pa: %p memmap failed \n", (void *)(va + i * (MMU_SMALL_PAGE_SIZE)), (void *)(pa + i * (MMU_SMALL_PAGE_SIZE)));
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
            printf("va: %p ,pa: %p memmap failed \n", (void *)(va + i * (MMU_SMALL_PAGE_SIZE)), (void *)(pa + i * (MMU_SMALL_PAGE_SIZE)));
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
            printf("va: %p ,pa: %p memmap failed \n", (void *)(va + i * (MMU_SMALL_PAGE_SIZE)), (void *)(pa + i * (MMU_SMALL_PAGE_SIZE)));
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
            printf("va: %p ,pa: %p memmap failed \n", (void *)(va + i * (MMU_SMALL_PAGE_SIZE)), (void *)(pa + i * (MMU_SMALL_PAGE_SIZE)));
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
        ret = FMmuMap(va + i * (MMU_SMALL_PAGE_SIZE), pa + i * (MMU_SMALL_PAGE_SIZE), MMU_SMALL_PAGE_SIZE, MMU_64_ALIASING_RW_NORMAL_ATTRS);
        if (ret)
        {
            printf("va: %p ,pa: %p memmap failed \n", (void *)(va + i * (MMU_SMALL_PAGE_SIZE)), (void *)(pa + i * (MMU_SMALL_PAGE_SIZE)));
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
            printf("va: %p ,pa: %p memmap failed \n", (void *)(va + i * (MMU_SMALL_PAGE_SIZE)), (void *)(pa + i * (MMU_SMALL_PAGE_SIZE)));
            printf("FMemMap failed, ret = %d\n", ret);
            break;
        }
    }
    ret_acc += ret ;

#endif

    FMmuMapRetopology() ;

    u32 match_found ,temp_found;
    pa = MMU_PA_RW_NORMAL_MAP_BASE_ADDR;
    for (i = 0; i < MMU_RW_NORMAL_MAP_SIZE / MMU_SMALL_PAGE_SIZE; i++) 
    {
        region_num = FMmuGetMappingsByPA(pa + i * (MMU_SMALL_PAGE_SIZE), &region[0], MMU_REGION_MAX_NUM);
        if (region_num > 0) 
        {
                uintptr expected_va[] = {
                    MMU_VA_RW_NORMAL_MAP_BASE_ADDR,
                    MMU_VA_RO_DEVICE_MAP_BASE_ADDR,
                    MMU_ALIASING_VA_RW_NORMAL_MAP_BASE_ADDR,
                    MMU_ALIASING_VA_RO_DEVICE_MAP_BASE_ADDR
                };

                uint32_t expected_attrs[] = {
                    MMU_RW_NORMAL_ATTRS,
                    MMU_RO_DEVICE_ATTRS,
                    MMU_ALIASING_RW_NORMAL_ATTRS,
                    MMU_ALIASING_RO_DEVICE_ATTRS
                };
                
                match_found = 0 ;
                for (j = 0; j < region_num; j++) 
                {
                    temp_found = match_found ;
                    for (size_t k = 0; k < sizeof(expected_va) / sizeof(expected_va[0]); k++) 
                    {
                        
                        if ((region[j].base_pa == pa + i * (MMU_SMALL_PAGE_SIZE)) &&
                            (region[j].base_va == expected_va[k] + i * (MMU_SMALL_PAGE_SIZE)) &&
                            (region[j].size == MMU_SMALL_PAGE_SIZE) &&
                            (region[j].attrs == expected_attrs[k])) 
                        {
                            if((1 << k) & match_found)
                            {
                                printf("region is already mapped \n") ;
                            }
                            else
                            {
                                match_found |= (1 << k) ;
                            }
                        }
                    }

                    if(temp_found == match_found )
                    {
                        printf("not found match \n") ;
                        region_num = 0 ;
                        break;
                    }
                }
                
                if (match_found != GENMASK((sizeof(expected_va) / sizeof(expected_va[0])) - 1, 0)) 
                {
                    printf("Small page mapping test failed \n") ;
                    printf("Want match_found: is %x\n", region_num) ;
                    printf("region_num: is 0x%x\n", match_found) ;
                    region_num = 0 ;
                    break;
                }
        }
    }
    
    ret_acc += region_num ? 0 : 1   ;


#ifdef __aarch64__
   
    pa = MMU_64_PA_RW_NORMAL_MAP_BASE_ADDR;
    for (i = 0; i < MMU_RW_NORMAL_MAP_SIZE / MMU_SMALL_PAGE_SIZE; i++) 
    {
        region_num = FMmuGetMappingsByPA(pa + i * (MMU_SMALL_PAGE_SIZE), &region[0], MMU_REGION_MAX_NUM);
        if (region_num > 0) 
        {
                uintptr expected_va[] = {
                    MMU_64_VA_RW_NORMAL_MAP_BASE_ADDR,
                    MMU_64_ALIASING_VA_RW_NORMAL_MAP_BASE_ADDR
                };

                uint32_t expected_attrs[] = {
                    MMU_64_RW_NORMAL_ATTRS,
                    MMU_64_ALIASING_RW_NORMAL_ATTRS,
                };
                
                match_found = 0 ;
                for (j = 0; j < region_num; j++) 
                {
                    temp_found = match_found ;
                    for (size_t k = 0; k < sizeof(expected_va) / sizeof(expected_va[0]); k++) 
                    {
                        if ((region[j].base_pa == pa + i * (MMU_SMALL_PAGE_SIZE)) &&
                            (region[j].base_va == expected_va[k] + i * (MMU_SMALL_PAGE_SIZE)) &&
                            (region[j].size == MMU_SMALL_PAGE_SIZE) &&
                            (region[j].attrs == expected_attrs[k])) 
                        {
                            if((1 << k) & match_found)
                            {
                                printf("region is already mapped \n") ;
                            }
                            else
                            {
                                match_found |= (1 << k) ;
                            }
                        }
                    }

                    if(temp_found == match_found )
                    {
                        printf("not found match \n") ;
                        region_num = 0 ;
                        break;
                    }
                }
                
                if (match_found != GENMASK((sizeof(expected_va) / sizeof(expected_va[0])) - 1, 0)) 
                {
                    printf("64 page mapping test failed \n") ;
                    printf("Want match_found: is %x\n", region_num) ;
                    printf("region_num: is 0x%x\n", match_found) ;
                    region_num = 0 ;
                    break;
                }
        }
    }
    ret_acc += region_num ? 0 : 1   ;

    
    pa = MMU_64_PA_RO_DEVICE_MAP_BASE_ADDR;
    for (i = 0; i < MMU_RW_NORMAL_MAP_SIZE / MMU_SMALL_PAGE_SIZE; i++) 
    {
        region_num = FMmuGetMappingsByPA(pa + i * (MMU_SMALL_PAGE_SIZE), &region[0], MMU_REGION_MAX_NUM);
        if (region_num > 0) 
        {
                uintptr expected_va[] = {
                    MMU_64_VA_RO_DEVICE_MAP_BASE_ADDR,
                    MMU_64_ALIASING_VA_RO_DEVICE_MAP_BASE_ADDR
                };

                uint32_t expected_attrs[] = {
                    MMU_64_RO_DEVICE_ATTRS,
                    MMU_64_ALIASING_RO_DEVICE_ATTRS,
                };
                
                match_found = 0 ;
                for (j = 0; j < region_num; j++) 
                {
                    temp_found = match_found ;
                    for (size_t k = 0; k < sizeof(expected_va) / sizeof(expected_va[0]); k++) 
                    {
                        if ((region[j].base_pa == pa + i * (MMU_SMALL_PAGE_SIZE)) &&
                            (region[j].base_va == expected_va[k] + i * (MMU_SMALL_PAGE_SIZE)) &&
                            (region[j].size == MMU_SMALL_PAGE_SIZE) &&
                            (region[j].attrs == expected_attrs[k])) 
                        {
                            if((1 << k) & match_found)
                            {
                                printf("region is already mapped \n") ;
                            }
                            else
                            {
                                match_found |= (1 << k) ;
                            }
                        }
                    }

                    if(temp_found == match_found )
                    {
                        printf("not found match \n") ;
                        region_num = 0 ;
                        break;
                    }
                }
                
                if (match_found !=  GENMASK((sizeof(expected_va) / sizeof(expected_va[0])) - 1, 0)) 
                {
                    printf("64  other page mapping test failed \n") ;
                    printf("Want match_found: is %x\n", region_num) ;
                    printf("region_num: is 0x%x\n", match_found) ;
                    region_num = 0 ;
                    break;
                }
        }
    }
    ret_acc += region_num ? 0 : 1   ;
#endif

    /* unmap region */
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
        printf("%s@%d: Small page for pa get va example [failure].\r\n\r\n", __func__, __LINE__) ;
    }
    else
    {
        printf("%s@%d: Small page for pa get va example [success].\r\n\r\n", __func__, __LINE__) ;
    }

}

void FMmuPaGetVaSectionBlockTest(void)
{
    int ret ,ret_acc = 0;
    int i = 0 , j = 0;
    /* 4KB test */
    uintptr pa = (uintptr)NULL  ;
    uintptr va = (uintptr)NULL  ;
    struct ArmMmuRegion region[MMU_REGION_MAX_NUM] ;
    fsize_t region_num = 0 ;

    printf("Section/block map for pa get va \n");
    /* region 4KB map */
    pa = MMU_PA_RW_NORMAL_MAP_BASE_ADDR ;
    va = MMU_VA_RW_NORMAL_MAP_BASE_ADDR ;
    
    for (i = 0; i < MMU_RW_NORMAL_MAP_SIZE/MMU_SECTION_SIZE; i++)
    {
        ret = FMmuMap(va + i*(MMU_SECTION_SIZE),pa + i*(MMU_SECTION_SIZE),MMU_SECTION_SIZE,MMU_RW_NORMAL_ATTRS) ;
        if(ret)
        {
            printf("va: %p ,pa: %p memmap failed \n",(void *)(va + i*(MMU_SECTION_SIZE)),(void *)(pa + i*(MMU_SECTION_SIZE)));
            printf("FMemMap failed, ret = %d\n",ret);
            break;
        }
    }
    ret_acc += ret ;
    
    pa = MMU_PA_RO_DEVICE_MAP_BASE_ADDR ;
    va = MMU_VA_RO_DEVICE_MAP_BASE_ADDR ;

    for (i = 0; i < MMU_RO_DEVICE_MAP_SIZE/MMU_SECTION_SIZE; i++)
    {
        ret = FMmuMap(va + i*(MMU_SECTION_SIZE),pa + i*(MMU_SECTION_SIZE),MMU_SECTION_SIZE,MMU_RO_DEVICE_ATTRS) ;
        if(ret)
        {
            printf("va: %p ,pa: %p memmap failed \n",(void *)(va + i*(MMU_SECTION_SIZE)),(void *)(pa + i*(MMU_SECTION_SIZE)));
            printf("FMemMap failed, ret = %d\n",ret);
            break;
        }
    }
    ret_acc += ret ;

    /* Aliasing region mapping */
    pa = MMU_ALIASING_PA_RW_NORMAL_MAP_BASE_ADDR;
    va = MMU_ALIASING_VA_RW_NORMAL_MAP_BASE_ADDR;

    for (i = 0; i < MMU_ALIASING_RW_NORMAL_MAP_SIZE / MMU_SECTION_SIZE; i++)
    {
        ret = FMmuMap(va + i * (MMU_SECTION_SIZE), pa + i * (MMU_SECTION_SIZE), MMU_SECTION_SIZE, MMU_ALIASING_RW_NORMAL_ATTRS);
        if (ret)
        {
            printf("va: %p ,pa: %p memmap failed \n", (void *)(va + i * (MMU_SECTION_SIZE)), (void *)(pa + i * (MMU_SECTION_SIZE)));
            printf("FMemMap failed, ret = %d\n", ret);
            break;
        }
    }
    ret_acc += ret ;

    pa = MMU_ALIASING_PA_RO_DEVICE_MAP_BASE_ADDR;
    va = MMU_ALIASING_VA_RO_DEVICE_MAP_BASE_ADDR;

    for (i = 0; i < MMU_ALIASING_RO_DEVICE_MAP_SIZE / MMU_SECTION_SIZE; i++)
    {
        ret = FMmuMap(va + i * (MMU_SECTION_SIZE), pa + i * (MMU_SECTION_SIZE), MMU_SECTION_SIZE, MMU_ALIASING_RO_DEVICE_ATTRS);
        if (ret)
        {
            printf("va: %p ,pa: %p memmap failed \n", (void *)(va + i * (MMU_SECTION_SIZE)), (void *)(pa + i * (MMU_SECTION_SIZE)));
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
        ret = FMmuMap(va + i * (MMU_SECTION_SIZE), pa + i * (MMU_SECTION_SIZE), MMU_SECTION_SIZE, MMU_64_RW_NORMAL_ATTRS);
        if (ret)
        {
            printf("va: %p ,pa: %p memmap failed \n", (void *)(va + i * (MMU_SECTION_SIZE)), (void *)(pa + i * (MMU_SECTION_SIZE)));
            printf("FMemMap failed, ret = %d\n", ret);
            break;
        }
    }
    ret_acc += ret ;

    pa = MMU_64_PA_RO_DEVICE_MAP_BASE_ADDR;
    va = MMU_64_VA_RO_DEVICE_MAP_BASE_ADDR;

    for (i = 0; i < MMU_64_RO_DEVICE_MAP_SIZE / MMU_SECTION_SIZE; i++)
    {
        ret = FMmuMap(va + i * (MMU_SECTION_SIZE), pa + i * (MMU_SECTION_SIZE), MMU_SECTION_SIZE, MMU_64_RO_DEVICE_ATTRS);
        if (ret)
        {
            printf("va: %p ,pa: %p memmap failed \n", (void *)(va + i * (MMU_SECTION_SIZE)), (void *)(pa + i * (MMU_SECTION_SIZE)));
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
        ret = FMmuMap(va + i * (MMU_SECTION_SIZE), pa + i * (MMU_SECTION_SIZE), MMU_SECTION_SIZE, MMU_64_ALIASING_RW_NORMAL_ATTRS);
        if (ret)
        {
            printf("va: %p ,pa: %p memmap failed \n", (void *)(va + i * (MMU_SECTION_SIZE)), (void *)(pa + i * (MMU_SECTION_SIZE)));
            printf("FMemMap failed, ret = %d\n", ret);
            break;
        }
    }
    ret_acc += ret ;

    pa = MMU_64_ALIASING_PA_RO_DEVICE_MAP_BASE_ADDR;
    va = MMU_64_ALIASING_VA_RO_DEVICE_MAP_BASE_ADDR;

    for (i = 0; i < MMU_64_ALIASING_RO_DEVICE_MAP_SIZE / MMU_SECTION_SIZE; i++)
    {
        ret = FMmuMap(va + i * (MMU_SECTION_SIZE), pa + i * (MMU_SECTION_SIZE), MMU_SECTION_SIZE, MMU_64_ALIASING_RO_DEVICE_ATTRS);
        if (ret)
        {
            printf("va: %p ,pa: %p memmap failed \n", (void *)(va + i * (MMU_SECTION_SIZE)), (void *)(pa + i * (MMU_SECTION_SIZE)));
            printf("FMemMap failed, ret = %d\n", ret);
            break;
        }
    }
    ret_acc += ret ;

#endif

    FMmuMapRetopology() ;

    u32 match_found ,temp_found;
    pa = MMU_PA_RW_NORMAL_MAP_BASE_ADDR;
    for (i = 0; i < MMU_RW_NORMAL_MAP_SIZE / MMU_SECTION_SIZE; i++) 
    {
        region_num = FMmuGetMappingsByPA(pa + i * (MMU_SECTION_SIZE), &region[0], MMU_REGION_MAX_NUM);
        if (region_num > 0) 
        {
                uintptr expected_va[] = {
                    MMU_VA_RW_NORMAL_MAP_BASE_ADDR,
                    MMU_VA_RO_DEVICE_MAP_BASE_ADDR,
                    MMU_ALIASING_VA_RW_NORMAL_MAP_BASE_ADDR,
                    MMU_ALIASING_VA_RO_DEVICE_MAP_BASE_ADDR
                };

                uint32_t expected_attrs[] = {
                    MMU_RW_NORMAL_ATTRS,
                    MMU_RO_DEVICE_ATTRS,
                    MMU_ALIASING_RW_NORMAL_ATTRS,
                    MMU_ALIASING_RO_DEVICE_ATTRS
                };
                
                match_found = 0 ;
                for (j = 0; j < region_num; j++) 
                {
                    temp_found = match_found ;
                    for (size_t k = 0; k < sizeof(expected_va) / sizeof(expected_va[0]); k++) 
                    {
                        
                        if ((region[j].base_pa == pa + i * (MMU_SECTION_SIZE)) &&
                            (region[j].base_va == expected_va[k] + i * (MMU_SECTION_SIZE)) &&
                            (region[j].size == MMU_SECTION_SIZE) &&
                            (region[j].attrs == expected_attrs[k])) 
                        {
                            if((1 << k) & match_found)
                            {
                                printf("region is already mapped \n") ;
                            }
                            else
                            {
                                match_found |= (1 << k) ;
                            }
                        }
                    }

                    if(temp_found == match_found )
                    {
                        printf("not found match \n") ;
                        region_num = 0 ;
                        break;
                    }
                }
                
                if (match_found != GENMASK((sizeof(expected_va) / sizeof(expected_va[0])) - 1, 0)) 
                {
                    printf("Small page mapping test failed \n") ;
                    printf("Want match_found: is %x\n", region_num) ;
                    printf("region_num: is 0x%x\n", match_found) ;
                    region_num = 0 ;
                    break;
                }
        }
    }

    ret_acc += region_num ? 0 : 1   ;

#ifdef __aarch64__
   
    pa = MMU_64_PA_RW_NORMAL_MAP_BASE_ADDR;
    for (i = 0; i < MMU_RW_NORMAL_MAP_SIZE / MMU_SECTION_SIZE; i++) 
    {
        region_num = FMmuGetMappingsByPA(pa + i * (MMU_SECTION_SIZE), &region[0], MMU_REGION_MAX_NUM);
        if (region_num > 0) 
        {
                uintptr expected_va[] = {
                    MMU_64_VA_RW_NORMAL_MAP_BASE_ADDR,
                    MMU_64_ALIASING_VA_RW_NORMAL_MAP_BASE_ADDR
                };

                uint32_t expected_attrs[] = {
                    MMU_64_RW_NORMAL_ATTRS,
                    MMU_64_ALIASING_RW_NORMAL_ATTRS,
                };
                
                match_found = 0 ;
                for (j = 0; j < region_num; j++) 
                {
                    temp_found = match_found ;
                    for (size_t k = 0; k < sizeof(expected_va) / sizeof(expected_va[0]); k++) 
                    {
                        if ((region[j].base_pa == pa + i * (MMU_SECTION_SIZE)) &&
                            (region[j].base_va == expected_va[k] + i * (MMU_SECTION_SIZE)) &&
                            (region[j].size == MMU_SECTION_SIZE) &&
                            (region[j].attrs == expected_attrs[k])) 
                        {
                            if((1 << k) & match_found)
                            {
                                printf("region is already mapped \n") ;
                            }
                            else
                            {
                                match_found |= (1 << k) ;
                            }
                        }
                    }

                    if(temp_found == match_found )
                    {
                        printf("not found match \n") ;
                        region_num = 0 ;
                        break;
                    }
                }
                
                if (match_found != GENMASK((sizeof(expected_va) / sizeof(expected_va[0])) - 1, 0)) 
                {
                    printf("64 page mapping test failed \n") ;
                    printf("Want match_found: is %x\n", region_num) ;
                    printf("region_num: is 0x%x\n", match_found) ;
                    region_num = 0 ;
                    break;
                }
        }
    }
    ret_acc += region_num ? 0 : 1   ;
    
    pa = MMU_64_PA_RO_DEVICE_MAP_BASE_ADDR;
    for (i = 0; i < MMU_RW_NORMAL_MAP_SIZE / MMU_SECTION_SIZE; i++) 
    {
        region_num = FMmuGetMappingsByPA(pa + i * (MMU_SECTION_SIZE), &region[0], MMU_REGION_MAX_NUM);
        if (region_num > 0) 
        {
                uintptr expected_va[] = {
                    MMU_64_VA_RO_DEVICE_MAP_BASE_ADDR,
                    MMU_64_ALIASING_VA_RO_DEVICE_MAP_BASE_ADDR
                };

                uint32_t expected_attrs[] = {
                    MMU_64_RO_DEVICE_ATTRS,
                    MMU_64_ALIASING_RO_DEVICE_ATTRS,
                };
                
                match_found = 0 ;
                for (j = 0; j < region_num; j++) 
                {
                    temp_found = match_found ;
                    for (size_t k = 0; k < sizeof(expected_va) / sizeof(expected_va[0]); k++) 
                    {
                        if ((region[j].base_pa == pa + i * (MMU_SECTION_SIZE)) &&
                            (region[j].base_va == expected_va[k] + i * (MMU_SECTION_SIZE)) &&
                            (region[j].size == MMU_SECTION_SIZE) &&
                            (region[j].attrs == expected_attrs[k])) 
                        {
                            if((1 << k) & match_found)
                            {
                                printf("region is already mapped \n") ;
                            }
                            else
                            {
                                match_found |= (1 << k) ;
                            }
                        }
                    }

                    if(temp_found == match_found )
                    {
                        printf("not found match \n") ;
                        region_num = 0 ;
                        break;
                    }
                }
                
                if (match_found !=  GENMASK((sizeof(expected_va) / sizeof(expected_va[0])) - 1, 0)) 
                {
                    printf("64  other page mapping test failed \n") ;
                    printf("Want match_found: is %x\n", region_num) ;
                    printf("region_num: is 0x%x\n", match_found) ;
                    region_num = 0 ;
                    break;
                }
        }
    }
    ret_acc += region_num ? 0 : 1   ;
    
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
        printf("%s@%d: Section/block for pa get va example [failure].\r\n\r\n", __func__, __LINE__) ;
    }
    else
    {
        printf("%s@%d: Section/block for pa get va example [success].\r\n\r\n", __func__, __LINE__) ;
    }

}


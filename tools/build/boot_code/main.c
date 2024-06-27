/*
 * @Copyright : (C) 2022 Phytium Information Technology, Inc. 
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
 * @FilePath: main.c
 * @Date: 2023-05-16 13:50:02
 * @LastEditTime: 2023-05-16 13:50:02
 * @Description:  This file is for 
 * 
 * @Modify History: 
 *  Ver   Who  Date   Changes
 * ----- ------  -------- --------------------------------------
 */


#include <string.h>
#include <stdio.h>
#include "./sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif
#include "felf.h"
#include "fparameters.h"
#include "fcpu_info.h"
#include "fimage_info.h"
#include "fpsci.h"
#include "fl3cache.h"
#include "fsleep.h"
#include "fmmu.h"

#define IMAGE_DELAY_MAX 1000000000

extern  void * amp_img_start ;
extern  void * amp_img_end ;


typedef struct 
{
    void * image_start_address ;
    FImageInfo image_info ;
} amp_pack_img;

static amp_pack_img multcore_img[FCORE_NUM] = {0};



static void * CheckElfStartAddress(void * address)
{
    if(ElfIsImageValid((unsigned long)address))
    {
        return address;
    }
    return NULL;
}

static FError LoadCpu(void)
{
    void * temp_address = &amp_img_start;
    printf("amp_img_start is 0x%x \r\n",&amp_img_start);
    printf("amp_img_end is 0x%x \r\n",&amp_img_end);
    FImageInfo image_info ;
    u32 cpu_core_mask = 0 ;
    u32 cpu_id;
    FError ret ;
    
    /* 暂时开启所有的DDR 映射 */
    FMmuMap((uintptr)CONFIG_F32BIT_MEMORY_ADDRESS,(uintptr)CONFIG_F32BIT_MEMORY_ADDRESS,CONFIG_F32BIT_MEMORY_LENGTH,MT_NORMAL | MT_P_RWX_U_NA | MT_NS) ;

    #ifdef __aarch64__ 
    FMmuMap((uintptr)CONFIG_F64BIT_MEMORY_ADDRESS,(uintptr)CONFIG_F64BIT_MEMORY_ADDRESS,CONFIG_F64BIT_MEMORY_LENGTH,MT_NORMAL | MT_P_RWX_U_NA | MT_NS) ;
    
    #endif

    while (temp_address < (void *)&amp_img_end)
    {
        void * boot_elf_address = CheckElfStartAddress((void *)temp_address);
        if(boot_elf_address != NULL)
        {
            printf("Found ELF image at address 0x%x \r\n",boot_elf_address);
            u32 length = sizeof(FImageInfo);
            memset(&image_info,0,sizeof(image_info));
            ret = ElfGetSection((unsigned long)boot_elf_address, ".image_info", (u8 *)&image_info, &length);
            if(!ret)
            {
                printf("image_info.process_core is %d, cpu_core_mask is %d \r\n",image_info.process_core,cpu_core_mask);
                if(image_info.process_core == 10000)
                {
                    printf("AMP image: process_core is 10000, skip this image. \r\n");
                }
                else if(image_info.process_core >= FCORE_NUM)
                {
                    printf("Error: process_core is over max core number %d \r\n",image_info.process_core);
                    return -5;
                }
                else if(cpu_core_mask & (1 << image_info.process_core))
                {
                    printf("Error: Multiple programs for a single core \r\n");
                    return -4;
                }
                else
                {
                    cpu_core_mask |= (1 << image_info.process_core);
                    multcore_img[image_info.process_core].image_start_address = (void *)ElfLoadElfImagePhdr((unsigned long)boot_elf_address);
                }
            }
        }
        temp_address++;
    }

    if(cpu_core_mask == 0 || __builtin_popcount(cpu_core_mask) > FCORE_NUM)
    {
        printf("Error: No valid ELF image found or the number of found images exceeds the limit of FCORE_NUM \r\n");
        return (cpu_core_mask == 0) ? -1 : -2;
    }

    ret = GetCpuId(&cpu_id);
    if(ret != ERR_SUCCESS )
    {
        printf("Error: Failed to get CPU ID \r\n");
        return -3;
    }
    for (int i = 0; i< FCORE_NUM; i++)
    {
        if(((1<<i) & cpu_core_mask) && (i != cpu_id))
        {
            FPsciCpuMaskOn(1 << i, (uintptr)multcore_img[i].image_start_address);
            printf("Start core %d, address 0x%x \r\n",i,multcore_img[i].image_start_address);
        }
    }
    printf("CPU ID: %d \r\n",cpu_id);
    if(cpu_core_mask & (1<<cpu_id))
    {
        printf("start to run the program \r\n") ;
        void (*boot_code)(void) = multcore_img[cpu_id].image_start_address;
        boot_code();
    }
    printf("LoadCpu is end,FPsciCpuOff() \r\n");
    /* 如果当前核心不需要启动，则关闭当前的boot core */
    FPsciCpuOff();
} 



int main(void)
{
    int ret;
    printf("LoadCpu is start \r\n");
    LoadCpu();
    /* In normal operation, it would never run here */
    return 0;
}


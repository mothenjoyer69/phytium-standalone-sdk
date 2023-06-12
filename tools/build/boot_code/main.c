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
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif
#ifndef CONFIG_USE_LETTER_SHELL
    #error "Please include letter shell first!!!"
#endif
#include "shell_port.h"
#include "felf.h"
#include "fparameters.h"
#include "fcpu_info.h"

extern  unsigned long img_start ;
extern  unsigned long img_end ;


typedef struct 
{
    unsigned long image_start_address ;
} amp_pack_img;

static amp_pack_img multcore_img[FCORE_NUM] = {0};



static unsigned long CheckElfStartAddress(unsigned long address)
{
    if(ElfIsImageValid(address))
    {
        return address;
    }
    return NULL;
}

static FError LoadCpu(void)
{
    unsigned long temp_address = &img_start;
    unsigned long boot_elf_address = NULL;
    unsigned long cpu_raise_address = NULL;
    int current_idx = 0;
    int i;
    FError ret;
    u32 cpu_id;
    printf("&img_start is %p \r\n",&img_start) ;
    while (temp_address < (unsigned long)&img_end)
    {
        boot_elf_address = CheckElfStartAddress((void *)temp_address);
        if(boot_elf_address != NULL  && (current_idx < FCORE_NUM))
        {
            printf("Vaild elf in %p \r\n",boot_elf_address);
            cpu_raise_address = ElfLoadElfImagePhdr(boot_elf_address);
            printf("cpu_raise_address is ready %p \r\n",cpu_raise_address);
            if(cpu_raise_address)
            {
                printf("cpu_raise_address is ready %p\r\n",cpu_raise_address);
                printf("current_idx is %d \r\n", current_idx);
                multcore_img[current_idx].image_start_address = cpu_raise_address;
                current_idx++;
            }
        }
        temp_address++;
    }
    
    if(current_idx == 0)
    {
        return -1;
    }

    if(current_idx >= FCORE_NUM)
    {
        return -2;
    }

    ret = GetCpuId(&cpu_id);
    if(ret != ERR_SUCCESS )
    {
        return -3;
    }

    for (i = 0; i< current_idx; i++)
    {
        if(i != cpu_id)
        {
            printf("image_start_address is %p \r\n",multcore_img[i].image_start_address);
            PsciCpuOn(1 << i, (intptr)multcore_img[i].image_start_address);
        }
    }

    if(i > cpu_id)
    {
        void (*boot_code)(void) = multcore_img[cpu_id].image_start_address;
        boot_code();
    }

    
    PsciCpuOff() ;
}

int main()
{
    printf("LoadCpu is start \r\n");
    LoadCpu();
    // LSUserShellLoop();

    return 0;
}




void CheckAmpImag_S(void)
{
    unsigned long temp_address = &img_start;
    unsigned long boot_elf_address = NULL;
    unsigned long cpu_raise_address = NULL;

    printf("img_start is %p \r\n",&img_start);
    printf("img_end is %p \r\n",&img_end);


    while (temp_address < &img_end)
    {
        boot_elf_address = CheckElfStartAddress(temp_address);
        if(boot_elf_address != NULL)
        {
            printf("Vaild elf in %p \r\n",boot_elf_address);
            cpu_raise_address = ElfLoadElfImageShdr(boot_elf_address);
            PsciCpuOn(1 << 0, (intptr)cpu_raise_address);
        }
        temp_address++;
    }
}

SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), img_test_s, CheckAmpImag_S, check amp image);


void CheckAmpImag_P(void)
{
    unsigned long temp_address = &img_start;
    unsigned long boot_elf_address = NULL;
    unsigned long cpu_raise_address = NULL;

    printf("img_start is %p \r\n",&img_start);
    printf("img_end is %p \r\n",&img_end);


    while (temp_address < &img_end)
    {
        boot_elf_address = CheckElfStartAddress(temp_address);
        if(boot_elf_address != NULL)
        {
            printf("Vaild elf in %p \r\n",boot_elf_address);
            cpu_raise_address = ElfLoadElfImagePhdr(boot_elf_address);
            PsciCpuOn(1 << 0, (intptr)cpu_raise_address);
        }
        temp_address++;
    }
}

SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), img_test_p, CheckAmpImag_P, check amp image);

/*
 * Copyright : (C) 2023 Phytium Information Technology, Inc.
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
 * FilePath: fpciec_ep_example.c
 * Created Date: 2023-08-04 08:45:17
 * Last Modified: 2023-08-08 09:00:14
 * Description:  This file is for pcie ep test
 * 
 * Modify History:
 *  Ver      Who        Date               Changes
 * -----  ----------  --------  ---------------------------------
 *   1.0     huanghe    2023/08/07    first release
 */


#include "pcie_ep_rc_example.h"
#include "fpciec.h"
#include "fpcie_ecam.h"
#include "fparameters.h"
#include "fpciec_hw.h"
#include "fcache.h"
#include <string.h>
#include "fsleep.h"
#include "finterrupt.h"



static FPcieC instance ;
static FPcieEcam pcie_ecam_obj;
FPcieCEpPioMemRange mem_range = 
{
        .pref_start = AARCH64_OUTBOUND_RANGE_START,
        .pref_end = AARCH64_OUTBOUND_RANGE_END,
        .mem_start = OUTBOUND_RANGE_START,
        .mem_end = OUTBOUND_RANGE_END,
} ;

u8 data_buffer[DATA_BUFFER_SIZE] = {0} ;


FPcieCEpHeader header = {
    .vendor_id = VENDOR_ID,
    .device_id = DEVICE_ID,
    .subclass_code = SUB_CLASS,
    .baseclass_code = BASE_CLASS
};


FPcieCEpBar bar0 = {
    .bar_no = FPCIE_BAR_0,
    .flags = FPCIEC_EP_MEM_32_TYPE,
    .size = BAR0_SIZE,
    .phys_addr = (uintptr_t)BAR0_ADDR,
    .virt_addr = (uintptr_t)BAR0_ADDR
};

#if defined(FAARCH64_USE)
FPcieCEpBar bar4 = {
    .bar_no = FPCIE_BAR_4,
    .flags = FPCIEC_EP_MEM_64_TYPE,
    .size = BAR4_SIZE,
    .phys_addr = (uintptr_t)BAR4_ADDR,
    .virt_addr = (uintptr_t)BAR4_ADDR
};
#else
FPcieCEpBar bar4 = {
    .bar_no = FPCIE_BAR_4,
    .flags = FPCIEC_EP_MEM_32_TYPE,
    .size = BAR4_SIZE,
    .phys_addr = (uintptr_t)BAR4_ADDR,
    .virt_addr = (uintptr_t)BAR4_ADDR
};
#endif
static u32 misc_irq_bit = 0 ;

static void FPcieMiscIrqTest(u32 misc_type,void *args)
{
    (void)args ;
    misc_irq_bit |= (1<<misc_type) ;
    FPcieCMiscIrqConfig(&instance,PCIE_DMA_ENGINE_INDEX,FALSE) ;
}

void FPcieCEpinit(void) 
{
    FPcieCConfig *config_p = FPcieCLookupConfig(PCIEC_EP_INDEX); 
    u32 cpu_id = 0;
    FPcieCCfgInitialize(&instance, config_p);

    FPcieCEpPioInit(&instance,&mem_range) ;
    
    FPcieCWriteEpHeader(&instance, FUN_NUM, &header);

    FPcieCSetEpBar(&instance, 0, &bar0);
    FPcieCSetEpBar(&instance, 0, &bar4);
    
    FPcieCMapEpAddr(&instance, 0, MAP_EP_ADDR, MAP_RC_ADDR, MAP_SIZE);
    
    misc_irq_bit = 0 ;
    FPcieCMiscIrqInit(&instance) ;
    FPcieCMiscIrqRegister(&instance,FPcieMiscIrqTest,NULL) ;

    /* gic  */
    GetCpuId(&cpu_id);
    printf("cpu_id is %d \r\n",cpu_id) ;
    InterruptSetTargetCpus(instance.config.misc_irq_num, cpu_id);
    InterruptSetPriority(instance.config.misc_irq_num, 0);
    InterruptInstall(instance.config.misc_irq_num, FPcieCMiscIrq, &instance, NULL); /* register intr callback */
    InterruptUmask(instance.config.misc_irq_num); /* enable ddma0 irq */
    
    
    memset((u8 *)BAR0_ADDR,0,BAR0_SIZE) ;
    memset((u8 *)BAR4_ADDR,0,BAR4_SIZE) ;

    u8 * test_info_bar_mem = (u8 *)(BAR0_ADDR + FPCIE_TEST_EP_FUN1_OFFSET);
    test_info_bar_mem[0] = FPCIE_TEST_STATE_SYNC ;
    
}



/* pio bar 4 write test */


static int FPcieEpTest1(void)
{
    u32 check_flg = 0;
    u8 * ep4_bar_mem = (u8 *)BAR4_ADDR; 
    u8 * test_info_bar_mem = (u8 *)(BAR0_ADDR + FPCIE_TEST_EP_FUN1_OFFSET);

    while (test_info_bar_mem[0] !=  FPCIE_TEST_STATE_PROCESS)
    {
    }

    for (size_t i = 0; i < sizeof(data_buffer); i++)
    {
        if(ep4_bar_mem[i] != i )
        {
            check_flg ++ ;
        }
    }

    if(check_flg != 0)
    {
        printf("Test 1 is filed ,error cnt is %d  \r\n",check_flg) ;
    }
    else
    {
        printf("Test 1 is ok \r\n") ;
    }
    memset(ep4_bar_mem,0,sizeof(data_buffer)) ;
    /* set state to FPCIE_TEST_STATE_PROCESS */
    test_info_bar_mem[0] =  FPCIE_TEST_STATE_END;
    
   return 0 ;
}

/* pio bar 4 read test */


static int FPcieEpTest2(void)
{
    
    u8 * ep4_bar_mem = (u8 *)BAR4_ADDR; 
    u8 * test_info_bar_mem = (u8 *)(BAR0_ADDR + FPCIE_TEST_EP_FUN2_OFFSET);

    memset(ep4_bar_mem,0,sizeof(data_buffer)) ;    

    for (size_t i = 0; i < sizeof(data_buffer); i++)
    {
        ep4_bar_mem[i] = i ;
    }

    test_info_bar_mem[0] =  FPCIE_TEST_STATE_PROCESS ;
    while (test_info_bar_mem[0] == FPCIE_TEST_STATE_PROCESS)
    {
        
    }
    
   return 0 ;
}

/* map ep write test */


static int FPcieEpTest3(void)
{
    u32 check_flg = 0;
    u8 *ep_map_mem32 = (u8 *)MAP_EP_ADDR ;
    u8 * test_info_bar_mem = (u8 *)(BAR0_ADDR + FPCIE_TEST_EP_FUN3_OFFSET);

    memset(ep_map_mem32,0,sizeof(data_buffer)) ;    
    for (size_t i = 0; i < sizeof(data_buffer); i++)
    {
        ep_map_mem32[i] = i ;
    }
    
    /* set state to FPCIE_TEST_STATE_PROCESS */
    test_info_bar_mem[0] =  FPCIE_TEST_STATE_PROCESS;

    while (test_info_bar_mem[0] == FPCIE_TEST_STATE_PROCESS)
    {
    }

   return 0 ;
}


/* map ep write test */


static int FPcieEpTest4(void)
{
    u32 check_flg = 0;
    u8 *ep_map_mem32 = (u8 *)MAP_EP_ADDR ;
    u8 * test_info_bar_mem = (u8 *)(BAR0_ADDR + FPCIE_TEST_EP_FUN4_OFFSET);

    while (test_info_bar_mem[0] != FPCIE_TEST_STATE_PROCESS)
    {
    }

    for (size_t i = 0; i < sizeof(data_buffer); i++)
    {    
        if(ep_map_mem32[i] != i )
        {
            check_flg ++ ;
        }
    }

    if(check_flg != 0)
    {
        printf("Test 4 is filed \r\n") ;
    }
    else
    {
        printf("Test 4 is ok \r\n") ;
    }

    memset(ep_map_mem32,0,sizeof(data_buffer)) ;

    test_info_bar_mem[0] = FPCIE_TEST_STATE_END ;
    
   return 0 ;
}

/* ep map dma write */

static int FPcieEpTest5(void)
{
    u32 check_flg = 0;
    u8 * ep4_bar_mem = (u8 *)MAP_RC_ADDR; 
    u8 * test_info_bar_mem = (u8 *)(BAR0_ADDR + FPCIE_TEST_EP_FUN5_OFFSET);

    memset(data_buffer,0,sizeof(data_buffer)) ;

    for (size_t i = 0; i < sizeof(data_buffer); i++)
    {
        data_buffer[i] = i ;
    }

    /* dma trans */
    FPcieCDmaDirectConfig(&instance,PCIE_DMA_ENGINE_INDEX,(uintptr_t)data_buffer,(uintptr_t)ep4_bar_mem,sizeof(data_buffer),FPCIEC_DMA_TYPE_WRITE) ;

    FPcieCDmaStart(&instance,PCIE_DMA_ENGINE_INDEX) ;
    
    while (FPcieCDmaStatusGet(&instance,PCIE_DMA_ENGINE_INDEX) == 0)
    {
    }
    fsleep_microsec(10) ;
    test_info_bar_mem[0] = FPCIE_TEST_STATE_PROCESS ;
    while (test_info_bar_mem[0] == FPCIE_TEST_STATE_PROCESS)
    {
    }

}


/* ep map dma read */


static int FPcieEpTest6(void)
{
    u32 check_flg = 0;
    u8 * ep4_bar_mem = (u8 *)MAP_RC_ADDR; 
    u8 * test_info_bar_mem = (u8 *)(BAR0_ADDR + FPCIE_TEST_EP_FUN6_OFFSET);


    while (test_info_bar_mem[0] != FPCIE_TEST_STATE_PROCESS)
    {
    }

    memset(data_buffer,0,sizeof(data_buffer)) ;
    
    /* dma trans */
    FPcieCDmaDirectConfig(&instance,PCIE_DMA_ENGINE_INDEX,(uintptr_t)ep4_bar_mem,(uintptr_t)data_buffer,sizeof(data_buffer),FPCIEC_DMA_TYPE_READ) ;

    FPcieCDmaStart(&instance,PCIE_DMA_ENGINE_INDEX) ;

    while (FPcieCDmaStatusGet(&instance,PCIE_DMA_ENGINE_INDEX) == 0)
    {
    }
    fsleep_microsec(10) ;
    for (size_t i = 0; i < sizeof(data_buffer); i++)
    {    
        if(data_buffer[i] != i )
        {
            check_flg ++ ;
        }
    }
    
    if(check_flg != 0)
    {
        printf("Test 6 is filed ,check_flg is %d \r\n",check_flg) ;
    }
    else
    {
        printf("Test 6 is ok \r\n") ;
    }

    memset(ep4_bar_mem,0,sizeof(ep4_bar_mem)) ;

    test_info_bar_mem[0] = FPCIE_TEST_STATE_END ;

}

/* rc bar4 dma write */


static int FPcieEpTest7(void)
{
    u32 check_flg = 0;
    u8 * ep4_bar_mem = (u8 *)BAR4_ADDR; 
    u8 * test_info_bar_mem = (u8 *)(BAR0_ADDR + FPCIE_TEST_EP_FUN7_OFFSET);

    while (test_info_bar_mem[0] !=  FPCIE_TEST_STATE_PROCESS)
    {
    }
    
    for (size_t i = 0; i < sizeof(data_buffer); i++)
    {
        
        if(ep4_bar_mem[i] != i )
        {
            check_flg ++ ;
        }
    }

    if(check_flg != 0)
    {
        printf("Test 7 is filed \r\n") ;
    }
    else
    {
        printf("Test 7 is ok \r\n") ;
    }
    
    /* set state to FPCIE_TEST_STATE_PROCESS */
    test_info_bar_mem[0] =  FPCIE_TEST_STATE_END;
    
   return 0 ;
}

/* rc bar4 dma read */

static int FPcieEpTest8(void)
{
    
    u8 * ep4_bar_mem = (u8 *)BAR4_ADDR; 
    u8 * test_info_bar_mem = (u8 *)(BAR0_ADDR + FPCIE_TEST_EP_FUN8_OFFSET);

    memset(ep4_bar_mem,0,sizeof(data_buffer)) ;    
    for (size_t i = 0; i < sizeof(data_buffer); i++)
    {
        ep4_bar_mem[i] = i ;
    }
    
    test_info_bar_mem[0] =  FPCIE_TEST_STATE_PROCESS ;
    while (test_info_bar_mem[0] == FPCIE_TEST_STATE_PROCESS)
    {
        
    }
    
   return 0 ;
}



static int FPcieEpTest9(void)
{
    u32 check_flg = 0;
    u8 * ep4_bar_mem = (u8 *)BAR4_ADDR; 
    u8 * test_info_bar_mem = (u8 *)(BAR0_ADDR + FPCIE_TEST_EP_FUN9_OFFSET);

    while (test_info_bar_mem[0] !=  FPCIE_TEST_STATE_PROCESS)
    {
        
    }
    
    for (size_t i = 0; i < sizeof(data_buffer); i++)
    {
        
        if(ep4_bar_mem[i] != i )
        {
            check_flg ++ ;
        }
    }

    if(check_flg != 0)
    {
        printf("Test 9 is filed \r\n") ;
    }
    else
    {
        printf("Test 9 is ok \r\n") ;
    }
    
    /* set state to FPCIE_TEST_STATE_PROCESS */
    test_info_bar_mem[0] =  FPCIE_TEST_STATE_END;
    
   return 0 ;
}


static int FPcieEpTest10(void)
{
    
    u8 * ep4_bar_mem = (u8 *)BAR4_ADDR; 
    u8 * test_info_bar_mem = (u8 *)(BAR0_ADDR + FPCIE_TEST_EP_FUN10_OFFSET);

    memset(ep4_bar_mem,0,sizeof(data_buffer)) ;    
    for (size_t i = 0; i < sizeof(data_buffer); i++)
    {
        ep4_bar_mem[i] = i ;
    }
    
    test_info_bar_mem[0] =  FPCIE_TEST_STATE_PROCESS ;
    while (test_info_bar_mem[0] == FPCIE_TEST_STATE_PROCESS)
    {
        
    }
    
   return 0 ;
}


/* ep map dma write */

static int FPcieEpTest11(void)
{
    u32 check_flg = 0;
    u8 * ep4_bar_mem = (u8 *)MAP_RC_ADDR; 
    u8 * test_info_bar_mem = (u8 *)(BAR0_ADDR + FPCIE_TEST_EP_FUN11_OFFSET);
    u32 timeout = 0 ;
    
    memset(data_buffer,0,sizeof(data_buffer)) ;

    for (size_t i = 0; i < sizeof(data_buffer); i++)
    {
        data_buffer[i] = i ;
    }

    /* dma trans */
    FPcieCDmaDirectConfig(&instance,PCIE_DMA_ENGINE_INDEX,(uintptr_t)data_buffer,(uintptr_t)ep4_bar_mem,sizeof(data_buffer),FPCIEC_DMA_TYPE_WRITE) ;
    FPcieCMiscIrqConfig(&instance,PCIE_DMA_ENGINE_INDEX,TRUE) ;
    FPcieCDmaStart(&instance,PCIE_DMA_ENGINE_INDEX) ;

    while((misc_irq_bit & (1<<PCIE_DMA_ENGINE_INDEX)) == 0)
    {
        timeout ++ ;
        if(timeout >= 0xfffffff)
        {
            printf("irq timeout \r\n") ;
            break;
        }
    }
    
    misc_irq_bit = 0 ;
    test_info_bar_mem[0] = FPCIE_TEST_STATE_PROCESS ;
    while (test_info_bar_mem[0] == FPCIE_TEST_STATE_PROCESS)
    {
    }

}


/* ep map dma read */


static int FPcieEpTest12(void)
{
    u32 check_flg = 0;
    u8 * ep4_bar_mem = (u8 *)MAP_RC_ADDR; 
    u8 * test_info_bar_mem = (u8 *)(BAR0_ADDR + FPCIE_TEST_EP_FUN12_OFFSET);
    u32 timeout = 0 ;

    while (test_info_bar_mem[0] != FPCIE_TEST_STATE_PROCESS)
    {
    }

    memset(data_buffer,0,sizeof(data_buffer)) ;
    
    /* dma trans */
    FPcieCDmaDirectConfig(&instance,PCIE_DMA_ENGINE_INDEX,(uintptr_t)ep4_bar_mem,(uintptr_t)data_buffer,sizeof(data_buffer),FPCIEC_DMA_TYPE_READ) ;
    FPcieCMiscIrqConfig(&instance,PCIE_DMA_ENGINE_INDEX,TRUE) ;
    FPcieCDmaStart(&instance,PCIE_DMA_ENGINE_INDEX) ;

    while((misc_irq_bit & (1<<PCIE_DMA_ENGINE_INDEX)) == 0)
    {
        timeout ++ ;
        if(timeout >= 0xfffffff)
        {
            printf("irq timeout \r\n") ;
            break;
        }
    }
    
    misc_irq_bit = 0 ;

    for (size_t i = 0; i < sizeof(data_buffer); i++)
    {    
        if(data_buffer[i] != i )
        {
            check_flg ++ ;
        }
    }
    
    if(check_flg != 0)
    {
        printf("Test 12 is filed ,check_flg is %d \r\n",check_flg) ;
    }
    else
    {
        printf("Test 12 is ok \r\n") ;
    }

    memset(ep4_bar_mem,0,sizeof(ep4_bar_mem)) ;

    test_info_bar_mem[0] = FPCIE_TEST_STATE_END ;

}





void FPcieEpExample(void)
{
    FPcieCEpinit() ;
    FPcieEpTest1() ;
    FPcieEpTest2() ;
    FPcieEpTest3() ;
    FPcieEpTest4() ;
    FPcieEpTest5() ;
    FPcieEpTest6() ;
    FPcieEpTest7() ;
    FPcieEpTest8() ;
    FPcieEpTest9() ;
    FPcieEpTest10() ;
    FPcieEpTest11() ;
    FPcieEpTest12() ;
} 
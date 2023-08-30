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
 * Created Date: 2023-08-04 08:35:46
 * Last Modified: 2023-08-08 08:58:33
 * Description:  This file is for pcie rc test
 * 
 * Modify History:
 *  Ver      Who        Date               Changes
 * -----  ----------  --------  ---------------------------------
 * 1.0     huanghe    2023/08/07    first release
 */


#include "pcie_ep_rc_example.h"
#include "fpciec.h"
#include "fpcie_ecam_common.h"
#include "fpcie_ecam.h"

#include "fpciec_hw.h"
#include "string.h"
#include "fsleep.h"
#include "finterrupt.h"

static FPcieC instance ;
static FPcieEcam pcie_ecam_obj;
uintptr_t rc_bar0_addr ;
uintptr_t rc_bar4_addr ;
static u32 misc_irq_bit = 0 ;

static u8 data_buffer[DATA_BUFFER_SIZE] = {0} ;

static void FPcieMiscIrqTest(u32 misc_type,void *args)
{
    (void)args ;
    misc_irq_bit |= (1<<misc_type) ;
    FPcieCMiscIrqConfig(&instance,PCIE_DMA_ENGINE_INDEX,FALSE) ;
}

int FPcieRcInit(void)
{
    u32 host = 0;
    u8 bus;
    u8 device;
    u8 function;
    u32 config_data ;
    u16 vid, did;
    u8 init_flg = 0 ;
    u32 cpu_id = 0;
    u8 * test_info_bar_mem ;
    
    do{
        FPcieEcamCfgInitialize(&pcie_ecam_obj, FPcieEcamLookupConfig(PCIE_ECAM_INSTANCE_ID),NULL); 
        FPcieEcamEnumerateBus(&pcie_ecam_obj, 0); /* scan bus0 and print BDF information of found devices */
        for (host = 0; host < pcie_ecam_obj.scans_bdf_count; host++)
        {

            bus = pcie_ecam_obj.scans_bdf[host].bus ;
            device = pcie_ecam_obj.scans_bdf[host].device ;
            function = pcie_ecam_obj.scans_bdf[host].function ;
            FPcieEcamReadConfigSpace(&pcie_ecam_obj,bus,device,function,FPCIE_CCR_ID_REG,&config_data) ;
            
            vid = FPCIE_CCR_VENDOR_ID_MASK(config_data);
			did = FPCIE_CCR_DEVICE_ID_MASK(config_data);

            if(vid == VENDOR_ID && did == DEVICE_ID)
            {
                init_flg = 1 ;
                FPcieEcamReadConfigSpace(&pcie_ecam_obj,bus,device,function,FPCIE_CCR_BAR_ADDR0_REGS,&config_data) ;
                config_data &= ~0xfff ;
                rc_bar0_addr =  config_data;

#if defined(FAARCH64_USE)
                FPcieEcamReadConfigSpace(&pcie_ecam_obj,bus,device,function,FPCIE_CCR_BAR_ADDR4_REGS,&config_data) ;
                config_data &= ~0xfff ;
                rc_bar4_addr =  config_data;
                FPcieEcamReadConfigSpace(&pcie_ecam_obj,bus,device,function,FPCIE_CCR_BAR_ADDR5_REGS,&config_data) ;
                rc_bar4_addr |= ((u64)config_data<<32) ;

#else
                FPcieEcamReadConfigSpace(&pcie_ecam_obj,bus,device,function,FPCIE_CCR_BAR_ADDR4_REGS,&config_data) ;
                config_data &= ~0xfff ;
                rc_bar4_addr =  config_data;
#endif
                break;
            }
        }

        if(init_flg == 1)
        {
            break;
        }

        fsleep_seconds(2) ;
    } while (1) ;

    if(init_flg)
    {
        /* create fpciiec controler */
        FPcieCConfig *config_p = FPcieCLookupConfig(PCIEC_RC_INSTANCE_ID); // Assuming instance_id is 0
        FPcieCCfgInitialize(&instance, config_p);
        printf("get bar4 is %p \r\n",rc_bar4_addr) ;

        /* irq init  */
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
        test_info_bar_mem = (u8 *)(rc_bar0_addr + FPCIE_TEST_EP_FUN1_OFFSET);

        /* wait for ep sync */
        while (test_info_bar_mem[0] != FPCIE_TEST_STATE_SYNC)
        {
        }
        printf("sync is ok \r\n") ;
    }
    
    return (init_flg)? 0:1  ;
}

/* pio bar 4 write test */

static int FPcieRcTest1(void)
{
    u8 * test_info_bar_mem = (u8 *)(rc_bar0_addr + FPCIE_TEST_EP_FUN1_OFFSET);
    u8 * ep4_bar_mem = (u8 *)rc_bar4_addr; 

    test_info_bar_mem[0] = FPCIE_TEST_STATE_IDLE;
    
    for (size_t i = 0; i < sizeof(data_buffer); i++)
    {
        ep4_bar_mem[i] = i ;
    }
    
    /* set state to FPCIE_TEST_STATE_PROCESS */
    test_info_bar_mem[0] =  FPCIE_TEST_STATE_PROCESS;

    while (test_info_bar_mem[0] == FPCIE_TEST_STATE_PROCESS)
    {
    }
    
   return 0 ;
}



/* pio bar 4 read test */


static int FPcieRcTest2(void)
{
    u32 check_flg = 0;
    u8 * test_info_bar_mem = (u8 * )(rc_bar0_addr + FPCIE_TEST_EP_FUN2_OFFSET);
    u8 * ep4_bar_mem = (u8 *)rc_bar4_addr; 
    while (test_info_bar_mem[0] != FPCIE_TEST_STATE_PROCESS)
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
        printf("Test 2 is filed ,check_flg is %x  \r\n",check_flg) ;
    }
    else
    {
        printf("Test 2 is ok \r\n") ;
    }
    memset(ep4_bar_mem,0,sizeof(ep4_bar_mem)) ;
    test_info_bar_mem[0] = FPCIE_TEST_STATE_END ;
   return 0 ;
}

/* map ep write test */

static int FPcieRcTest3(void)
{
    u32 check_flg = 0;
    u8 * test_info_bar_mem = (u8 *)(rc_bar0_addr + FPCIE_TEST_EP_FUN3_OFFSET);
    u8 * rc_map_mem32 = (u8 *)MAP_RC_ADDR; 
    while (test_info_bar_mem[0] != FPCIE_TEST_STATE_PROCESS)
    {
        
    }

    for (size_t i = 0; i < sizeof(data_buffer); i++)
    {    
        if(rc_map_mem32[i] != i )
        {
            check_flg ++ ;
        }
    }
    
    if(check_flg != 0)
    {
        printf("Test 3 is filed \r\n") ;
    }
    else
    {
        printf("Test 3 is ok \r\n") ;
    }
    memset(rc_map_mem32,0,sizeof(data_buffer)) ;

    test_info_bar_mem[0] = FPCIE_TEST_STATE_END ;
    
   return 0 ;
}



/* map ep write test */

static int FPcieRcTest4(void)
{
    u32 check_flg = 0;
    u8 * test_info_bar_mem = (u8 *)(rc_bar0_addr + FPCIE_TEST_EP_FUN4_OFFSET);
    u8 * rc_map_mem32 = (u8 *)MAP_RC_ADDR; 

    for (size_t i = 0; i < sizeof(data_buffer); i++)
    {   
        rc_map_mem32[i] = i ;
    }


    test_info_bar_mem[0] = FPCIE_TEST_STATE_PROCESS ;
    
    while (test_info_bar_mem[0] == FPCIE_TEST_STATE_PROCESS)
    {
    }

   return 0 ;
}



/* ep map dma write */

static int FPcieRcTest5(void)
{
    u32 check_flg = 0;
    u8 * test_info_bar_mem = (u8 *)(rc_bar0_addr + FPCIE_TEST_EP_FUN5_OFFSET);
    u8 * rc_map_mem32 = (u8 *)MAP_RC_ADDR; 

    while (test_info_bar_mem[0] != FPCIE_TEST_STATE_PROCESS)
    {
    }

    for (size_t i = 0; i < sizeof(data_buffer); i++)
    {    
        if(rc_map_mem32[i] != i )
        {
            check_flg ++ ;
        }
    }

    if(check_flg != 0)
    {
        printf("Test 5 is filed \r\n") ;
    }
    else
    {
        printf("Test 5 is ok \r\n") ;
    }
    
    
    test_info_bar_mem[0] = FPCIE_TEST_STATE_END ;

    return 0 ;
}



/* ep map dma read */

static int FPcieRcTest6(void)
{
    u32 check_flg = 0;
    u8 * test_info_bar_mem = (u8 *)(rc_bar0_addr + FPCIE_TEST_EP_FUN6_OFFSET);
    u8 * rc_map_mem32 = (u8 *)MAP_RC_ADDR; 

    for (size_t i = 0; i < sizeof(data_buffer); i++)
    {
        rc_map_mem32[i] = i ;
    }

    test_info_bar_mem[0] = FPCIE_TEST_STATE_PROCESS ;

    while (test_info_bar_mem[0] == FPCIE_TEST_STATE_PROCESS)
    {
    }
    
    return 0 ;
}


/* rc bar4 dma write */

static int FPcieRcTest7(void)
{
    u8 * test_info_bar_mem = (u8 *)(rc_bar0_addr + FPCIE_TEST_EP_FUN7_OFFSET);
    u8 * ep4_bar_mem = (u8 *)rc_bar4_addr; 

    test_info_bar_mem[0] = FPCIE_TEST_STATE_IDLE;
    
    for (size_t i = 0; i < sizeof(data_buffer); i++)
    {
        data_buffer[i] = i ;
    }
    memset(ep4_bar_mem,0,sizeof(data_buffer)) ;
    /* dma trans */
    FPcieCDmaDirectConfig(&instance,PCIE_DMA_ENGINE_INDEX,(uintptr_t)data_buffer,(uintptr_t)ep4_bar_mem,sizeof(data_buffer),FPCIEC_DMA_TYPE_WRITE) ;
    FPcieCDmaStart(&instance,PCIE_DMA_ENGINE_INDEX) ;

    while (FPcieCDmaStatusGet(&instance,PCIE_DMA_ENGINE_INDEX) == 0)
    {
    }
    fsleep_microsec(10) ;
    /* set state to FPCIE_TEST_STATE_PROCESS */
    test_info_bar_mem[0] =  FPCIE_TEST_STATE_PROCESS;

    while (test_info_bar_mem[0] == FPCIE_TEST_STATE_PROCESS)
    {
    }
    
   return 0 ;
}


/* rc bar4 dma read */
static int FPcieRcTest8(void)
{
    u32 check_flg = 0;
    u8 * test_info_bar_mem = (u8 *)(rc_bar0_addr + FPCIE_TEST_EP_FUN8_OFFSET);
    u8 * ep4_bar_mem = (u8 *)rc_bar4_addr; 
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
        printf("Test 8 is filed ,check_flg is %d \r\n",check_flg) ;
    }
    else
    {
        printf("Test 8 is ok \r\n") ;
    }
    test_info_bar_mem[0] = FPCIE_TEST_STATE_END ;
   return 0 ;
}


static int FPcieRcTest9(void)
{
    u8 * test_info_bar_mem = (u8 *)(rc_bar0_addr + FPCIE_TEST_EP_FUN9_OFFSET);
    u8 * ep4_bar_mem = (u8 *)rc_bar4_addr; 
    u32 timeout = 0 ;
    test_info_bar_mem[0] = FPCIE_TEST_STATE_IDLE;
    
    for (size_t i = 0; i < sizeof(data_buffer); i++)
    {
        data_buffer[i] = i ;
    }
    memset(ep4_bar_mem,0,sizeof(data_buffer)) ;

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
    /* set state to FPCIE_TEST_STATE_PROCESS */
    test_info_bar_mem[0] =  FPCIE_TEST_STATE_PROCESS;

    while (test_info_bar_mem[0] == FPCIE_TEST_STATE_PROCESS)
    {
    }
    
   return 0 ;
}

/* rc bar4 dma read */
static int FPcieRcTest10(void)
{
    u32 check_flg = 0;
    u8 * test_info_bar_mem = (u8 *)(rc_bar0_addr + FPCIE_TEST_EP_FUN10_OFFSET);
    u8 * ep4_bar_mem = (u8 *)rc_bar4_addr; 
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
        printf("Test 10 is filed ,check_flg is %d \r\n",check_flg) ;
    }
    else
    {
        printf("Test 10 is ok \r\n") ;
    }
    test_info_bar_mem[0] = FPCIE_TEST_STATE_END ;
   return 0 ;
}

static int FPcieRcTest11(void)
{
    u32 check_flg = 0;
    u8 * test_info_bar_mem = (u8 *)(rc_bar0_addr + FPCIE_TEST_EP_FUN11_OFFSET);
    u8 * rc_map_mem32 = (u8 *)MAP_RC_ADDR; 

    while (test_info_bar_mem[0] != FPCIE_TEST_STATE_PROCESS)
    {
    }

    for (size_t i = 0; i < sizeof(data_buffer); i++)
    {    
        if(rc_map_mem32[i] != i )
        {
            check_flg ++ ;
        }
    }

    if(check_flg != 0)
    {
        printf("Test 11 is filed \r\n") ;
    }
    else
    {
        printf("Test 11 is ok \r\n") ;
    }
    
    
    test_info_bar_mem[0] = FPCIE_TEST_STATE_END ;

    return 0 ;
}



/* ep map dma read */

static int FPcieRcTest12(void)
{
    u32 check_flg = 0;
    u8 * test_info_bar_mem = (u8 *)(rc_bar0_addr + FPCIE_TEST_EP_FUN12_OFFSET);
    u8 * rc_map_mem32 = (u8 *)MAP_RC_ADDR; 

    for (size_t i = 0; i < sizeof(data_buffer); i++)
    {
        rc_map_mem32[i] = i ;
    }

    test_info_bar_mem[0] = FPCIE_TEST_STATE_PROCESS ;

    while (test_info_bar_mem[0] == FPCIE_TEST_STATE_PROCESS)
    {
    }
    
    return 0 ;
}


void FPcieRcExample(void)
{
    FPcieRcInit() ;
    FPcieRcTest1() ;
    FPcieRcTest2() ;
    FPcieRcTest3() ;
    FPcieRcTest4() ;
    FPcieRcTest5() ;
    FPcieRcTest6() ;
    FPcieRcTest7() ;
    FPcieRcTest8() ;
    FPcieRcTest9() ;
    FPcieRcTest10() ;
    FPcieRcTest11() ;
    FPcieRcTest12() ;
}

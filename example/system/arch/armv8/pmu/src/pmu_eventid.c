/*
 * Copyright (C) 2023, Phytium Technology Co., Ltd.   All Rights Reserved.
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
 * FilePath: pmu_example.c
 * Created Date: 2023-11-01 19:49:05
 * Last Modified: 2024-03-11 09:26:43
 * Description:  This file is for event id test
 * 
 * Modify History:
 *  Ver      Who        Date               Changes
 * -----  ----------  --------  ---------------------------------
 *  1.0    huanghe     2023-11-10        first version
 */
#include <stdio.h>
#include "fpmu_perf.h"
#include "fdebug.h"
#include "fparameters.h"
#include "fcpu_info.h"
#include "ftypes.h"
#include "finterrupt.h"

static FPmu instance ;
static volatile u32 irq_flg = 0 ; 

static  int is_event_supported(u64 bitmap, u32 event_id) 
{
    return (bitmap & (1ULL << event_id)) != 0;
}


static void FPmuEventDemoCB(void *args)
{
    fsize_t counter_id = (fsize_t )args ;

    printf("irq is here counter_id:%d : event_id:0x%x \r\n",counter_id,FPmuCheckCounterEventId(&instance,counter_id)) ;
    /* stop counter */
    FPmuCounterDisable(&instance,counter_id) ;
    irq_flg ++ ;
}


int FPmuEventIdExample(void) 
{
    FError error;
    u64 valueAfter;
    u32 timeout_cnt = 0;
    u32 event_id = FPMU_SW_INCR_ID; /* Replace with your specific event ID */
    fsize_t counter_id = 0; /* Replace with your specific counter ID */
    
    /* Initialize the PMU */
    error = FPmuCfgInitialize(&instance);
    if (error != FPMU_SUCCESS) {
        printf("[failure] to initialize PMU: error %d\n", error);
        goto exit; /* Early return on failure */
    }

    /* Output the number of supported counters */
    printf("PMU initialized. Supported counter num: %u\n", instance.counter_num);
    FPmuFeatureProbeDebugPrint(&instance) ;

    InterruptSetPriority(FPMU_IRQ_NUM, 0); /* Setup interrupt */
    InterruptInstall(FPMU_IRQ_NUM,
                     FPmuIrqHandler,
                     &instance,
                     NULL); /* Register interrupt handler */
    InterruptUmask(FPMU_IRQ_NUM);



    /* Check if the event is supported before proceeding */
    if (is_event_supported(instance.event_id_bitmap, event_id) ||
        is_event_supported(instance.event_ext_id_bitmap, event_id)) 
    {

        /* Configure and enable the counter with the event ID. */
        error = FPmuCounterConfig(&instance, counter_id, event_id, FPmuEventDemoCB, (void *)counter_id);
        if (error != FPMU_SUCCESS) {
            printf("[failure] to configure counter %u with event ID %u: error %d\n", counter_id, event_id, error);
           goto exit; /* Early return on failure */
        }

        /* Enable the counter */
        error = FPmuCounterEnable(&instance, counter_id);
        if (error != FPMU_SUCCESS) {
            printf("[failure] to enable counter %u with event ID %u: error %d\n", counter_id, event_id, error);
            goto exit; /* Early return on failure */
        }

        /* Write period to counter, and wait for interrupt */

        error = FPmuWriteCounter(&instance, counter_id, FPMU_PERIOD_CALC_32BIT(10));
        if (error != FPMU_SUCCESS) {
            printf("[failure] to write counter %u: error %d\n", counter_id, error);
            goto exit; /* Early return on failure */
        }

        /* Read the counter before the interrupt */
        error = FPmuReadCounter(&instance, counter_id, &valueAfter);
        if (error != FPMU_SUCCESS) {
            printf("[failure] to read counter %u after interrupt: error %d\n", counter_id, error);
            goto exit; /* Early return on failure */
        }



        FPmuStart() ;

        /* Increase the counter in a loop */
        for (size_t i = 0; i < 11; i++) {
            error = FPmuDebugCounterIncrease(&instance, counter_id);
            if (error != FPMU_SUCCESS) {
                printf("[failure] to increase counter %u: error %d\n", counter_id, error);
                goto exit; /* Early return on failure */
            }
        }
        
        /* Wait for the interrupt flag to be set */
        while (irq_flg == 0)
        {
            if(timeout_cnt ++ >= 0xffffffff)
            {
                printf("wait irq is timeout \r\n") ;
                break; 
            }
        }

        /* Read the counter after the interrupt */
        error = FPmuReadCounter(&instance, counter_id, &valueAfter);
        if (error != FPMU_SUCCESS) {
            printf("[failure] to read counter %u after interrupt: error %d\n", counter_id, error);
            goto exit; /* Early return on failure */
        }

        /* The value after should reflect the increments */
        printf("Counter %u incremented [success]. Final value: %llx\n", counter_id, valueAfter);
    } else {
        printf("[failure]: Event ID %u is not supported.\n", event_id);
    }

exit:
    if (error == FPMU_SUCCESS)
    {
        printf("\n%s@%d: FPmuEventIdExample example [success].\r\n", __func__, __LINE__);
        return 0;
    }
    else
    {
        printf("\n%s@%d: FPmuEventIdExample example [failure],ret = %d\r\n", __func__, __LINE__ , error);
        return 1;
    }
}
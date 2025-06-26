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
 * FilePath: lpi_example.c
 * Created Date: 2024-08-05 15:42:18
 * Last Modified: 2025-03-19 16:52:17
 * Description:  This file is for
 * 
 * Modify History:
 *  Ver      Who        Date               Changes
 * -----  ----------  --------  ---------------------------------
 */

#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#include <stdio.h>
#include <string.h>
#include "fgic_its.h"
#include "finterrupt.h"
#include "fcpu_info.h"

/************************** Function Prototypes ******************************/


/* Generate a DeviceID over the whole 16bits */
#define ITS_TEST_DEV(id)     ((((id + 256) % 16) << 12) | (((id + 256) % 24) << 8) | (id & 0xff))

/* Cover up to 8192 LPIs over 256 DevicesIDs and 32 EventIDs per DeviceID */
#define ITS_TEST_NUM_DEVS       256
#define ITS_TEST_NUM_ITES       32
#define CONFIG_NUM_IRQS        16384

/* Do not test all 8192 irqs, iterate with a prime offset to cover most of the possible event_ids */
#define ITS_TEST_NEXT		13

/* Active-wait loops waiting for an interrupt */
#define ITS_TEST_LOOPS		10

static unsigned int vectors[ITS_TEST_NUM_DEVS][ITS_TEST_NUM_ITES];


static volatile unsigned int last_lpi_irq_num;


static void LpiIrqHandle(s32 vector, void *param)
{
    uintptr_t i = (uintptr_t)param;
    last_lpi_irq_num = i;
}

static int TestGicv3ItsConnect(void)
{
    int devn, event_id;
    u32 cpu_id ;
    int remain = 0;
    GetCpuId(&cpu_id) ;

    for (devn = 0; devn < ITS_TEST_NUM_DEVS; ++devn)
    {
        for (event_id = remain; event_id < ITS_TEST_NUM_ITES; event_id += ITS_TEST_NEXT)
        {
            unsigned int irqn = vectors[devn][event_id];
            uintptr_t irqn_ptr = (uintptr_t)irqn;
            InterruptSetTargetCpus(irqn,cpu_id );
            InterruptInstall(irqn, LpiIrqHandle,(void *)irqn_ptr, NULL);
            InterruptSetPriority(irqn, 0);
            InterruptUmask(irqn);
        }
        remain = event_id - ITS_TEST_NUM_ITES;
    }
    return 0;
}

static int TestGicv3ItsIrqSimple(void)
{
    unsigned int irqn = vectors[0][0];
    unsigned int timeout;
    int device_id = ITS_TEST_DEV(0);
    int event_id = 0;
    int ret = 0;
    FGic *gic_instance = NULL;
    gic_instance = (FGic *)InterruptGetInstance();
    u32 cpu_id;
    GetCpuId(&cpu_id);
    InterruptSetTargetCpus(irqn, cpu_id);

    printf(" IRQ %d of DeviceID %d EventID %d\n", irqn, device_id, event_id);
    last_lpi_irq_num = 0;
    ret = FGicItsSendIntCmd(&gic_instance->its, device_id, event_id);
    timeout = 0xffffffff;
    while (!last_lpi_irq_num && timeout)
    {
        timeout--;
    }

    if (last_lpi_irq_num != irqn) 
    {
        printf("IRQ %d of DeviceID %x EventID %d failed\n", irqn, device_id, event_id);
        return -1;
    }

    printf("last_lpi_irq_num is %d\n", last_lpi_irq_num);

    return ret;
}

static int TestGicv3ItsIrqDisable(void)
{
    unsigned int irqn = vectors[0][0];
    unsigned int timeout;
    int device_id = ITS_TEST_DEV(0);
    int event_id = 0;
    FGic *gic_instance = NULL;
    gic_instance = (FGic *)InterruptGetInstance();

    InterruptMask(irqn);

    last_lpi_irq_num = 0;

    if (FGicItsSendIntCmd(&gic_instance->its, device_id, event_id) != 0)
    {
        printf("Failed to send interrupt for device %d event %d\n", device_id, event_id);
        return -1;
    }

    timeout = ITS_TEST_LOOPS;
    while (!last_lpi_irq_num && timeout)
    {
        timeout--;
    }

    if (last_lpi_irq_num != 0)
    {
        printf("IRQ %d of DeviceID %x EventID %d disable failed\n", irqn, device_id, event_id);
        return -1;
    }

    InterruptUmask(irqn);

    last_lpi_irq_num = 0;

    if (FGicItsSendIntCmd(&gic_instance->its, device_id, event_id) != 0)
    {
        printf("Failed to send interrupt for device %d event %d\n", device_id, event_id);
        return -1;
    }

    timeout = ITS_TEST_LOOPS;
    while (!last_lpi_irq_num && timeout)
    {
        timeout--;
    }

    if (last_lpi_irq_num != irqn)
    {
        printf("IRQ %d of DeviceID %x EventID %d re-enable failed\n", irqn, device_id, event_id);
        return -1;
    }
    printf("IRQ %d of DeviceID %x EventID %d disable and re-enable success\n", irqn, device_id, event_id);
    return 0;
}

int TestGicv3ItsIrq(void)
{
    int devn, event_id;
    unsigned int timeout;
    unsigned int remain = 0;
    int ret = 0;
    FGic *gic_instance = NULL;
    gic_instance = (FGic *)InterruptGetInstance();

    for (devn = 0; devn < ITS_TEST_NUM_DEVS; ++devn)
    {
        int device_id = ITS_TEST_DEV(devn);

        for (event_id = remain; event_id < ITS_TEST_NUM_ITES; event_id += ITS_TEST_NEXT)
        {
            unsigned int irqn = vectors[devn][event_id];

            last_lpi_irq_num = 0;
            ret = FGicItsSendIntCmd(&gic_instance->its, device_id, event_id);
            if (ret)
            {
                printf("Failed to send interrupt for device %d event %d\n", device_id, event_id);
                return -1;
            }
            timeout = ITS_TEST_LOOPS;
            while (!last_lpi_irq_num && timeout)
            {
                timeout--;
            }

            if (last_lpi_irq_num != irqn)
            {
                printf("IRQ %d of DeviceID %x EventID %d failed\n", irqn, device_id, event_id);
                return -1;
            }
        }

        remain = event_id - ITS_TEST_NUM_ITES;
    }
    printf("All interrupts are received successfully\n");
    return 0;
}

static int TestFgicItsInit(void)
{
    int ret = 0;
    FGic *gic_instance = NULL;
    gic_instance = (FGic *)InterruptGetInstance();
    int devn, event_id;

    
    for (devn = 0; devn < ITS_TEST_NUM_DEVS; ++devn)
    {
        int device_id = ITS_TEST_DEV(devn);

        ret = FGicItsDeviceIdInit(gic_instance, device_id, ITS_TEST_NUM_ITES);
        if (ret)
        {
            printf("Failed to init device id %d\n", device_id);
            return ret;
        }

        for (event_id = 0; event_id < ITS_TEST_NUM_ITES; ++event_id)
        {
            vectors[devn][event_id] = FGicItsLpiIdAlloc(gic_instance);
            if (vectors[devn][event_id] < 8192)
            {
                printf("Failed to allocate vector for device %d event %d\n", device_id, event_id);
                return -1;
            }

            if (vectors[devn][event_id] >= CONFIG_NUM_IRQS)
            {
                printf("Failed to allocate vector for device %d event %d\n", device_id, event_id);
                return -1;
            }
            ret = FGicItsMapIntId(gic_instance, device_id, event_id, vectors[devn][event_id]);
            if (ret)
            {
                printf("Failed to map vector for device %d event %d\n", device_id, event_id);
                return ret;
            }
        }
    }

    return ret;
}

static int TestGicv3ItsDeinit(void)
{
    int ret = 0;
    FGic *gic_instance = NULL;
    gic_instance = (FGic *)InterruptGetInstance();
    int devn, event_id;

    for (devn = 0; devn < ITS_TEST_NUM_DEVS; ++devn)
    {
        int device_id = ITS_TEST_DEV(devn);
        ret = FGicItsDeviceIdDeinit(gic_instance, device_id);
        if (ret)
        {
            printf("Failed to deinit device id %d\n", device_id);
            return ret;
        }

        for (event_id = 0; event_id < ITS_TEST_NUM_ITES; ++event_id)
        {
            FGicItsLpiIdFree(gic_instance, vectors[devn][event_id]);
        }
    }

    return 0;
}

int FLpiExample(void)
{

    int ret = 0 ;

    ret = TestFgicItsInit();
    if (ret) 
    {
        printf("Failed to init FGicIts\n");
        goto error_ret;
    }
    ret = TestGicv3ItsConnect();
    if(ret)
    {
        printf("Failed to connect FGicIts\n");
        goto error_ret;
    }
    ret = TestGicv3ItsIrqSimple();
    if(ret)
    {
        printf("Failed to test FGicIts Irq simple\n");
        goto error_ret;
    }
    ret = TestGicv3ItsIrqDisable();
    if(ret)
    {
        printf("Failed to test FGicIts Irq disable\n");
        goto error_ret;
    }
    ret = TestGicv3ItsIrq();
    if(ret)
    {
        printf("Failed to test FGicIts Irq\n");
        goto error_ret;
    }
    ret = TestGicv3ItsDeinit();
    if(ret)
    {
        printf("Failed to deinit FGicIts\n");
        goto error_ret;
    }

error_ret:
    
    if(!ret)
    {
        printf("%s@%d: lpi example [success] !!! \r\n", __func__, __LINE__);

    }else
    {
        printf("%s@%d: lpi example [failure] !!!, err = %d \r\n", __func__, __LINE__, ret);
    }

    return 0;
}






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
 * FilePath: remoteproc_01_example.c
 * Created Date: 2024-04-29 10:08:42
 * Last Modified: 2025-01-14 15:12:06
 * Description:  This file is for
 * 
 * Modify History:
 *  Ver      Who        Date               Changes
 * -----  ----------  --------  ---------------------------------
 */
#include "platform_info.h"
#include "ftypes.h"
#include "rsc_table.h"
#include "rpmsg.h"
#include "openamp_configs.h"
#include <metal/device.h>
#include "load_fw.h"
#include "fsleep.h"
#include "fparameters.h"
#include "helper.h"
#include "felf.h"
#include "fdebug.h"
#include "libmetal_configs.h"
#include "master_example.h"

#define OPENAMP_MASTER_DEBUG_TAG "OPENAMP_01"
#define OPENAMP_MASTER_DEBUG_I(format, ...) FT_DEBUG_PRINT_I(OPENAMP_MASTER_DEBUG_TAG, format, ##__VA_ARGS__)
#define OPENAMP_MASTER_DEBUG_W(format, ...) FT_DEBUG_PRINT_W(OPENAMP_MASTER_DEBUG_TAG, format, ##__VA_ARGS__)
#define OPENAMP_MASTER_DEBUG_E(format, ...) FT_DEBUG_PRINT_E(OPENAMP_MASTER_DEBUG_TAG, format, ##__VA_ARGS__)

#define REMOTEPROC_ONLINE_DEVICE_01_MASK (2ul << 0)

struct metal_device kick_device_01 = {
    .name = SLAVE_01_KICK_DEV_NAME,
	.bus = NULL,
    .irq_num = 1,
	.irq_info = (void *)SLAVE_01_SGI,
} ;
/*描述remote proc实例的私有数据结构*/
struct remoteproc_priv slave_01_priv = {
    .kick_dev_name =           SLAVE_01_KICK_DEV_NAME  ,
	.kick_dev_bus_name =        KICK_BUS_NAME ,
    .cpu_id        = SLAVE_CORE_01 ,/* CPU ID to run remoteproc instance */

	.src_table_attribute = SLAVE01_SOURCE_TABLE_ATTRIBUTE ,
	
	/* |rx vring|tx vring|share buffer| */
	.share_mem_va = SLAVE01_SHARE_MEM_ADDR ,
	.share_mem_pa = SLAVE01_SHARE_MEM_ADDR ,
	.share_buffer_offset = SLAVE01_VRING_SIZE ,
	.share_mem_size = SLAVE01_SHARE_MEM_SIZE ,
	.share_mem_attribute = SLAVE01_SHARE_BUFFER_ATTRIBUTE ,
} ;

struct remoteproc remoteproc_slave_01 ;
static struct rpmsg_device *rpdev_slave_01 = NULL;
struct rpmsg_endpoint ept_master_slave_01 ;

static int rpmsg_endpoint_cb(struct rpmsg_endpoint *ept, void *data, size_t len, u32 src, void *priv)
{
    (void)priv;
    (void)src;

    /* Send data back to master */
    if (rpmsg_send(ept, data, len) < 0)
    {
        OPENAMP_MASTER_DEBUG_E("rpmsg_send failed.\r\n");
    }

    return RPMSG_SUCCESS;
}

static void rpmsg_service_unbind(struct rpmsg_endpoint *ept)
{
    OPENAMP_MASTER_DEBUG_I("rpmsg_service_unbind is called.\r\n");
    if(!strcmp(ept->name, RPMSG_SERVICE_01_NAME))
    {
        if(remoteproc_online_mask & REMOTEPROC_ONLINE_DEVICE_01_MASK)
        {
            rpmsg_destroy_ept(&ept_master_slave_01);
            remoteproc_remove(&remoteproc_slave_01) ;
            remoteproc_online_mask &= ~REMOTEPROC_ONLINE_DEVICE_01_MASK ;
        }    
    }

    if(!remoteproc_online_mask)
    {
        cleanup_system();
    }
}

static void rpmsg_name_service_bind_cb(struct rpmsg_device *rdev,
                                       const char *name, u32 dest)
{
    OPENAMP_MASTER_DEBUG_I("New endpoint notification is received.\r\n");
    if (strcmp(name, RPMSG_SERVICE_01_NAME))
    {
        OPENAMP_MASTER_DEBUG_E("Unexpected name service %s,dest:0x%x.\r\n", name,dest);
    }
}

extern const struct image_store_ops mem_image_store_ops;
        

static struct mem_file image[FCORE_NUM] = {(void *)0};

extern  void * amp_img_start ;
extern  void * amp_img_end ;

static void * CheckElfStartAddress(void * address)
{
    if(ElfIsImageValid((unsigned long)address))
    {
        return address;
    }
    return NULL;
}


int master_01_init(void)
{
    void *temp_address = &amp_img_start;
    u32 i = 0;
    printf("amp_img_start is 0x%x \r\n",&amp_img_start);
    printf("amp_img_end is 0x%x \r\n",&amp_img_end);
    while (temp_address < (void *)&amp_img_end)
    {
        void * boot_elf_address = CheckElfStartAddress((void *)temp_address);
        if(boot_elf_address != NULL)
        {
            image[i].base = temp_address ;
            i++ ;
        }
        temp_address++;
    }
    
    for (u32 j = 0;  j< i; j++)
    {
        printf("boot_elf_address is 0x%x. \r\n",image[j].base);
    }
    
    init_system();  // Initialize the system resources and environment

    if (!platform_create_proc(&remoteproc_slave_01, &slave_01_priv, &kick_device_01)) 
    {
        OPENAMP_MASTER_DEBUG_E("Failed to create remoteproc instance for slave 01\r\n");
        return -1;
    }

    if(load_exectuable_block(&remoteproc_slave_01, &mem_image_store_ops, &image[SLAVE01_IMAGE_NUM].base, NULL)) 
    {
        return -1;
    }

    // Setup resource tables for the created remoteproc instances
    if (platform_setup_src_table(&remoteproc_slave_01, remoteproc_slave_01.rsc_table)) 
    {
        OPENAMP_MASTER_DEBUG_E("Failed to setup src table for slave 01\r\n");
        return -1;
    }
    OPENAMP_MASTER_DEBUG_I("Setup resource tables for the created remoteproc instances is over \r\n");
    // Setup shared memory regions for both remoteproc instances
    if (platform_setup_share_mems(&remoteproc_slave_01)) 
    {
        OPENAMP_MASTER_DEBUG_E("Failed to setup shared memory for slave 01\r\n");
        return -1;
    }
    OPENAMP_MASTER_DEBUG_I("Setup shared memory regions for both remoteproc instances is over \r\n");
    // Create rpmsg virtual devices for communication
    rpdev_slave_01 = platform_create_rpmsg_vdev(&remoteproc_slave_01, 0, VIRTIO_DEV_MASTER, NULL, rpmsg_name_service_bind_cb);
    if (!rpdev_slave_01) 
    {
        OPENAMP_MASTER_DEBUG_E("Failed to create rpmsg vdev for slave 01\r\n");
        return -1;
    }
    OPENAMP_MASTER_DEBUG_I("Create rpmsg virtual devices for communication \r\n");
    remoteproc_online_mask = REMOTEPROC_ONLINE_DEVICE_01_MASK ;


    // Indicate that both remote processors are online and ready for operation
    remoteproc_online_mask |= REMOTEPROC_ONLINE_DEVICE_01_MASK; 
    
    // Indicate that both remote processors are online and ready for operation
    remoteproc_online_mask |= REMOTEPROC_ONLINE_DEVICE_01_MASK; 
    OPENAMP_MASTER_DEBUG_I("All initialization steps are complete\r\n");

    return 0;   
}

int master_01_ept_create(void)
{
    int ret ;
    ret = rpmsg_create_ept(&ept_master_slave_01, rpdev_slave_01, RPMSG_SERVICE_01_NAME, MASTER_DRIVER_EPT_ADDR, SLAVE_DEVICE_01_EPT_ADDR, rpmsg_endpoint_cb, rpmsg_service_unbind);
    if (ret)
    {
        OPENAMP_MASTER_DEBUG_E("Failed to create endpoint. %d \r\n", ret);
        return -1;
    }

    return FT_SUCCESS;
}

int master_01_rpmsg_echo_process(void)
{
    /* code */
    if(remoteproc_online_mask & REMOTEPROC_ONLINE_DEVICE_01_MASK)
    {
        platform_poll_nonblocking(&remoteproc_slave_01);
    }
    
    return FT_SUCCESS;
} 


void master_01_destroy_remoteproc(char *remoteproc_name)
{
    OPENAMP_MASTER_DEBUG_I("remoteproc_online_mask is %x \r\n",remoteproc_online_mask) ;
    if(!strcmp(remoteproc_name, RPMSG_SERVICE_01_NAME))
    {
        OPENAMP_MASTER_DEBUG_I("remoteproc_online_mask is %x \r\n",remoteproc_online_mask) ;
        if(remoteproc_online_mask & REMOTEPROC_ONLINE_DEVICE_01_MASK)
        {
            OPENAMP_MASTER_DEBUG_I("REMOTEPROC_ONLINE_DEVICE_01_MASK rpmsg_destroy_ept is called\r\n");
            rpmsg_destroy_ept(&ept_master_slave_01);
            remoteproc_remove(&remoteproc_slave_01) ;
            remoteproc_online_mask &= ~REMOTEPROC_ONLINE_DEVICE_01_MASK ;
        }    
    }

    if(!remoteproc_online_mask)
    {
        cleanup_system();
    }
}


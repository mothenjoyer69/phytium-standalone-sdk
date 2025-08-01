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
 * FilePath: slaver_01_rpmsg-ping.c
 * Created Date: 2024-05-09 19:50:06
 * Last Modified: 2025-01-14 14:03:49
 * Description:  This file is for 
 * 
 * Modify History:
 *  Ver      Who        Date               Changes
 * -----  ----------  --------  ---------------------------------
 */

/***************************** Include Files *********************************/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <openamp/open_amp.h>
#include <metal/alloc.h>
#include <metal/device.h>
#include "fpsci.h"
#include "fdebug.h"
#include "fsleep.h"
#include "platform_info.h"
#include "helper.h"
#include "rpmsg_service.h"
#include "openamp_configs.h"
#include "rsc_table.h"
#include "libmetal_configs.h"
#include "slaver_01_example.h"
/************************** Constant Definitions *****************************/

/***************** Macros (Inline Functions) Definitions *********************/
#define     SLAVER_01_DEBUG_TAG "    SLAVER_01"
#define     SLAVER_01_DEBUG_I(format, ...) FT_DEBUG_PRINT_I( SLAVER_01_DEBUG_TAG, format, ##__VA_ARGS__)
#define     SLAVER_01_DEBUG_W(format, ...) FT_DEBUG_PRINT_W( SLAVER_01_DEBUG_TAG, format, ##__VA_ARGS__)
#define     SLAVER_01_DEBUG_E(format, ...) FT_DEBUG_PRINT_E( SLAVER_01_DEBUG_TAG, format, ##__VA_ARGS__)
/**************************** Type Definitions *******************************/

#define PAYLOAD_MIN_SIZE            1

/************************** Variable Definitions *****************************/
struct _payload
{
    unsigned long num;
    unsigned long size;
    unsigned char data[];
};

static char flg_cnt;
/* Globals */
static struct _payload *i_payload;
static int rnum = 0;
static int err_cnt = 0;
static int ept_deleted = 0;


static struct remote_resource_table __resource resources __attribute__((used)) = {
	/* Version */
	1,

	/* NUmber of table entries */
	NUM_TABLE_ENTRIES,
	/* reserved fields */
	{0, 0,},

	/* Offsets of rsc entries */
	{
	 offsetof(struct remote_resource_table, rpmsg_vdev),
	 },

	/* Virtio device entry */
	{
	 RSC_VDEV, VIRTIO_ID_RPMSG_, VDEV_NOTIFYID, RPMSG_IPU_C0_FEATURES, 0, 0, 0,
	 NUM_VRINGS, {0, 0},
	 },
    
	/* Vring rsc entry - part of vdev rsc entry */
	{SLAVE01_TX_VRING_ADDR, VRING_ALIGN, SLAVE01_VRING_NUM, 1, 0},
	{SLAVE01_RX_VRING_ADDR, VRING_ALIGN, SLAVE01_VRING_NUM, 2, 0},
};

struct metal_device kick_driver_01 = {
    .name = SLAVE_01_KICK_DEV_NAME,
	.bus = NULL,
    .irq_num = 1,/* Number of IRQs per device */
	.irq_info = (void *)SLAVE_01_SGI,
};
/*描述remote proc实例的私有数据结构*/
struct remoteproc_priv slave_01_priv = {
    .kick_dev_name =           SLAVE_01_KICK_DEV_NAME  ,
	.kick_dev_bus_name =        KICK_BUS_NAME ,
    .cpu_id        = MASTER_CORE ,/* CPU ID to run remoteproc instance */

	.src_table_attribute = SLAVE01_SOURCE_TABLE_ATTRIBUTE ,
	
	/* |rx vring|tx vring|share buffer| */
	.share_mem_va = SLAVE01_SHARE_MEM_ADDR ,
	.share_mem_pa = SLAVE01_SHARE_MEM_ADDR ,
	.share_buffer_offset = SLAVE01_VRING_SIZE ,
	.share_mem_size = SLAVE01_SHARE_MEM_SIZE ,
	.share_mem_attribute = SLAVE01_SHARE_BUFFER_ATTRIBUTE
} ;

struct remoteproc remoteproc_slave_01 ;
static struct rpmsg_device *rpdev_slave_01 = NULL;
struct rpmsg_endpoint ept_slave_01 ;

/************************** Function Prototypes ******************************/

/*-----------------------------------------------------------------------------*
 *  RPMSG endpoint callbacks
 *-----------------------------------------------------------------------------*/
static int rpmsg_endpoint_cb(struct rpmsg_endpoint *ept, void *data, size_t len,
                             uint32_t src, void *priv)
{
    int i;
    struct _payload *r_payload = (struct _payload *)data;

    (void)ept;
    (void)src;
    (void)priv;

    if (r_payload->size == 0)
    {
        SLAVER_01_DEBUG_E(" Invalid size of package is received.\r\n");
        err_cnt++;
        return RPMSG_SUCCESS;
    }
    /* Validate data buffer integrity. */
    for (i = 0; i < (int)r_payload->size; i++)
    {
        if (r_payload->data[i] != flg_cnt)
        {
            SLAVER_01_DEBUG_I("Data corruption at index %d.\r\n", i);
            SLAVER_01_DEBUG_I("Want data is %d.\r\n", flg_cnt);
            SLAVER_01_DEBUG_I("Get data is %d.\r\n", r_payload->data[i]);
            err_cnt++;
            break;
        }
    }
    rnum = r_payload->num + 1;
    return RPMSG_SUCCESS;
}

static void rpmsg_service_unbind(struct rpmsg_endpoint *ept)
{
    (void)ept;
    rpmsg_destroy_ept(&ept_slave_01);
    SLAVER_01_DEBUG_I("Echo test: service is destroyed.\r\n");
    ept_deleted = 1;

}

_UNUSED static void rpmsg_name_service_bind_cb(struct rpmsg_device *rdev,
                                       const char *name, uint32_t dest)
{
    SLAVER_01_DEBUG_I("New endpoint notification is received.\r\n");
    if (strcmp(name, RPMSG_SERVICE_01_NAME))
    {
        SLAVER_01_DEBUG_E("Unexpected name service %s.\r\n", name);
    }
    else
        (void)rpmsg_create_ept(&ept_slave_01, rdev, RPMSG_SERVICE_01_NAME,
                               SLAVE_DEVICE_01_EPT_ADDR, dest,
                               rpmsg_endpoint_cb,
                               rpmsg_service_unbind);
}

        
int slave_init(void)
{
    init_system();  // Initialize the system resources and environment
    
    if (!platform_create_proc(&remoteproc_slave_01, &slave_01_priv, &kick_driver_01)) 
    {
        SLAVER_01_DEBUG_E("Failed to create remoteproc instance for slave 01\r\n");
        return -1;  // Return with an error if creation fails
    }
    
    remoteproc_slave_01.rsc_table = &resources;

    if (platform_setup_src_table(&remoteproc_slave_01,remoteproc_slave_01.rsc_table)) 
    {
        SLAVER_01_DEBUG_E("Failed to setup src table for slave 01\r\n");
        return -1;  // Return with an error if setup fails
    }
    
    SLAVER_01_DEBUG_I("Setup resource tables for the created remoteproc instances is over \r\n");

    if (platform_setup_share_mems(&remoteproc_slave_01)) 
    {
        SLAVER_01_DEBUG_E("Failed to setup shared memory for slave 01\r\n");
        return -1;  // Return with an error if setup fails
    }

    SLAVER_01_DEBUG_I("Setup shared memory regions for both remoteproc instances is over \r\n");

    rpdev_slave_01 = platform_create_rpmsg_vdev(&remoteproc_slave_01, 0, VIRTIO_DEV_DEVICE, NULL, NULL);
    if (!rpdev_slave_01) 
    {
        SLAVER_01_DEBUG_E("Failed to create rpmsg vdev for slave 01\r\n");
        return -1;  // Return with an error if creation fails
    }

    return 0 ;   
}


/*-----------------------------------------------------------------------------*
 *  Application
 *-----------------------------------------------------------------------------*/

static int app(struct rpmsg_device *rdev, void *priv)
{
    int ret;
    int i;
    int size, max_size, num_payloads;
    int expect_rnum = 0;
    rnum = 0;
    err_cnt = 0;
    ept_deleted = 0;

    SLAVER_01_DEBUG_I("Send data to remote core, retrieve the echo.");
    SLAVER_01_DEBUG_I(" and validate its integrity ..\r\n");

    max_size = rpmsg_virtio_get_buffer_size(rdev);
    if (max_size < 0)
    {
        SLAVER_01_DEBUG_E("No avaiable buffer size.\r\n");
        return -1;
    }
    max_size -= sizeof(struct _payload);
    num_payloads = max_size - PAYLOAD_MIN_SIZE + 1;
    i_payload =
        (struct _payload *)metal_allocate_memory(2 * sizeof(unsigned long) +
                max_size);

    if (!i_payload)
    {
        SLAVER_01_DEBUG_E("Memory allocation failed.\r\n");
        return -1;
    }

    /* Create RPMsg endpoint */
    ret = rpmsg_create_ept(&ept_slave_01, rdev, RPMSG_SERVICE_01_NAME,
                           SLAVE_DEVICE_01_EPT_ADDR, MASTER_DRIVER_EPT_ADDR,
                           rpmsg_endpoint_cb, rpmsg_service_unbind);

    if (ret)
    {
        SLAVER_01_DEBUG_E("Failed to create RPMsg endpoint.\r\n");
        metal_free_memory(i_payload);
        return ret;
    }
    while (!is_rpmsg_ept_ready(&ept_slave_01))
    {
        SLAVER_01_DEBUG_I("start to wait platform_poll \r\n");
        platform_poll(priv);
    }

    SLAVER_01_DEBUG_I("RPMSG endpoint is binded with remote.\r\n");
    for (i = 0, size = PAYLOAD_MIN_SIZE; i < num_payloads; i++, size++)
    {
        i_payload->num  = i;
        i_payload->size = size;
        flg_cnt++;
        /* Mark the data buffer. */
        memset(&(i_payload->data[0]), flg_cnt, size);

        ret = rpmsg_send(&ept_slave_01, i_payload, (2 * sizeof(unsigned long)) + size);
        if (ret < 0)
        {
            SLAVER_01_DEBUG_E("Failed to send data,ret = %d...\r\n", ret);
            break;
        }

        expect_rnum++;
        
        do
        {
            platform_poll(priv);
        }
        while ((rnum < expect_rnum) && !err_cnt && !ept_deleted);
    }

    SLAVER_01_DEBUG_I("**********************************\r\n");
    SLAVER_01_DEBUG_I(" Test Results: Received number = %d \r\n", i);
    SLAVER_01_DEBUG_I(" Test Results: Error count = %d \r\n", err_cnt);
    SLAVER_01_DEBUG_I("**********************************\r\n");

    // metal_free_memory(i_payload);
    while (1)
    {
        /* code */
        platform_poll(priv);
        if(ept_deleted)
        {
            SLAVER_01_DEBUG_I("Power off.\r\n");
            FPsciCpuOff() ;
        }
    }
    return 0;
}


int slave01_rpmsg_echo_process(void)
{
    if(!slave_init())
    {
        app(rpdev_slave_01,&remoteproc_slave_01) ;
    }
    else
    {
        platform_cleanup(&remoteproc_slave_01);
        SLAVER_01_DEBUG_E("Failed to init remoteproc.\r\n");
    }

    return 0 ;
} 
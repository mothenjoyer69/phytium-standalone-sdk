/*
 * Copyright (C) 2025, Phytium Technology Co., Ltd.   All Rights Reserved.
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
 * FilePath: e1000e_lwip_port.c
 * Date: 2025-01-06 14:59:22
 * LastEditTime: 2025-01-06 14:59:22
 * Description:  This file is e1000e portable code for lwip port input,output,status check.
 * 
 * Modify History: 
 *  Ver     Who           Date                  Changes
 * -----   ------       --------     --------------------------------------
 *  1.0    huangjin     2025/01/06            first release
 */
#include "fparameters.h"
#include "fassert.h"
#include "e1000e_lwip_port.h"
#include "e1000e.h"
#include "e1000e_hw.h"
#include "fcache.h"
#include "lwip_port.h"
#include "fcpu_info.h"
#include "sys_arch.h"
#include "faarch.h"
#include "finterrupt.h"
#include "fdebug.h"
#include "../include/lwip/sys.h"

#define FE1000E_LWIP_PORT_E1000E_DEBUG_TAG "FE1000E_LWIP_PORT_E1000E"
#define FE1000E_LWIP_PORT_E1000E_PRINT_E(format, ...) FT_DEBUG_PRINT_E(FE1000E_LWIP_PORT_E1000E_DEBUG_TAG, format, ##__VA_ARGS__)
#define FE1000E_LWIP_PORT_E1000E_PRINT_I(format, ...) FT_DEBUG_PRINT_I(FE1000E_LWIP_PORT_E1000E_DEBUG_TAG, format, ##__VA_ARGS__)
#define FE1000E_LWIP_PORT_E1000E_PRINT_D(format, ...) FT_DEBUG_PRINT_D(FE1000E_LWIP_PORT_E1000E_DEBUG_TAG, format, ##__VA_ARGS__)
#define FE1000E_LWIP_PORT_E1000E_PRINT_W(format, ...) FT_DEBUG_PRINT_W(FE1000E_LWIP_PORT_E1000E_DEBUG_TAG, format, ##__VA_ARGS__)

static FE1000ELwipPort fe1000e_lwip_port_instance[FE1000E_NUM] =
{
    [FE1000E0_ID] = {{{0}}},
};


/* queue */
void FE1000EQueueInit(PqQueue *q)
{
    FASSERT(q != NULL);
    q->head = q->tail = q->len = 0;
}

int FE1000EPqEnqueue(PqQueue *q, void *p)
{
    if (q->len == PQ_QUEUE_SIZE)
        return -1;

    q->data[q->head] = (uintptr)p;
    q->head = (q->head + 1) % PQ_QUEUE_SIZE;
    q->len++;

    return 0;
}

void *FE1000EPqDequeue(PqQueue *q)
{
    int ptail;

    if (q->len == 0)
        return NULL;

    ptail = q->tail;
    q->tail = (q->tail + 1) % PQ_QUEUE_SIZE;
    q->len--;

    return (void *)q->data[ptail];
}

int FE1000EPqQlength(PqQueue *q)
{
    return q->len;
}

int FE1000ELwipPortRxComplete(FE1000ELwipPort *instance_p)
{   
    FE1000ECtrl *e1000e_p = &instance_p->instance;
    u32 temp = 0;
    u32 rx_idx = e1000e_p->rx_ring.desc_idx;

    SYS_ARCH_DECL_PROTECT(lev);
    SYS_ARCH_PROTECT(lev);

    /* 判断是否成功接收 */
    if (e1000e_p->rx[rx_idx].sta & RDESC_STA_DD)
    {
        temp = 1;
    }
    else
    {
        temp = 0;
    }
    

    SYS_ARCH_UNPROTECT(lev);
    return temp;
}

static FError FE1000ELwipPortConfigConvert(FE1000ELwipPort *instance_p, FE1000EConfig* e1000e_config_p)
{
    FE1000EConfig *mac_config_p;
    FE1000EPhyInterface interface = FE1000E_PHY_INTERFACE_MODE_SGMII;

    mac_config_p = FE1000ELookupConfig(instance_p->e1000e_port_config.instance_id);
    if (mac_config_p == NULL)
    {
        FE1000E_LWIP_PORT_E1000E_PRINT_E("FE1000ELookupConfig is error , instance_id is %d", instance_p->e1000e_port_config.instance_id);
        return FREERTOS_E1000E_INIT_ERROR;
    }
    
    memcpy(e1000e_config_p, mac_config_p, sizeof (FE1000EConfig));

    switch (instance_p->e1000e_port_config.interface)
    {
        case FE1000E_LWIP_PORT_INTERFACE_SGMII:
            interface = FE1000E_PHY_INTERFACE_MODE_SGMII;
            FE1000E_LWIP_PORT_E1000E_PRINT_I("SGMII select");
            break;
        case FE1000E_LWIP_PORT_INTERFACE_RMII:
            interface = FE1000E_PHY_INTERFACE_MODE_RMII;
            FE1000E_LWIP_PORT_E1000E_PRINT_I("RMII select");
            break;
        case FE1000E_LWIP_PORT_INTERFACE_RGMII:
            FE1000E_LWIP_PORT_E1000E_PRINT_I("RGMII select");
            interface = FE1000E_PHY_INTERFACE_MODE_RGMII;
            break;
        case FE1000E_LWIP_PORT_INTERFACE_USXGMII:
            FE1000E_LWIP_PORT_E1000E_PRINT_I("USXGMII select");
            instance_p->e1000e_port_config.phy_speed = FE1000E_PHY_SPEED_10G ;
            interface = FE1000E_PHY_INTERFACE_MODE_USXGMII;
            break;
        default:
            FE1000E_LWIP_PORT_E1000E_PRINT_E("update interface is error , interface is %d", instance_p->e1000e_port_config.instance_id);
            return FREERTOS_E1000E_INIT_ERROR;
    }
    e1000e_config_p->interface = interface;

    if (instance_p->e1000e_port_config.autonegotiation)
    {
        e1000e_config_p->auto_neg = 1;
    }
    else
    {
        e1000e_config_p->auto_neg = 0;
    }

    switch (instance_p->e1000e_port_config.phy_speed)
    {
    case FE1000E_PHY_SPEED_10M:
        e1000e_config_p->speed = FE1000E_SPEED_10;
        break;
    case FE1000E_PHY_SPEED_100M:
        e1000e_config_p->speed = FE1000E_SPEED_100;
        break;
    case FE1000E_PHY_SPEED_1000M:
        e1000e_config_p->speed = FE1000E_SPEED_1000;
        FE1000E_LWIP_PORT_E1000E_PRINT_I("select FE1000E_PHY_SPEED_1000M");
        break;
    case FE1000E_PHY_SPEED_10G:
        FE1000E_LWIP_PORT_E1000E_PRINT_I("select FE1000E_PHY_SPEED_10G");
        e1000e_config_p->speed = FE1000E_SPEED_10000;
        break;
    default:
        FE1000E_LWIP_PORT_E1000E_PRINT_E("setting speed is not valid , speed is %d", instance_p->e1000e_port_config.phy_speed);
        return FREERTOS_E1000E_INIT_ERROR;
    }

    switch (instance_p->e1000e_port_config.phy_duplex)
    {
    case FE1000E_PHY_HALF_DUPLEX:
        e1000e_config_p->duplex = 0;
        FE1000E_LWIP_PORT_E1000E_PRINT_I("select Half Duplex");
        break;
    case FE1000E_PHY_FULL_DUPLEX:
        e1000e_config_p->duplex = 1;
        FE1000E_LWIP_PORT_E1000E_PRINT_I("select Full Duplex");
        break;
    }

    return FT_SUCCESS;
}

FError FE1000ELwipPortInit(FE1000ELwipPort *instance_p)
{
    FE1000EConfig mac_config;
    FE1000ECtrl *e1000e_p;
    FError status;
    FASSERT(instance_p != NULL);
    FASSERT(instance_p->e1000e_port_config.instance_id < FE1000E_NUM);

    e1000e_p = &instance_p->instance; 
    FE1000E_LWIP_PORT_E1000E_PRINT_I("instance_id IS %d \r\n", instance_p->e1000e_port_config.instance_id);
    

    status = FE1000ELwipPortConfigConvert(instance_p, &mac_config);
    if (status != FT_SUCCESS)
    {
        FE1000E_LWIP_PORT_E1000E_PRINT_E("In %s: FE1000ELwipPortControl Convert to FE1000EConfig Failed....\r\n", __func__);
    }

    status = FE1000ECfgInitialize(e1000e_p, &mac_config);
    if (status != FT_SUCCESS)
    {
        FE1000E_LWIP_PORT_E1000E_PRINT_E("In %s:E1000E Configuration Failed....\r\n", __func__);
    }

    /* Initialize Rx Description list : ring Mode */
    status = FE1000ESetupRxDescRing(e1000e_p);
    if (FT_SUCCESS != status)
    {
        FE1000E_LWIP_PORT_E1000E_PRINT_E("e1000e setup rx return err code %d\r\n", status);
        FASSERT(FT_SUCCESS == status);
    }

    /* Initialize Tx Description list : ring Mode */
    status = FE1000ESetupTxDescRing(e1000e_p);
    if (FT_SUCCESS != status)
    {
        FE1000E_LWIP_PORT_E1000E_PRINT_E("e1000e setup tx return err code %d\r\n", status);
        FASSERT(FT_SUCCESS == status);
    }    

    /* 打印寄存器的值 */
    FE1000EDebugPrint(e1000e_p);

    return FT_SUCCESS;
}


void *FE1000ELwipPortRx(FE1000ELwipPort *instance_p)
{
    struct pbuf *p = NULL;
    u16 length = 0;
    u8 *buffer;
    FE1000ECtrl *e1000e_p = &instance_p->instance;
    u32 rx_idx = e1000e_p->rx_ring.desc_idx;

    /* get received frame */
    if (FE1000ERecvFrame(e1000e_p) != FT_SUCCESS)
    {
        return NULL;
    }
    else
    {
        FE1000E_LWIP_PORT_E1000E_PRINT_D("FE1000ERecvFrame is ok!");
    }
    
    length = e1000e_p->rx[rx_idx].len;
    buffer = (u8 *)(intptr)(e1000e_p->rx[rx_idx].addr);
  
#if ETH_PAD_SIZE
  length += ETH_PAD_SIZE; /* allow room for Ethernet padding */
#endif

    if (length > 0)
    {
        p = pbuf_alloc(PBUF_RAW, length, PBUF_RAM);
    }

#ifdef RAW_DATA_PRINT
    dump_hex(Buffer, (u32)length);
#endif
    if (p != NULL)
    {
        #if ETH_PAD_SIZE
            pbuf_header(p, -ETH_PAD_SIZE); /* drop the padding word */
        #endif

        memcpy((u8 *)((u8 *)p->payload), (u8 *)buffer, length);

        #if ETH_PAD_SIZE
            pbuf_header(p, ETH_PAD_SIZE); /* reclaim the padding word */
        #endif
    }
    else
    {
        FE1000E_LWIP_PORT_E1000E_PRINT_E("error: pbuf alloc failed the alloc length is %d",length);
    }

    return p;
}

FError FE1000ELwipPortTx(FE1000ELwipPort *instance_p, void *tx_buf)
{
    FASSERT(instance_p != NULL);
    FASSERT(tx_buf != NULL);
	err_t errval = ERR_OK;
	struct pbuf *q;
    struct pbuf *p = tx_buf;
    FError ret;
	u32 bytes_left_to_copy = 0;
	FE1000ECtrl *e1000e_p = &instance_p->instance;

#if ETH_PAD_SIZE
  	pbuf_header(p, -ETH_PAD_SIZE); /* drop the padding word */
#endif

	for (q = p; q != NULL; q = q->next)
	{
		/* Get bytes in current lwIP buffer */
		bytes_left_to_copy = q->len;
        FE1000E_LWIP_PORT_E1000E_PRINT_D("bytes_left_to_copy = %d", bytes_left_to_copy);

		/* Copy the remaining bytes */
		memcpy(&e1000e_p->txb[e1000e_p->tx_ring.desc_idx], q->payload, bytes_left_to_copy);
        FE1000E_LWIP_PORT_E1000E_PRINT_D("memcpy is ok!!!");
    }

#if ETH_PAD_SIZE
	pbuf_header(p, ETH_PAD_SIZE); /* reclaim the padding word */
#endif

	ret = FE1000ESendFrame(e1000e_p, bytes_left_to_copy);

	if (ret != FE1000E_SUCCESS)
	{
		errval = ERR_USE;
		FE1000E_LWIP_PORT_E1000E_PRINT_I("error errval = ERR_USE; FE1000ESendFrame");
		goto error;
	}
    else
    {
        FE1000E_LWIP_PORT_E1000E_PRINT_I("FE1000ESendFrame is ok!!!");
    }
    
  
error:
	return errval;
}

FE1000ELwipPort * FE1000ELwipPortGetInstancePointer(u32 FE1000ELwipPortInstanceID)
{
    FASSERT(FE1000ELwipPortInstanceID < FE1000E_NUM);
    
    FE1000ELwipPort *instance_p;
    instance_p = &fe1000e_lwip_port_instance[FE1000ELwipPortInstanceID];
    return instance_p;
}


void FE1000ELwipPortStop(FE1000ELwipPort *instance_p)
{
    FASSERT(instance_p != NULL);

    /* close mac controler */
    FE1000EStop(&instance_p->instance);
}

void FE1000ELwipPortStart(FE1000ELwipPort *instance_p)
{
    FASSERT(instance_p != NULL);
    
    /* start mac */
    FE1000EStart(&instance_p->instance);
}


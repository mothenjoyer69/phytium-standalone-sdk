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
 * FilePath: fscmi_power.c
 * Created Date: 2025-02-11 14:48:58
 * Last Modified: 2025-02-26 15:01:17
 * Description:  This file is for
 * 
 * Modify History:
 *  Ver      Who        Date               Changes
 * -----  ----------  --------  ---------------------------------
 *  1.0    Liusm      2025-02-11 14:48:58  Create file
 */

#include "fscmi_power.h"
#include <string.h>
#include "fscmi.h"
#include "fscmi_base.h"
#include "fio.h"
#include "fdrivers_port.h"
#include "ftypes.h"
#include "fswap.h"
#include "fassert.h"

#define FSCMI_POWE_DEBUG_TAG "FSCMI_POWE"
#define FSCMI_POWE_ERROR(format, ...)   FT_DEBUG_PRINT_E(FSCMI_POWE_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSCMI_POWE_WARN(format, ...)   FT_DEBUG_PRINT_W(FSCMI_POWE_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSCMI_POWE_INFO(format, ...)    FT_DEBUG_PRINT_I(FSCMI_POWE_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSCMI_POWE_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FSCMI_POWE_DEBUG_TAG, format, ##__VA_ARGS__)

static struct FScmiTransferInfo *info;

static FError FScmiPowerGetVersion(FScmi *instance_p,u32 *rev_info)
{
    FError ret;
    
    if (info == NULL)
    {
        FSCMI_POWE_ERROR("Info data structure not found,please check initialization, protocol id is %d\n",SCMI_PROTOCOL_POWER);
        return FSCMI_ERROR_NULL_POINTER;
    }

    /* Prepare hdr packaging */
    ret = FScmiMessageInit(instance_p, POWER_VERSION_GET, SCMI_PROTOCOL_POWER, 0, sizeof(*rev_info),info->tx.buf);

    if(ret != FT_SUCCESS)
    {
        FSCMI_POWE_ERROR("Prepare hdr packaging is error ,protocol id is %d\n",SCMI_PROTOCOL_POWER);
        return ret;
    }

    ret = FScmiDoTransport(instance_p, info, SCMI_PROTOCOL_POWER, FALSE);
    if(ret != FT_SUCCESS)
    {
        FSCMI_POWE_ERROR("Transport package error,protocol id is %d\n",SCMI_PROTOCOL_POWER);
        return ret;
    }

    /* Fill in the obtained parameters */
    *rev_info = *(u32 *)info->rx.buf;

    return FT_SUCCESS;
}

static FError FScmiPowerAttributesGet(FScmi *instance_p,struct FScmiPowerInfo *pinfo)
{
    FError ret;
    struct FScmiMsgRespPowerAttributes *attr;

    if (info == NULL)
    {
        FSCMI_POWE_ERROR("Info data structure not found,please check initialization, protocol id is %d\n",SCMI_PROTOCOL_POWER);
        return FSCMI_ERROR_NULL_POINTER;
    }
    /* Prepare hdr packaging */
    ret = FScmiMessageInit(instance_p, POWER_ATTRIBUTES_GET, SCMI_PROTOCOL_POWER, 0, sizeof(*attr),info->tx.buf);
    if(ret != FT_SUCCESS)
    {
        FSCMI_POWE_ERROR("Prepare hdr packaging is error ,protocol id is %d\n",SCMI_PROTOCOL_POWER);
        return ret;
    }

    attr = (struct FScmiMsgRespPowerAttributes *)info->rx.buf;

    ret = FScmiDoTransport(instance_p, info, SCMI_PROTOCOL_POWER, FALSE);
    if(ret != FT_SUCCESS)
    {
        FSCMI_POWE_ERROR("Transport package error,protocol id is %d\n",SCMI_PROTOCOL_POWER);
        return ret;
    }

    pinfo->num_domains = attr->num_domains;
    pinfo->stats_addr = (u32)attr->stats_addr_low | ((u64)(attr->stats_addr_high) << 32);
    pinfo->stats_size = attr->stats_size;

    return FT_SUCCESS;
}

static FError FScmiPowerDomainAttributesGet(FScmi *instance_p, u32 domain, struct FPowerDomInfo *dom_info)
{
    FError ret;
    struct FScmiMsgRespPowerDomainAttributes *attr;

    if (info == NULL)
    {
        FSCMI_POWE_ERROR("Info data structure not found,please check initialization, protocol id is %d\n",SCMI_PROTOCOL_POWER);
        return FSCMI_ERROR_NULL_POINTER;
    }

    /* Prepare hdr packaging */
    ret = FScmiMessageInit(instance_p, POWER_DOMAIN_ATTRIBUTES_GET, SCMI_PROTOCOL_POWER, sizeof(domain), sizeof(*attr),info->tx.buf);
    if(ret != FT_SUCCESS)
    {
        FSCMI_POWE_ERROR("Prepare hdr packaging is error ,protocol id is %d\n",SCMI_PROTOCOL_POWER);
        return ret;
    }

    *(u32 *)info->tx.buf = domain;
    attr = (struct FScmiMsgRespPowerDomainAttributes *)info->rx.buf;

    ret = FScmiDoTransport(instance_p, info, SCMI_PROTOCOL_POWER, FALSE);
    if(ret != FT_SUCCESS)
    {
        FSCMI_POWE_ERROR("Transport package error,protocol id is %d\n",SCMI_PROTOCOL_POWER);
        return ret;
    }

    u32 flags = attr->flags;
    
    if(SUPPORTS_STATE_CHANGE_NOTIFY(flags))
    {
        dom_info->state_change_notify = TRUE;
    }
    else
    {
        dom_info->state_change_notify = FALSE;
    }

    if(SUPPORTS_STATE_ASYN(flags))
    {
        dom_info->state_asyn = TRUE;
    }
    else
    {
        dom_info->state_asyn = FALSE;
    }   
	if(SUPPORTS_STATE_SYN(flags))
    {
        dom_info->state_syn = TRUE;
    }
    else
    {
        dom_info->state_syn = FALSE;
    }
	if(SUPPORTS_STATE_CHANGE_REQ_NOTIFY(flags))
    {
        dom_info->state_change_req_notify = TRUE;
    }
    else
    {
        dom_info->state_change_req_notify = FALSE;
    }
    FSCMI_POWE_INFO("[n,a,s,c]===> [%d, %d, %d, %d] \n",dom_info->state_change_notify,dom_info->state_asyn,dom_info->state_syn,dom_info->state_change_req_notify);

	strlcpy(dom_info->name, attr->name, FSCMI_MAX_STR_SIZE);
    
    return FT_SUCCESS;
}


FError FScmiPowerStateSet(FScmi *instance_p,u32 asyn, u32 domain, u32 state)
{
    FError ret;
    struct FScmiPowerSetState *setState;

    if (info == NULL)
    {
        FSCMI_POWE_ERROR("Info data structure not found,please check initialization, protocol id is %d\n",SCMI_PROTOCOL_POWER);
        return FSCMI_ERROR_NULL_POINTER;
    }

    /* Prepare hdr packaging */
    ret = FScmiMessageInit(instance_p, POWER_STATE_SET, SCMI_PROTOCOL_POWER, sizeof(*setState), 0,info->tx.buf);
    if(ret != FT_SUCCESS)
    {
        FSCMI_POWE_ERROR("Prepare hdr packaging is error ,protocol id is %d\n",SCMI_PROTOCOL_POWER);
        return ret;
    }

    setState = (struct FScmiPowerSetState *)info->tx.buf;
	
	setState->flag = POWER_FLAG_ASYNC(asyn);
    setState->domain = domain;
	if(state == POWER_ON)
	    setState->state = BIT(30) | POWER_STATE(POWER_STATE_ON);
    else
		setState->state = BIT(30) | POWER_STATE(POWER_STATE_OFF);
	
    ret = FScmiDoTransport(instance_p, info, SCMI_PROTOCOL_POWER, FALSE);
    if(ret != FT_SUCCESS)
    {
        FSCMI_POWE_ERROR("Transport package error,protocol id is %d\n",SCMI_PROTOCOL_POWER);
        return ret;
    }

    FSCMI_POWE_INFO("FScmiPowerStateSet flag:%d, domain:%d power state:%x .\n",setState->flag,setState->domain,setState->state);
    return FT_SUCCESS;
}

FError FScmiPowerStateGet(FScmi *instance_p, u32 domain, u32 *state)
{
    FError ret;
	u32 powerState;

    if (info == NULL)
    {
        FSCMI_POWE_ERROR("Info data structure not found,please check initialization, protocol id is %d\n",SCMI_PROTOCOL_POWER);
        return FSCMI_ERROR_NULL_POINTER;
    }

    /* Prepare hdr packaging */
    ret = FScmiMessageInit(instance_p, POWER_STATE_GET, SCMI_PROTOCOL_POWER, sizeof(u32), sizeof(u32), info->tx.buf);
    if(ret != FT_SUCCESS)
    {
        FSCMI_POWE_ERROR("Prepare hdr packaging is error ,protocol id is %d\n",SCMI_PROTOCOL_POWER);
        return ret;
    }

    *(u32 *)info->tx.buf = domain;
    
    ret = FScmiDoTransport(instance_p, info, SCMI_PROTOCOL_POWER, FALSE);
    if(ret != FT_SUCCESS)
    {
        FSCMI_POWE_ERROR("Transport package error,protocol id is %d\n",SCMI_PROTOCOL_POWER);
        return ret;
    }
	
	powerState = *(u32 *)info->rx.buf;

	// if(POWER_STATE(powerState) == POWER_STATE_ON)
	// 	*state = POWER_ON;
	// else
	// 	*state = POWER_OFF;
    *state = POWER_STATE(powerState);
    FSCMI_POWE_INFO("FScmiPowerStateGet domain:%d, powerState:0x%x.\n", domain, powerState);
    return FT_SUCCESS;
}

/**
 * @name: FScmiPowerInit
 * @msg: Power protocol initialization
 * @return {FError}             返回值
 * @param {FScmi} *instance_p   scmi协议实例
 * @param {boolean} poll_completion  是否轮询完成
 */
FError FScmiPowerInit(FScmi *instance_p, boolean poll_completion)
{
    FError ret;
    struct FScmiPowerInfo *pinfo;
    pinfo = &instance_p->power;
    u32 i = 0;

    info = FScmiGetInfo(instance_p, SCMI_PROTOCOL_POWER);
    if (info == NULL)
    {
        FSCMI_POWE_ERROR("Info data structure not found ,protocol id is %d\n",SCMI_PROTOCOL_POWER);
        return FSCMI_ERROR_NULL_POINTER;
    }
    info->poll_completion = poll_completion;
    
    ret = FScmiPowerGetVersion(instance_p,&instance_p->power.version);
    if(ret != FT_SUCCESS)
    {
        FSCMI_POWE_ERROR("Can't get version,please check mem_address or chan_id.Error code:0x%x.\n",ret);
        return FSCMI_ERROR_REQUEST;
    }
    instance_p->power.major_ver = (instance_p->power.version >> 16);
    instance_p->power.minor_ver = ((instance_p->power.version & 0xffff)>>12);
	FSCMI_POWE_INFO("Power Version %d.%d\n",instance_p->power.major_ver, instance_p->power.minor_ver);

	ret = FScmiPowerAttributesGet(instance_p, pinfo);
    if(ret != FT_SUCCESS)
    {
        FSCMI_POWE_ERROR("Can't get version,please check mem_address or chan_id.Error code:0x%x.\n",ret);
        return FSCMI_ERROR_REQUEST;
    }

    FSCMI_POWE_INFO("Number of power domains :%d.\n", instance_p->power.num_domains);
    for (i = 0; i < pinfo->num_domains; i++)
    {
        struct FPowerDomInfo *dom = pinfo->dom_info + i;
        
        ret = FScmiPowerDomainAttributesGet(instance_p, i, dom);
        if (ret != FT_SUCCESS)
        {
            FSCMI_POWE_ERROR("Can't get version,please check mem_address or chan_id.Error code:0x%x.\n",ret);
            return FSCMI_ERROR_REQUEST;
        }
        
        FSCMI_POWE_INFO("SCMI power domain %d    name:%s\n", i, dom->name);
    }
    
    return FT_SUCCESS;
}

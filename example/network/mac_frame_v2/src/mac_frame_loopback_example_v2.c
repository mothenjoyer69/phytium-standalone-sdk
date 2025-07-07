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
 * FilePath: mac_frame_loopback_example_v2.c
 * Created Date: 2025-07-03 11:29:05
 * Last Modified: 2025-07-03 11:01:50
 * Description:  This file is for mac frame loopback example v2 function implementation.
 * 
 * Modify History:
 *  Ver      Who         Date               Changes
 * -----  ----------   --------     ---------------------------------
 *  1.0   huangjin     2025/07/03    first release
 */

#include <string.h>
#include <stdio.h>
#include "strto.h"
#include "sdkconfig.h"
#include "ftypes.h"
#include "fassert.h"
#include "fparameters.h"
#ifndef SDK_CONFIG_H__
    #error "Please include sdkconfig.h first"
#endif

#include "fxmac_msg.h"
#include "fxmac_msg_phy.h"
#include "fcpu_info.h"
#include "finterrupt.h"
#include "fcache.h"
#include "fdebug.h"
#include "fswap.h"
#include "malloc.h"
#include "fsleep.h"

#include "fxmac_msg_common.h"
#include "eth_ieee_reg.h"

// #include "yt/phy_yt.h"

#define FXMAC_MSG_TEST_DEBUG_TAG "FXMAC_MSG_LOOP"
#define FXMAC_TEST_DEBUG(format, ...)    FT_DEBUG_PRINT_D(FXMAC_MSG_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define FXMAC_TEST_INFO(format, ...)     FT_DEBUG_PRINT_I(FXMAC_MSG_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define FXMAC_TEST_WARN(format, ...)     FT_DEBUG_PRINT_W(FXMAC_MSG_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define FXMAC_TEST_ERROR(format, ...)    FT_DEBUG_PRINT_E(FXMAC_MSG_TEST_DEBUG_TAG, format, ##__VA_ARGS__)

#define FXMAC_MTU             1500U	    /* 以太网帧的最大MTU大小 */
#define FXMAC_MTU_JUMBO       10240U	/* jumbo帧的最大MTU大小 */
#define FXMAC_HDR_SIZE        14U	    /* 以太网帧头大小 */
#define FXMAC_HDR_VLAN_SIZE   18U	    /* VLAN的以太网帧头大小 */
#define FXMAC_TRL_SIZE        4U	    /* 以太网帧尾的大小(FCS) */
#define FXMAC_MAX_FRAME_SIZE             (FXMAC_MTU + FXMAC_HDR_SIZE + FXMAC_TRL_SIZE)
#define FXMAC_MAX_VLAN_FRAME_SIZE        (FXMAC_MTU + FXMAC_HDR_SIZE + FXMAC_HDR_VLAN_SIZE + FXMAC_TRL_SIZE)
#define FXMAC_MAX_VLAN_FRAME_SIZE_JUMBO  (FXMAC_MTU_JUMBO + FXMAC_HDR_SIZE + FXMAC_HDR_VLAN_SIZE + FXMAC_TRL_SIZE)
#define RX_BD_SPACE_OFFSET  0x00000  /* 接收描述符空间起始偏移量 */ 
#define TX_BD_SPACE_OFFSET  0x10000  /* 发送描述符空间起始偏移量 */
#define DATA_SIZE            256U    /* 测试数据大小 */

#define FXMAC_MSG_MAX_RXBD 128U /* Size of RX buffer descriptor queues */
#define FXMAC_MSG_MAX_TXBD 128U /* Size of TX buffer descriptor queues */

#if defined __aarch64__
#define FXMAC_MSG_BD_ALIGNMENT 64U /* Minimum buffer descriptor alignment on the local bus */
u8 bd_space[0x200000] __attribute__ ((aligned (0x200000)));
#else
#define FXMAC_MSG_BD_ALIGNMENT 4U /* Minimum buffer descriptor alignment on the local bus */
u8 bd_space[0x100000] __attribute__ ((aligned (0x100000)));
#endif

/* 板卡的MAC地址 */
char BoardMAC[] = {0x98, 0x0e, 0x24, 0x00, 0x11, 0x0};

typedef char EthernetFrame[FXMAC_MAX_VLAN_FRAME_SIZE] __attribute__ ((aligned(64)));

EthernetFrame TxFrame;		/* 发送缓冲区 */
EthernetFrame RxFrame;		/* 接收缓冲区 */

u8 *RxBdSpacePtr;
u8 *TxBdSpacePtr;

/* 由回调函数递增的计数器 */
volatile s32 FramesRx;		/* 已接受帧 */
volatile s32 FramesTx;		/* 已发送帧 */
volatile s32 DeviceErrors;	/* 在设备中检测到的错误数 */

#define FXMAC_MSG_BD_TO_INDEX(ringptr, bdptr) (((uintptr)bdptr - (uintptr)(ringptr)->base_bd_addr) / (ringptr)->separation)

FError PhyYtSetLoopBackV2(void *instance_p, u32 phy_addr)
{
    FError status;
    u16 phy_reg0 = 0;

    phy_reg0 = FXmacMsgMdioDataReadC22(instance_p, phy_addr, 0);
    FXMAC_TEST_DEBUG("Phy reg 0 is 0x%x", phy_reg0);

    /* Enable loopback */
    phy_reg0 |= PHY_CONTROL_LOOPBACK_MASK;
    status = FXmacMsgMdioDataWriteC22(instance_p, phy_addr, 0, phy_reg0);

    phy_reg0 = FXmacMsgMdioDataReadC22(instance_p, phy_addr, 0);
    FXMAC_TEST_DEBUG("Phy reg 0 is 0x%x", phy_reg0);

    return FT_SUCCESS;
}

/* 清理接收缓存 */
static void FXmacMsgUtilFrameMemClear(EthernetFrame *FramePtr)
{
	u32 *Data32Ptr = (u32 *) FramePtr;
	u32 WordsLeft = sizeof(EthernetFrame) / sizeof(u32);

	while (WordsLeft--)
    {
		*Data32Ptr++ = 0xDEADBEEF;
	}
}

/* 验证数据 */
static int FXmacMsgUtilFrameVerify(EthernetFrame *CheckFrame, EthernetFrame *ActualFrame)
{
	char *CheckPtr = (char *) CheckFrame;
	char *ActualPtr = (char *) ActualFrame;
	u16 BytesLeft;
	u16 Counter;
	u32 Index;

	/* 比较头部 */
	for (Index = 0; Index < FXMAC_HDR_SIZE; Index++)
    {
		if (CheckPtr[Index] != ActualPtr[Index])
        {
			return FXMAC_MSG_ERR_GENERAL;
		}
	}

	/* 获取有效载荷的长度 */
	BytesLeft = *(u16 *) &ActualPtr[12];

	/* 大端转化为小端 */
    BytesLeft = be16_to_cpu(BytesLeft);
    
	/* 验证有效载荷数据 */
	Counter = 0;
	ActualPtr = &ActualPtr[14];

	/* 检查8位递增模式 */
	while (BytesLeft && (Counter < 256))
    {
		if (*ActualPtr++ != (char) Counter++)
        {
			return FXMAC_MSG_ERR_GENERAL;
		}
		BytesLeft--;
	}

	/* 检查16位递增模式 */
	while (BytesLeft)
    {
		if (*ActualPtr++ != (char) (Counter >> 8))  /* 高位 */
        {	
			return FXMAC_MSG_ERR_GENERAL;
		}

		BytesLeft--;

		if (!BytesLeft)
        {
			break;
		}

		if (*ActualPtr++ != (char) Counter++)   /* 低位 */
        {	
			return FXMAC_MSG_ERR_GENERAL;
		}

		BytesLeft--;
	}

	return FT_SUCCESS;
}

/* 封装目的地址、源地址 */
static void FXmacMsgUtilFrameHdrFormatMAC(EthernetFrame *FramePtr, char *DestAddr)
{
	char *Frame = (char *) FramePtr;
	char *SourceAddress = BoardMAC;
	s32 Index;

	/* 目的地址 */
	for (Index = 0; Index < FXMAC_MSG_MAC_ADDR_SIZE; Index++)
    {
		*Frame++ = *DestAddr++;
	}

	/* 源地址 */
	for (Index = 0; Index < FXMAC_MSG_MAC_ADDR_SIZE; Index++)
    {
		*Frame++ = *SourceAddress++;
	}
}

/* 封装类型字段/长度字段 */
static void FXmacMsgUtilFrameHdrFormatType(EthernetFrame *FramePtr, u16 FrameType)
{
	char *Frame = (char *) FramePtr;

	/* 递增到类型字段 */
	Frame = Frame + 12;

	/* 小端转化到大端 */
    FrameType = be16_to_cpu(FrameType);

	/* 设置类型/长度字段 */
	*(u16 *) Frame = FrameType;
}

/* 封装数据 */
static void FXmacMsgUtilFrameSetPayloadData(EthernetFrame *FramePtr, u32 PayloadSize)
{
	u32 BytesLeft = PayloadSize;
	u8 *Frame;
	u16 Counter = 0;

	/* 将帧指针设置为有效载荷区域的开始 */
	Frame = (u8 *) FramePtr + FXMAC_HDR_SIZE;

	/* 数据插入8位递增模式 */
	while (BytesLeft && (Counter < 256))
    {
		*Frame++ = (u8) Counter++;
		BytesLeft--;
	}

	/* 数据切换到16位递增模式 */
	while (BytesLeft)
    {
		*Frame++ = (u8) (Counter >> 8);	/* 高位8位 */
		BytesLeft--;

		if (!BytesLeft)
        {
			break;
		}

		*Frame++ = (u8) Counter++;	/* 低位8位 */
		BytesLeft--;
	}
}

/* 单帧传输示例 */
static int FXmacMsgDmaSingleFrameIntrExample(FXmacMsgCtrl *xmac_p)
{
    FError ret = FT_SUCCESS;
	u32 PayloadSize = DATA_SIZE;
	u32 NumRxBuf = 0;
	u32 RxFrLen;
	FXmacMsgBd *BdTxPtr;
	FXmacMsgBd *BdRxPtr; 
    u32 TxFrameLength;
    int timeout = 100;
    u32 bdindex = 0;
    
    /* 清零回调函数共享的变量 */
    FramesRx = 0;
	FramesTx = 0;
	DeviceErrors = 0;

    /* 计算帧长(不包括帧校验序列FCS) */
    TxFrameLength = FXMAC_HDR_SIZE + PayloadSize;

    /* 设置要传输的数据包(封包) */
    FXmacMsgUtilFrameHdrFormatMAC(&TxFrame, BoardMAC);
    FXmacMsgUtilFrameHdrFormatType(&TxFrame, PayloadSize);
	FXmacMsgUtilFrameSetPayloadData(&TxFrame, PayloadSize);
    printf("TxFrame:\r\n");
    FtDumpHexByte(((u8 *)(&TxFrame) + FXMAC_HDR_SIZE), DATA_SIZE);

    FCacheDCacheFlushRange((uintptr)&TxFrame, sizeof(EthernetFrame));

    /* 清除接收报文内存区 */
	FXmacMsgUtilFrameMemClear(&RxFrame);
    FCacheDCacheFlushRange((uintptr)&RxFrame, sizeof(EthernetFrame));

    /* 分配RXBD */
    ret = FXmacMsgBdRingAlloc(&(xmac_p->rx_bd_queue.bdring), 1, &BdRxPtr);
    if (ret != FT_SUCCESS)
    {
        printf("Error allocating RxBD\r\n");
        return FXMAC_MSG_ERR_GENERAL;
    }
	/* 为最后一个RxBD标记 wrap 字段。设置缓冲区地址到关联的BD */  
    FXMAC_MSG_BD_SET_ADDRESS_RX(BdRxPtr, (uintptr)&RxFrame);
	/* 排队到硬件 */
    ret = FXmacMsgBdRingToHw(&(xmac_p->rx_bd_queue.bdring), 1, BdRxPtr);
    if (ret != FT_SUCCESS)
    {
        printf("Error: committing RxBD to HW\r\n");
        return FXMAC_MSG_ERR_GENERAL;
    }

    /* 分配、设置和排队1个TXBD。第一个BD将描述TxFrame的前32个字节，其余的BD将描述帧的其余部分 */
    /* 下面的函数将分配1个相邻的BD, BdTxPtr 被设置为先导BD */
    ret = FXmacMsgBdRingAlloc(&(xmac_p->tx_bd_queue.bdring), 1, &BdTxPtr);
    if (ret != FT_SUCCESS)
    {
		printf("Error allocating TxBD\r\n");
		return FXMAC_MSG_ERR_GENERAL;
	}
    /* 设置第一个BD */
    FXMAC_MSG_BD_SET_ADDRESS_TX(BdTxPtr, (uintptr)&TxFrame);
    FXMAC_MSG_BD_SET_LENGTH(BdTxPtr, TxFrameLength);
	FXMAC_MSG_BD_CLEAR_TX_USED(BdTxPtr);
	FXMAC_MSG_BD_SET_LAST(BdTxPtr);
    /* 获取最后可用描述符的下一位编号 */
    bdindex = FXMAC_MSG_BD_TO_INDEX(&(xmac_p->tx_bd_queue.bdring), &BdTxPtr);
	/* 排队到硬件 */
    ret = FXmacMsgBdRingToHw(&(xmac_p->tx_bd_queue.bdring), 1, BdTxPtr);
    if (ret != FT_SUCCESS)
    {
        printf("Error committing TxBD to HW\r\n");
        return FXMAC_MSG_ERR_GENERAL;
    } 
    FCacheDCacheFlushRange((uintptr)BdTxPtr, 64);

    /* 设置队列指针 */
    FXmacMsgSetQueuePtr(xmac_p, xmac_p->tx_bd_queue.bdring.phys_base_addr, 0, (u16)FXMAC_MSG_SEND);
    FXmacMsgSetQueuePtr(xmac_p, xmac_p->rx_bd_queue.bdring.phys_base_addr, 0, (u16)FXMAC_MSG_RECV);

    /* 使能以太网控制器 */
    FXmacMsgStart(xmac_p);

    /* 开始传输 */
    DSB();
    FXMAC_MSG_WRITE(xmac_p, FXMAC_MSG_TX_PTR(0), bdindex);

    /* 等待传输完成 */  
    while ((!FramesTx) && (timeout > 0) )
    {
		timeout--;
		fsleep_millisec(100);
    }
	if(timeout <= 0)
	{
		printf("Timeout waiting for Tx completion\r\n");
		return FXMAC_MSG_ERR_GENERAL;
	}

    /* 现在已经发送了帧，对TXBD进行后处理。因为我们只提交了1个到硬件，那么应该只有1个准备后处理 */
    if ( FXmacMsgBdRingFromHwTx(&(xmac_p->tx_bd_queue.bdring), 1, &BdTxPtr) == 0 )
    {
		printf("TxBDs were not ready for post processing\r\n");
		return FXMAC_MSG_ERR_GENERAL;
    }

    /* 检查TXBD */   
    /* 检查的是DMA异常位。但这也会被错误处理程序捕获。所以我们把这些BD返回给空闲列表 */
	ret = FXmacMsgBdRingFree(&(xmac_p->tx_bd_queue.bdring), 1, BdTxPtr);
	if (ret != FT_SUCCESS)
    {
		printf("Error freeing up TxBDs\r\n");
		return FXMAC_MSG_ERR_GENERAL;
	} 

	/* 等待Rx指示 */
    while ((!FramesRx) && (timeout > 0) )
    {
		timeout--;
		fsleep_millisec(100);
    }
	if(timeout <= 0)
	{
		printf("Timeout waiting for Rx indication\r\n");
		return FXMAC_MSG_ERR_GENERAL;
	}

    /* 现在mac帧已经收到，后处理我们的RxBD。既然我们已经提交给硬件，那么应该只有1个准备后处理 */     
	NumRxBuf = FXmacMsgBdRingFromHwRx(&(xmac_p->rx_bd_queue.bdring), 1, &BdRxPtr);
	if (0 == NumRxBuf)
    {
		printf("RxBD was not ready for post processing\r\n");
		return FXMAC_MSG_ERR_GENERAL;
	}

    /* 无设备状态可检查。如果存在DMA错误，则应该将其报告给错误处理程序。检查接收长度和发送长度，然后验证数据 */
    /* 验证接收数据的长度 */
    RxFrLen = FXMAC_MSG_BD_GET_LENGTH(BdRxPtr);
	if (RxFrLen != TxFrameLength)
    {
		printf("Length mismatch\r\n");
		return FXMAC_MSG_ERR_GENERAL;
	}  
    else
    {
        printf("Length match\r\n");
    }
         
    /* 验证接收数据 */    
	if (FXmacMsgUtilFrameVerify(&TxFrame, &RxFrame) != 0)
    {
		printf("Data mismatch\r\n");
		return FXMAC_MSG_ERR_GENERAL;
	} 
    else
    {
        printf("Data match\r\n");
        printf("RxFrame:\r\n");
        FtDumpHexByte(((u8 *)(&RxFrame) + FXMAC_HDR_SIZE), DATA_SIZE);
    }
         

    /* 将RXBD返回到通道以供以后分配。释放我们刚刚处理过的数字 */
	ret = FXmacMsgBdRingFree(&(xmac_p->rx_bd_queue.bdring), NumRxBuf, BdRxPtr);
	if (ret != FT_SUCCESS)
    {
		printf("Error freeing up RxBDs\r\n");
		return FXMAC_MSG_ERR_GENERAL;
	}

    /* 完成这个例子。如果一切正常，那么所有的TXBD和RXBD都可以自由分配。停止设备 */
    FXmacMsgStop(xmac_p);

    return FT_SUCCESS;
}

static void FXmacMsgTotalIntrHandler(s32 vector, void *args)
{
    FXMAC_TEST_DEBUG("FXmacMsgTotalIntrHandler is here");
    FXmacMsgIntrHandler(vector, args);
}

static void FXmacMsgSendHandler(void *arg)
{
    FXmacMsgCtrl *xmac_p;
    FXmacMsgBdRing *txringptr;
    u32 regval;

    FXMAC_TEST_DEBUG("FXmacMsgSendHandler is here !!!");

    xmac_p = (FXmacMsgCtrl *)arg;
    txringptr = &(xmac_p->tx_bd_queue.bdring);

    /* 禁用传输相关中断 */
    FXmacMsgDisableIrq(xmac_p, 0, FXMAC_MSG_INT_TX_COMPLETE);
    FramesTx++;
}

static void FXmacMsgRecvIsrHandler(void *arg)
{
    FASSERT(arg != NULL);
    FXmacMsgCtrl *xmac_p = (FXmacMsgCtrl *)arg;

    FXMAC_TEST_DEBUG("FXmacMsgRecvIsrHandler is here !!!");

    FXmacMsgDisableIrq(xmac_p, 0, FXMAC_MSG_INT_RX_COMPLETE);
    FramesRx++;
    FCacheDCacheInvalidateRange((uintptr)&RxFrame, sizeof(EthernetFrame));
}

static void FXmacMsgLinkChangeHandler(void *arg)
{
    u32 ctrl;
    u32 link, link_status;

    FXmacMsgCtrl *xmac_p = (FXmacMsgCtrl *)arg;

    if (xmac_p->config.interface == FXMAC_MSG_PHY_INTERFACE_MODE_SGMII)
    {
        printf("xmac_p->mac_regs is %p\r\n", xmac_p->mac_regs);
        ctrl = FXMAC_MSG_READ(xmac_p, FXMAC_MSG_PCS_AN_LP);
        link = (ctrl & BIT(FXMAC_MSG_PCS_LINK_PARTNER_NEXT_PAGE_INDEX)) >> FXMAC_MSG_PCS_LINK_PARTNER_NEXT_PAGE_INDEX;

        switch (link)
        {
        case 0:
            printf("link status is down\r\n");
            link_status = FXMAC_MSG_LINKDOWN;
            break;
        case 1:
            printf("link status is up\r\n");
            link_status = FXMAC_MSG_LINKUP;
            break;
        default:
            printf("link status is error 0x%x\r\n", link);
            return;
        }

        if (link_status == FXMAC_MSG_LINKUP)
        {
            if (link_status != xmac_p->link_status)
            {
                xmac_p->link_status = FXMAC_MSG_NEGOTIATING;
                printf("need NEGOTIATING\r\n");
            }
        }
        else
        {
            xmac_p->link_status = FXMAC_MSG_LINKDOWN;
        }
    }
}

static void FXmacMsgRestartHandler(void *arg)
{
    FXmacMsgCtrl *xmac_p = (FXmacMsgCtrl *)arg;
    FXMAC_TEST_DEBUG("FXmacMsgRestartHandler is here !!!");
}

/* 初始化中断 */
static void FXmacMsgSetupIsr(FXmacMsgCtrl *instance_p)
{
    u32 cpu_id;

    GetCpuId(&cpu_id);
    InterruptSetTargetCpus(instance_p->config.queue_irq_num[0], cpu_id);
    /* 设置回调函数 */
    FXmacMsgSetHandler(instance_p, FXMAC_MSG_HANDLER_DMASEND, FXmacMsgSendHandler, instance_p);
    FXmacMsgSetHandler(instance_p, FXMAC_MSG_HANDLER_DMARECV, FXmacMsgRecvIsrHandler, instance_p);
    FXmacMsgSetHandler(instance_p, FXMAC_MSG_HANDLER_LINKCHANGE, FXmacMsgLinkChangeHandler, instance_p);
    FXmacMsgSetHandler(instance_p, FXMAC_MSG_HANDLER_RESTART, FXmacMsgRestartHandler, instance_p);

    InterruptSetPriority(instance_p->config.queue_irq_num[0], IRQ_PRIORITY_VALUE_12);
    InterruptInstall(instance_p->config.queue_irq_num[0], FXmacMsgTotalIntrHandler, instance_p, "fxmac_msg");
    InterruptUmask(instance_p->config.queue_irq_num[0]);
}

int FXmacMsgDmaIntrLoopbackExample(void)
{
    FError ret = FT_SUCCESS;
    FXmacMsgConfig *mac_config_p;
    FXmacMsgCtrl *xmac_p;
    FXmacMsgBd BdTemplate;
    u32 cpu_id;

    /* 申请内存 */
    xmac_p = (FXmacMsgCtrl *)malloc(sizeof(FXmacMsgCtrl));
    if (xmac_p == NULL)
    {
        printf("xmac_p init: out of memory\r\n");
        ret = ERR_GENERAL;
        goto exit;
    }

    /* 获取FXMAC V2驱动的默认配置参数 */
    mac_config_p = (FXmacMsgConfig *)FXmacMsgLookupConfig(0);
    if (mac_config_p == NULL)
    {
        printf("FXmacMsgLookupConfig is error , instance_id is %d\r\n", 0);
        ret = ERR_GENERAL;
        goto exit;
    }

    /* 初始化XMAC V2实例 */
    ret = FXmacMsgCfgInitialize(xmac_p, mac_config_p);
    if (ret != FT_SUCCESS)
    {
        printf("In %s:FXmac V2 Configuration Failed\r\n", __func__);
        goto exit;
    }

    /* 初始化V2 MSG消息队列 */
    FXmacMsgInitRing(xmac_p);

    /* 获取配置参数 */
    FXmacMsgGetFeatureAll(xmac_p);

    /* 硬件重置 */
    FXmacMsgResetHw(xmac_p);

    /* 初始化硬件 */
    FXmacMsgInitHw(xmac_p, (void *)(BoardMAC));

    /* 初始化PHY */
    if(xmac_p->config.interface != FXMAC_MSG_PHY_INTERFACE_MODE_USXGMII)
    {
        /* 非自协商模式 */
        ret = FXmacMsgPhyInit(xmac_p, FXMAC_MSG_SPEED_100, FXMAC_MSG_PHY_MODE_FULLDUPLEX, FXMAC_MSG_PHY_AUTONEGOTIATION_DISABLE, FXMAC_MSG_PHY_RESET_ENABLE);
        if (ret != FT_SUCCESS)
        {
            printf("FXmacMsgPhyInit is error\r\n");
            goto exit;
        }
    }

    /* 初始化接口 */
    FXmacMsgInterfaceConfig(xmac_p, 0);

    /* 分配Rx BD和Tx BD空间 */
	RxBdSpacePtr = &(bd_space[RX_BD_SPACE_OFFSET]);
	TxBdSpacePtr = &(bd_space[TX_BD_SPACE_OFFSET]);

    /* 设置RxBD空间 */
    FXMAC_MSG_BD_CLEAR(&BdTemplate);
    /* 创建RxBD环 */
	ret = FXmacMsgBdRingCreate(&(xmac_p->rx_bd_queue.bdring),
				      (uintptr) RxBdSpacePtr,
				      (uintptr) RxBdSpacePtr,
				      FXMAC_MSG_BD_ALIGNMENT,
				      FXMAC_MSG_MAX_RXBD);
	if (ret != FT_SUCCESS)
    {
        printf("FXmacMsgBdRingCreate RxBd is error , instance_id is %d\r\n", 0);
        ret = ERR_GENERAL;
        goto exit;
	}
    /* 复制RxBD模板到RxBD链表 */
    ret = FXmacMsgBdRingClone(&(xmac_p->rx_bd_queue.bdring), &BdTemplate, FXMAC_MSG_RECV);
    if (ret != FT_SUCCESS)
    {
        printf("Error initializing RxBD space\r\n");
        ret = ERR_GENERAL;
        goto exit;
    }

    /* 设置TxBD空间 */
    FXMAC_MSG_BD_CLEAR(&BdTemplate);
    /* 设置USED属性 */
    FXMAC_MSG_BD_SET_STATUS(&BdTemplate, FXMAC_MSG_TXBUF_USED_MASK);
    /* 创建TxBD环 */
	ret = FXmacMsgBdRingCreate(&(xmac_p->tx_bd_queue.bdring),
				      (uintptr) TxBdSpacePtr,
				      (uintptr) TxBdSpacePtr,
				      FXMAC_MSG_BD_ALIGNMENT,
				      FXMAC_MSG_MAX_TXBD);
	if (ret != FT_SUCCESS)
    {
        printf("FXmacMsgBdRingCreate TxBd is error , instance_id is %d\r\n", 0);
        ret = ERR_GENERAL;
        goto exit;
	}
    /* 复制TxBD模板到TxBD链表 */
    ret = FXmacMsgBdRingClone(&(xmac_p->tx_bd_queue.bdring), &BdTemplate, FXMAC_MSG_SEND);
    if (ret != FT_SUCCESS)
    {
        printf("Error initializing TxBD space\r\n");
        ret = ERR_GENERAL;
        goto exit;
    }   

    /* 设置 phy loopback */ 
    ret = PhyYtSetLoopBackV2((void *)xmac_p, xmac_p->phy_address);
	if (ret != FT_SUCCESS)
    {
        printf("Set phy loopback error , instance_id is %d\r\n", 0);
        ret = ERR_GENERAL;
        goto exit;
	}
    else
    {
        printf("Set phy loopback success , instance_id is %d\r\n", 0);
    }
        

    /* 初始化中断 */
    FXmacMsgSetupIsr(xmac_p);

    printf("Network setup successful.\n");

	/* 运行FXMAC DMA单帧中断示例 */
	ret = FXmacMsgDmaSingleFrameIntrExample(xmac_p);
	if (ret != FT_SUCCESS)
    {
        ret = ERR_GENERAL;
        goto exit;
	}

    /* 去初始化中断 */
    InterruptMask(xmac_p->config.queue_irq_num[0]);   

    /* 停止以太网控制器 */
    FXmacMsgStop(xmac_p);

    /* 释放内存 */
    free(xmac_p);

exit:
    if (ret == FT_SUCCESS)
    {
        printf("%s@%d: FXmacMsgCtrl mac frame loopback example V2 [success].\r\n", __func__, __LINE__);
        return 0;
    }
    else
    {
        printf("%s@%d: FXmacMsgCtrl mac frame loopback example V2 [failure].\r\n", __func__, __LINE__);
        return 1;
    }
}

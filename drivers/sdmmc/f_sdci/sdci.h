/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-08-04 17:14:40
 * @LastEditTime: 2021-08-09 16:27:26
 * @Description:  This files is for sdci user function definition
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   Zhugengyu   2021/8/6    init
 */
#ifndef BSP_DRIVERS_F_SDCI_H
#define BSP_DRIVERS_F_SDCI_H

#ifdef __cplusplus
extern "C"
{
#endif

#include "ft_types.h"
#include "ft_error_code.h"
#include "ft_debug.h"

#define SDCI_DEF_BLK_SIZE			512     /* sd/mmc block size */

enum
{
    SDCI_NORMAL_INTR =  0,
    SDCI_DMA_BD_INTR,
    SDCI_ERROR_INTR,

    SDCI_MAX_INTR_TYPE  
};

typedef enum
{
    SDCI_NORMAL_EVT_ERR_INTR = 0,
    SDCI_NORMAL_EVT_CARD_REMOVE,
    SDCI_NORMAL_EVT_CMD_COMPLETED,

    SDCI_NORMAL_EVT_NUM
}SdciNormalIntrEvtType;

typedef enum
{
    SDCI_ERROR_EVT_CMD_TIMEOUT = 0,
    SDCI_ERROR_EVT_CMD_RESP_ERR,
    SDCI_ERROR_EVT_CMD_CRC_ERR,
    SDCI_ERROR_EVT_CMD_IDX_ERR,

    SDCI_ERROR_EVT_NUM
}SdciErrorIntrEvtType;

typedef enum
{
    SDCI_DMA_DB_EVT_WRITE_COMPLETED = 0,
    SDCI_DMA_DB_EVT_READ_COMPLETED,
    SDCI_DMA_DB_EVT_ERROR,

    SDCI_DMA_BD_EVT_NUM
}SdciDmaBdInterEvtType;

typedef struct
{
    u32 version;
    u32 voltage; /* enum VDD */
    u32 ocr;
    u32 rca;
    u32 cid[4];
    u32 csd[4];
    u32 highCapacity;
    u32 tranSpeed;
    u32 dsrImp;
    u32 readBlkLen;
    u32 writeBlkLen;
    u64 capacity;
    u8  extCsd[SDCI_DEF_BLK_SIZE];
}SdciCardInfo; /* sd/mmc card information */

typedef struct
{
    u32 instanceId;/* sdci 控制器id */
    u32 baseAddr;  /* 寄存器基地址 */
    /* TRUE: 开对应中断 */
    boolean enableIrq[SDCI_MAX_INTR_TYPE]; 
    u32 dmaIrqNum; /* DMA中断号 bd dma */
    u32 cmdIrqNum; /* CMD中断号 normal */
    u32 errIrqNum; /* ERROR中断号 err */
    u32 dmaIrqPriority; /* 中断优先级 */
    u32 cmdIrqPriority;
    u32 errIrqPriority;
    char dmaIrqName[16];
    char cmdIrqName[16];
    char errIrqName[16];
} SdciHostConfig; /* sdci host ctrl configs */

typedef void (*SdciEvtHandler)(void *pHost);

typedef struct 
{
    SdciHostConfig config; /* sdci 配置 */
    SdciCardInfo card; /* card info */
    u32 isReady; /* sdci 初始化完成标志 */
    /* 中断处理函数 */
    SdciEvtHandler normalEvt[SDCI_NORMAL_EVT_NUM];
    SdciEvtHandler errorEvt[SDCI_ERROR_EVT_NUM];
    SdciEvtHandler dmaBdEvt[SDCI_DMA_BD_EVT_NUM];
} SdciHostCtrl; /* sdci host ctrl blocks */

const SdciHostConfig *SdciLookupConfig(u32 instanceId);
u32 SdciHostInit(SdciHostCtrl *pHost, const SdciHostConfig *pConfig);
void SdciHostDeInit(SdciHostCtrl *pHost);
u32 SdciSetClk(SdciHostCtrl *pHost, u64 clk);
boolean SdciCardExists(SdciHostCtrl *pHost);
u32 SdciCardDetect(SdciHostCtrl *pHost);
u32 SdciReadBlk(SdciHostCtrl *pHost, u8 *pBuf, u64 blkIdx, u64 blkCnt);
u32 SdciWriteBlk(SdciHostCtrl *pHost, u8 *pBuf, u64 blkIdx, u64 blkCnt);

u32 SdciGetIntrMask(SdciHostCtrl *pHost, u32 intrType);
void SdciSetIntrMask(SdciHostCtrl *pHost, u32 intrType, u32 mask, boolean enable);
void SdciRegisterNormalEvtCallback(SdciHostCtrl *pHost, u32 evt, SdciEvtHandler evtCb);
void SdciRegisterErrorEvtCallback(SdciHostCtrl *pHost, u32 evt, SdciEvtHandler evtCb);
void SdciRegisterBdDmaEvtCallback(SdciHostCtrl *pHost, u32 evt, SdciEvtHandler evtCb);
void SdciDumpHostInfo(SdciHostCtrl *pHost);

#define SDCI_SUCCESS          FT_SUCCESS  
#define SDCI_ERR_INVAL_PARM   FT_MAKE_ERRCODE(ErrModBsp, ErrBspSdci, BIT(1))
#define SDCI_ERR_NOT_READY    FT_MAKE_ERRCODE(ErrModBsp, ErrBspSdci, BIT(2))
#define SDCI_ERR_TIMEOUT      FT_MAKE_ERRCODE(ErrModBsp, ErrBspSdci, BIT(3))
#define SDCI_ERR_NOT_SUPPORT  FT_MAKE_ERRCODE(ErrModBsp, ErrBspSdci, BIT(4))
#define SDCI_ERR_CMD_FAILED   FT_MAKE_ERRCODE(ErrModBsp, ErrBspSdci, BIT(5))
#define SDCI_ERR_DMA_READ_FAILED  FT_MAKE_ERRCODE(ErrModBsp, ErrBspSdci, BIT(6))

#define SDCI_DEBUG_TAG "SDCI"
#define SDCI_ERROR(format, ...)   FT_DEBUG_PRINT_E(SDCI_DEBUG_TAG, format, ##__VA_ARGS__)
#define SDCI_INFO(format, ...) FT_DEBUG_PRINT_I(SDCI_DEBUG_TAG, format, ##__VA_ARGS__)
#define SDCI_DEBUG(format, ...) FT_DEBUG_PRINT_D(SDCI_DEBUG_TAG, format, ##__VA_ARGS__)

#define SDCI_TIMEOUT                500  /* timeout for retries */

#ifdef __cplusplus
}
#endif

#endif
/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-08-04 10:56:01
 * @LastEditTime: 2021-08-09 15:02:09
 * @Description:  This files is for sdci intrrupt related functions
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   Zhugengyu   2021/8/6    init
 */
#include "ft_assert.h"
#include "parameters.h"
#include "sdci_hw.h"
#include "sdci.h"
#include "gicv3.h"
#include "interrupt.h"

#define SDCI_CALL_CMD_EVT_HANDLER(pHost, evt)    \
    {\
        if (NULL != (pHost)->normalEvt[(evt)]) \
        {                                        \
            (pHost)->normalEvt[evt]((pHost));  \
        }\
    }

#define SDCI_CALL_DMA_EVT_HANDLER(pHost, evt)    \
    {\
        if (NULL != (pHost)->dmaBdEvt[(evt)]) \
        {                                        \
            (pHost)->dmaBdEvt[evt]((pHost));  \
        }\
    }

#define SDCI_CALL_ERR_EVT_HANDLER(pHost, evt)    \
    {\
        if (NULL != (pHost)->errorEvt[(evt)]) \
        {                                        \
            (pHost)->errorEvt[evt]((pHost));  \
        }\
    }

extern void SdciDisableIntr(SdciHostCtrl *pHost);

/**
 * @name: SdciGetIntrMask
 * @msg: Get intrrupt mask bits by intr type
 * @return {*}
 * @param {SdciHostCtrl} *pHost
 * @param {u32} intrType
 */
u32 SdciGetIntrMask(SdciHostCtrl *pHost, u32 intrType)
{
    FT_ASSERTZERONUM(pHost);
    u32 mask;

    switch (intrType)
    {
        case SDCI_NORMAL_INTR:
            mask = SDCI_GET_NORMAL_INT(pHost);
            break;
        case SDCI_ERROR_INTR:
            mask = SDCI_GET_ERROR_INT(pHost);
            break;
        case SDCI_DMA_BD_INTR:
            mask = SDCI_GET_BD_ISR(pHost);
            break;
        default:
            FT_ASSERTZERONUM(0);
            break;
    }

    return mask;
}

/**
 * @name: SdciSetIntrMask
 * @msg: Set intrrupt mask bits by intrrrupt type
 * @return {*}
 * @param {SdciHostCtrl} *pHost
 * @param {u32} intrType, intrrupt type, e.g. normal (cmd), dma bd, error
 * @param {u32} mask, mask bits
 * @param {boolean} enable, TRUE: enable intrrupt and set mask bit as 1,
 *                          FALSE: disable intrrupt and set mask bit as 1,
 */
void SdciSetIntrMask(SdciHostCtrl *pHost, u32 intrType, u32 mask, boolean enable)
{
    FT_ASSERTVOID(pHost);
    u32 regVal;

    regVal = SdciGetIntrMask(pHost, intrType);

    if (TRUE == enable)
        regVal |= mask;
    else
        regVal &= ~mask;

    switch (intrType)
    {
        case SDCI_NORMAL_INTR:
            SDCI_SET_NORMAL_INT(pHost, regVal);
            break;
        case SDCI_ERROR_INTR:
            SDCI_SET_ERROR_INT(pHost, regVal);
            break;
        case SDCI_DMA_BD_INTR:
            SDCI_SET_BD_ISR(pHost, regVal);
            break;
        default:
            FT_ASSERTVOID(0);
            break;
    }

    return;
}

/**
 * @name: SdciNormalIntrHandler
 * @msg: Intrrupt handler for normal intrrupt
 * @return {*}
 * @param {s32} vector
 * @param {void} *param
 */
static void SdciNormalIntrHandler(s32 vector, void *param)
{
    FT_ASSERTVOID(param);
    SdciHostCtrl *pHost = (SdciHostCtrl *)param;
    SdciEvtHandler evtHandler;
    u32 status = SDCI_GET_NORMAL_INT_STATUS(pHost);

    /* handler intr events */
    if (status & SDCI_NORMAL_INT_STATUS_CR) /* card removed */
    {
        SDCI_CALL_CMD_EVT_HANDLER(pHost, SDCI_NORMAL_EVT_CARD_REMOVE);
    }

    if (status & SDCI_NORMAL_INT_STATUS_CC) /* cmd completed */
    {
        SDCI_CALL_CMD_EVT_HANDLER(pHost, SDCI_NORMAL_EVT_CMD_COMPLETED);
    }

    if (status & SDCI_NORMAL_INT_STATUS_EI) /* cmd error */
    {
        SDCI_CALL_CMD_EVT_HANDLER(pHost, SDCI_NORMAL_EVT_ERR_INTR);
    }

    /* clear intr status */
    SDCI_CLR_NORMAL_INT_STATUS(pHost);
}

/**
 * @name: SdciErrorIntrHandler
 * @msg: Intrrupt handler for error intrrupt
 * @return {*}
 * @param {s32} vector
 * @param {void} *param
 */
static void SdciErrorIntrHandler(s32 vector, void *param)
{
    FT_ASSERTVOID(param);
    SdciHostCtrl *pHost = (SdciHostCtrl *)param;
    SdciEvtHandler evtHandler;
    u32 status = SDCI_GET_ERROR_INT_STATUS(pHost);   

    /* handler intr events */
    if (SDCI_ERROR_INT_STATUS_CTE & status) /* cmd timeout error */
    {
        SDCI_CALL_ERR_EVT_HANDLER(pHost, SDCI_ERROR_EVT_CMD_TIMEOUT);
    }

    if (SDCI_ERROR_INT_STATUS_CNR & status) /* cmd response error */
    {
        SDCI_CALL_ERR_EVT_HANDLER(pHost, SDCI_ERROR_EVT_CMD_RESP_ERR);
    }

    if (SDCI_ERROR_INT_STATUS_CCRCE & status) /* cmd crc error */
    {
        SDCI_CALL_ERR_EVT_HANDLER(pHost, SDCI_ERROR_EVT_CMD_CRC_ERR);
    }

    if (SDCI_ERROR_INT_STATUS_CIR & status) /* cmd idx error */
    {
        SDCI_CALL_ERR_EVT_HANDLER(pHost, SDCI_ERROR_EVT_CMD_IDX_ERR);
    }

    /* clear intr status */
    SDCI_CLR_ERROR_INT_STATUS(pHost);
}

/**
 * @name: SdciBdDmaIntrHandler
 * @msg: Intrrupt handler for BD DMA intrrupt
 * @return {*}
 * @param {s32} vector
 * @param {void} *param
 */
static void SdciBdDmaIntrHandler(s32 vector, void *param)
{
    FT_ASSERTVOID(param);
    SdciHostCtrl *pHost = (SdciHostCtrl *)param;
    SdciEvtHandler evtHandler; 
    u32 status = SDCI_GET_BD_ISR_STATUS(pHost);

    /* handler intr events */
    if (SDCI_BD_ISR_REG_TRS & status)
    {
        SDCI_CALL_DMA_EVT_HANDLER(pHost, SDCI_DMA_DB_EVT_WRITE_COMPLETED);
    }

    if (SDCI_BD_ISR_REG_RESPE & status)
    {
        SDCI_CALL_DMA_EVT_HANDLER(pHost, SDCI_DMA_DB_EVT_READ_COMPLETED);
    }

    if (SDCI_BD_ISR_REG_DAIS & status)
    {
        SDCI_CALL_DMA_EVT_HANDLER(pHost, SDCI_DMA_DB_EVT_ERROR);
    }

    /* clear inter status */
    SDCI_CLR_BD_ISR_STATUS(pHost);
}

/**
 * @name: SdciRegisterNormalEvtCallback
 * @msg: Register CB for normal intrrupt event
 * @return {*}
 * @param {SdciHostCtrl} *pHost
 * @param {u32} evt
 * @param {SdciEvtHandler} evtCb
 */
void SdciRegisterNormalEvtCallback(SdciHostCtrl *pHost, u32 evt, SdciEvtHandler evtCb)
{
    FT_ASSERTVOID(pHost && (evt < SDCI_NORMAL_EVT_NUM));
    pHost->normalEvt[evt] = evtCb;
}

/**
 * @name: SdciRegisterErrorEvtCallback
 * @msg: Register CB for error intrrupt event
 * @return {*}
 * @param {SdciHostCtrl} *pHost
 * @param {u32} evt
 * @param {SdciEvtHandler} evtCb
 */
void SdciRegisterErrorEvtCallback(SdciHostCtrl *pHost, u32 evt, SdciEvtHandler evtCb)
{
    FT_ASSERTVOID(pHost && (evt < SDCI_ERROR_EVT_NUM));
    pHost->errorEvt[evt] = evtCb;
}

/**
 * @name: SdciRegisterBdDmaEvtCallback
 * @msg: Register CB for bd DMA intrrupr event
 * @return {*}
 * @param {SdciHostCtrl} *pHost
 * @param {u32} evt
 * @param {SdciEvtHandler} evtCb
 */
void SdciRegisterBdDmaEvtCallback(SdciHostCtrl *pHost, u32 evt, SdciEvtHandler evtCb)
{
    FT_ASSERTVOID(pHost && (evt < SDCI_ERROR_EVT_NUM));
    pHost->errorEvt[evt] = evtCb;
}

/**
 * @name: SdciDisableIntr
 * @msg: disable all kinds of intrrupt and clear intrrupt status
 * @return {*}
 * @param {SdciHostCtrl} *pHost
 */
void SdciDisableIntr(SdciHostCtrl *pHost)
{
    FT_ASSERTVOID(pHost);
    SDCI_SET_NORMAL_INT(pHost, 0x0);
    SDCI_SET_ERROR_INT(pHost, 0x0);
    SDCI_SET_BD_ISR(pHost, 0x0);

    SDCI_CLR_NORMAL_INT_STATUS(pHost);
    SDCI_CLR_ERROR_INT_STATUS(pHost);
    SDCI_CLR_BD_ISR_STATUS(pHost);    
}

/**
 * @name: SdciEnableIntr
 * @msg: enable sdci intrrupt and setup intrrupt handler
 * @return {*}
 * @param {SdciHostCtrl} *pHost
 */
u32 SdciEnableIntr(SdciHostCtrl *pHost)
{
    FT_ASSERTZERONUM(pHost);

    SdciHostConfig *pConfig = &pHost->config;
    u32 loop;

    /* disable all sdci irq */
    SdciDisableIntr(pHost);

    /* umask sdci irq */
    ArmGicRedistAddressSet(0, GICV3_RD_BASEADDRESS + 0, 0);
    InterruptInit(GICV3_BASEADDRESS, 0);

    InterruptSetPriority(pConfig->cmdIrqNum, pConfig->cmdIrqPriority);
    InterruptInstall(pConfig->cmdIrqNum, SdciNormalIntrHandler, pHost, pConfig->cmdIrqName);
    
    InterruptSetPriority(pConfig->dmaIrqNum, pConfig->dmaIrqPriority);
    InterruptInstall(pConfig->dmaIrqNum, SdciBdDmaIntrHandler, pHost, pConfig->cmdIrqName);

    InterruptSetPriority(pConfig->errIrqNum, pConfig->errIrqPriority);
    InterruptInstall(pConfig->errIrqNum, SdciErrorIntrHandler, pHost, pConfig->errIrqName);

    /* register intr callback */

    /* umask and enable intrs */
    if (TRUE == pHost->config.enableIrq[SDCI_NORMAL_INTR])
        InterruptUmask(pConfig->cmdIrqNum);
        
    if (TRUE == pHost->config.enableIrq[SDCI_ERROR_INTR])
        InterruptUmask(pConfig->errIrqNum);
    
    if (TRUE == pHost->config.enableIrq[SDCI_DMA_BD_INTR])
        InterruptUmask(pConfig->dmaIrqNum);

    return SDCI_SUCCESS;
}
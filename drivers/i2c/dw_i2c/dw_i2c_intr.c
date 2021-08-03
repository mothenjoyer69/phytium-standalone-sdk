/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-07-26 16:27:59
 * @LastEditTime: 2021-08-03 16:44:11
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#include "parameters.h"
#include "ft_assert.h"
#include "dw_i2c.h"
#include "dw_i2c_hw.h"
#include "gicv3.h"
#include "interrupt.h"

static u32 I2cClearIntrBits(I2cCtrl *pCtrl)
{
    FT_ASSERTZERONUM(pCtrl);

    const u32 stat = I2C_READ_INTR_STAT(pCtrl);

    if (stat & I2C_INTR_TX_ABRT)
    {
        pCtrl->lastErr = I2C_READ_REG32(pCtrl, I2C_TX_ABRT_SOURCE_OFFSET);
        I2C_READ_REG32(pCtrl, I2C_CLR_TX_ABRT_OFFSET);
    }
        
    if (stat & I2C_INTR_RX_UNDER)
        I2C_READ_REG32(pCtrl, I2C_CLR_RX_UNDER_OFFSET);

    if (stat & I2C_INTR_RX_OVER)
        I2C_READ_REG32(pCtrl, I2C_CLR_RX_OVER_OFFSET);

    if (stat & I2C_INTR_TX_OVER)
        I2C_READ_REG32(pCtrl, I2C_CLR_TX_OVER_OFFSET);

    if (stat & I2C_INTR_RX_DONE)
        I2C_READ_REG32(pCtrl, I2C_CLR_RX_DONE_OFFSET);

    if (stat & I2C_INTR_ACTIVITY)
        I2C_READ_REG32(pCtrl, I2C_CLR_ACTIVITY_OFFSET);

    if (stat & I2C_INTR_STOP_DET)
        I2C_READ_REG32(pCtrl, I2C_CLR_STOP_DET_OFFSET);

    if (stat & I2C_INTR_START_DET)
        I2C_READ_REG32(pCtrl, I2C_CLR_START_DET_OFFSET);

    if (stat & I2C_INTR_GEN_CALL)
        I2C_READ_REG32(pCtrl, I2C_CLR_GEN_CALL_OFFSET);

    return stat;
}

void I2cDefaultEvtCb(void *pPara)
{
    FT_ASSERTVOID(pPara);
    I2cCtrl *pCtrl = (I2cCtrl *)pPara;
    const u32 status = I2C_READ_INTR_STAT(pCtrl);

    I2C_INFO("i2c id: 0x%x, intr cause: 0x%x", pCtrl->config.instanceId, status);
}


void I2cRegisterEvtCallback(I2cCtrl *pCtrl, I2cIntrEvent evt, I2cEvtHandler handler)
{
    FT_ASSERTVOID(pCtrl && evt < MAX_I2C_INTR_EVT);
    pCtrl->evtHandlers[evt] = handler;
}

static void I2cSlaveIntrHandler(I2cCtrl *pCtrl)
{
    FT_ASSERTVOID(pCtrl);
    I2cEvtHandler evtHandler;
    boolean slaveActive = (I2C_STATUS(pCtrl) & I2C_STATUS_SLV_ACTIVITY) ? TRUE : FALSE;
    u32 rawIntrStat = I2C_READ_RAW_INTR_STAT(pCtrl);
    u32 stat = I2cClearIntrBits(pCtrl);
    u32 enable = I2C_READ_REG32(pCtrl, I2C_ENABLE_OFFSET);    

    if (!(enable & I2C_IC_ENABLE) || !(rawIntrStat & ~I2C_INTR_ACTIVITY) || 
         (I2C_SLAVE != pCtrl->config.workMode))
    {
        return;
    }

    I2C_INFO("SLAVE intr status :0x%x 0x%x, mask: 0x%x", 
                stat, 
                rawIntrStat, 
                I2cGetIntrruptMask(pCtrl));

    if (rawIntrStat & I2C_INTR_STOP_DET)
    {
        I2C_INFO("WRITE DONE");
        I2C_CALL_EVT_HANDLER(I2C_EVT_SLAVE_WRITE_REQUESTED, pCtrl)
    }

    if ((stat & I2C_INTR_RD_REQ) && slaveActive )
    {
        if (stat & I2C_INTR_RX_FULL)
        {
            pCtrl->curTrans = (I2C_DATA_MASK & I2C_READ_DATCMD(pCtrl));
            I2C_INFO("READ RX: 0x%x", pCtrl->curTrans);
            I2C_CALL_EVT_HANDLER(I2C_EVT_SLAVE_WRITE_RECEIVED, pCtrl)
            I2C_READ_REG32(pCtrl, I2C_CLR_RD_REQ_OFFSET);
        }
        else
        {
            I2C_READ_REG32(pCtrl, I2C_CLR_RD_REQ_OFFSET);
            I2C_READ_REG32(pCtrl, I2C_CLR_RX_UNDER_OFFSET);
        }

        I2C_CALL_EVT_HANDLER(I2C_EVT_SLAVE_READ_REQUESTED, pCtrl)
        I2C_WRITE_DATCMD(pCtrl, pCtrl->curTrans);       
    }

    if (stat & I2C_INTR_RX_DONE)
    {
        I2C_INFO("READ DONE");
        I2C_CALL_EVT_HANDLER(I2C_EVT_SLAVE_READ_PROCESSED, pCtrl)
        I2C_READ_REG32(pCtrl, I2C_CLR_RX_DONE_OFFSET);
        I2C_CALL_EVT_HANDLER(I2C_EVT_SLAVE_STOP, pCtrl)
        return;
    }

    if (stat & I2C_INTR_RX_FULL)
    {
        pCtrl->curTrans = (I2C_DATA_MASK & I2C_READ_DATCMD(pCtrl));
        I2C_INFO("ACK RX: 0x%x", pCtrl->curTrans);
        I2C_CALL_EVT_HANDLER(I2C_EVT_SLAVE_WRITE_RECEIVED, pCtrl)
    }
    else
    {
        I2C_CALL_EVT_HANDLER(I2C_EVT_SLAVE_STOP, pCtrl)
    }

    return;
}

static void I2cMasterIntrHandler(I2cCtrl *pCtrl)
{
    FT_ASSERTVOID(pCtrl);
    I2cEvtHandler evtHandler;
    u32 rawIntrStat = I2C_READ_RAW_INTR_STAT(pCtrl);
    u32 stat = I2cClearIntrBits(pCtrl);
    u32 enable = I2C_READ_REG32(pCtrl, I2C_ENABLE_OFFSET);    

    if (!(enable & I2C_IC_ENABLE) || !(rawIntrStat & ~I2C_INTR_ACTIVITY) || 
         (I2C_MASTER != pCtrl->config.workMode))
    {
        return;
    }

    //I2C_INFO("MASTER intr status :0x%x", stat);

    if (stat & I2C_INTR_TX_ABRT) /* trans abort error */
    {
        pCtrl->lastErr = 0;
        pCtrl->lastErr |= I2C_READ_REG32(pCtrl, I2C_TX_ABRT_SOURCE_OFFSET);
        I2C_CALL_EVT_HANDLER(I2C_EVT_MASTER_TRANS_ABORTED, pCtrl)
        I2cSetIntrruptMask(pCtrl, I2C_INTR_ALL_MASK, FALSE); /* disable all intr */
        return;
    }

    if (stat & I2C_INTR_RX_FULL) /* rx complete */
    {
        I2C_CALL_EVT_HANDLER(I2C_EVT_MASTER_READ_DONE, pCtrl);
    }

    if (stat & I2C_INTR_TX_EMPTY) /* tx complete */
    {
        I2C_CALL_EVT_HANDLER(I2C_EVT_MASTER_WRITE_DONE, pCtrl);
    }

    //I2cClearIntrBits(pCtrl);
    return;
}

static void I2cIntrHandler(s32 vector, void *param)
{
    FT_ASSERTVOID(param);
    I2cCtrl *pCtrl = (I2cCtrl *)param;
    I2cEvtHandler evtHandler;

    if (I2C_MASTER == pCtrl->config.workMode)
    {
        I2cClearIntrBits(pCtrl);
        I2cMasterIntrHandler(pCtrl);
    }
    else if (I2C_SLAVE == pCtrl->config.workMode)
    {
        I2C_INFO("enter i2c slave intr");
        I2cClearIntrBits(pCtrl);
        I2cSlaveIntrHandler(pCtrl);
    }
}

u32 I2cEnableIntr(I2cCtrl *pCtrl)
{
    FT_ASSERTZERONUM(pCtrl);

    I2cConfig *pConfig = &pCtrl->config;

    /* disable all i2c irq */
    I2C_CLEAR_ALL_IRQ(pCtrl);

    /* umask timer irq */
    ArmGicRedistAddressSet(0, GICV3_RD_BASEADDRESS + 0, 0);
    InterruptInit(GICV3_BASEADDRESS, 0);
    InterruptSetPriority(pConfig->irqNum, pConfig->irqPrority);
    InterruptInstall(pConfig->irqNum, I2cIntrHandler, pCtrl, pConfig->instanceName); 

    /* register intr callback */
    if (I2C_MASTER == pConfig->workMode)
    {
        I2cRegisterEvtCallback(pCtrl, 
                              I2C_EVT_MASTER_TRANS_ABORTED,
                              I2cDefaultEvtCb);
        I2cRegisterEvtCallback(pCtrl, 
                              I2C_EVT_MASTER_READ_DONE,
                              I2cDefaultEvtCb);
        I2cRegisterEvtCallback(pCtrl, 
                              I2C_EVT_MASTER_WRITE_DONE,
                              I2cDefaultEvtCb);

        I2cSetIntrruptMask(pCtrl, I2C_INTR_MASTER_DEF_MASK, FALSE); //I2C_INTR_MASTER_DEF_MASK;
    }
    else if (I2C_SLAVE == pConfig->workMode)
    {
        I2cRegisterEvtCallback(pCtrl, 
                              I2C_EVT_SLAVE_READ_REQUESTED,
                              I2cDefaultEvtCb);     
        I2cRegisterEvtCallback(pCtrl, 
                              I2C_EVT_SLAVE_WRITE_REQUESTED,
                              I2cDefaultEvtCb);                                 
        I2cRegisterEvtCallback(pCtrl, 
                              I2C_EVT_SLAVE_READ_PROCESSED,
                              I2cDefaultEvtCb);   
        I2cRegisterEvtCallback(pCtrl, 
                              I2C_EVT_SLAVE_WRITE_RECEIVED,
                              I2cDefaultEvtCb);    
        I2cRegisterEvtCallback(pCtrl, 
                              I2C_EVT_SLAVE_STOP,
                              I2cDefaultEvtCb);

        I2cSetIntrruptMask(pCtrl, I2C_INTR_SLAVE_DEF_MASK, TRUE);
        //I2cSetIntrruptMask(pCtrl, I2C_INTR_TX_EMPTY, FALSE);
        
        /* enable irq */
        InterruptUmask(pConfig->irqNum);
    }
    else
    {
        FT_ASSERTZERONUM(0);
    }
    
    return I2C_SUCCESS;
}

u32 I2cGetIntrruptMask(I2cCtrl *pCtrl)
{
    FT_ASSERTZERONUM(pCtrl);
    return I2C_READ_INTR_MASK(pCtrl);
}

void I2cSetIntrruptMask(I2cCtrl *pCtrl, u32 mask, boolean enable)
{
    FT_ASSERTVOID(pCtrl);
    
    /* These bits mask their corresponding interrupt status bits. 
    They are active high; a value of 0 prevents a bit from generating an interrupt. */
    if (TRUE == enable)
    {
        I2C_WRITE_INTR_MASK(pCtrl, (mask | I2cGetIntrruptMask(pCtrl))); /* set 1, enable intr */
    }
    else
    {
        I2C_WRITE_INTR_MASK(pCtrl, ((~mask) & I2cGetIntrruptMask(pCtrl))); /* set 0, disable intr */
    }
}
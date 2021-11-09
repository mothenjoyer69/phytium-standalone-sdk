/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-10-29 14:31:03
 * @LastEditTime: 2021-11-03 18:13:33
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
/***************************** Include Files *********************************/
#include <string.h>
#include "ft_io.h"
#include "ft_error_code.h"
#include "ft_types.h"
#include "ft_debug.h"
#include "interrupt.h"
#include "fi2c_hw.h"
#include "fi2c.h"

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/
#define FI2C_DEBUG_TAG "I2C"
#define FI2C_ERROR(format, ...)   FT_DEBUG_PRINT_E(FI2C_DEBUG_TAG, format, ##__VA_ARGS__)
#define FI2C_INFO(format, ...)    FT_DEBUG_PRINT_I(FI2C_DEBUG_TAG, format, ##__VA_ARGS__)
#define FI2C_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FI2C_DEBUG_TAG, format, ##__VA_ARGS__)

/************************** Function Prototypes ******************************/
static inline void FI2cMasterCallEvtHandler(FI2c *instance_p, u32 evt, void *para)
{
    FT_ASSERTVOID(instance_p);
    FT_ASSERTVOID(evt < FI2C_MASTER_INTR_EVT_NUM);

    if (instance_p->master_evt_handlers[evt])
    {
        instance_p->master_evt_handlers[evt](instance_p, para);
    }
}

static inline void FI2cSlaveCallEvtHandler(FI2c *instance_p, u32 evt, void *para)
{
    FT_ASSERTVOID(instance_p);
    FT_ASSERTVOID(evt < FI2C_SLAVE_INTR_EVT_NUM);
    FT_ASSERTVOID(para);

    if (instance_p->slave_evt_handlers[evt])
    {
        instance_p->slave_evt_handlers[evt](instance_p, para);
    }
}

/************************** Variable Definitions *****************************/

/*****************************************************************************/
static void FI2cStubHandler(void *instance_p, void *param)
{
	FT_ASSERTVOID(instance_p);
	FI2c *instance = (FI2c *)(instance_p);
	uintptr base_addr = instance->config.base_addr;

	FI2C_INFO("id: %d ,intr cause: 0x%x", 
				instance->config.instance_id,
				FI2C_READ_INTR_STAT(base_addr));
}

/**
 * @name: FI2cMasterIntrHandler
 * @msg: 主机模式下的I2C中断响应函数
 * @return {*}
 * @param {s32} vector
 * @param {void} *param, 中断输入参数
 */
static void FI2cMasterIntrHandler(s32 vector, void *param)
{
    FT_ASSERTVOID(param);
    FI2c *instance_p = (FI2c *)param;
    uintptr base_addr = instance_p->config.base_addr;
    u32 last_err = 0;
    u32 stat = FI2cClearIntrBits(base_addr, &last_err);
    u32 raw_stat = FI2C_READ_RAW_INTR_STAT(base_addr);
    u32 enabled = FI2C_READ_REG32(base_addr, FI2C_ENABLE_OFFSET);
    u32 val = 0;

    FT_ASSERTVOID(FI2C_MASTER == instance_p->config.work_mode);

    if (!(enabled & FI2C_IC_ENABLE) || !(raw_stat & ~FI2C_INTR_ACTIVITY))
    {
        return;
    }

    if (stat & FI2C_INTR_TX_ABRT) /* trans abort error */
    {
        FI2C_ERROR("last error: 0x%x", last_err);
        FI2C_ERROR("abort source: 0x%x", FI2C_READ_REG32(base_addr, FI2C_TX_ABRT_SOURCE_OFFSET));
        FI2cMasterCallEvtHandler(instance_p, FI2C_EVT_MASTER_TRANS_ABORTED, &val);
        FI2C_SET_INTRRUPT_MASK(base_addr, 0); /* disable all intr */
        return;
    }

    if (stat & FI2C_INTR_RX_FULL) /* rx complete */
    {
        FI2cMasterCallEvtHandler(instance_p, FI2C_EVT_MASTER_READ_DONE, &val);
        return;
    }

    if (stat & FI2C_INTR_TX_EMPTY) /* tx complete */
    {
        FI2cMasterCallEvtHandler(instance_p, FI2C_EVT_MASTER_WRITE_DONE, &val);
        return;
    }

    return;    
}

/**
 * @name: FI2cMasterRegisterIntrruptHandler
 * @msg: 注册I2C主机中断事件函数
 * @return {*}
 * @param {FI2c} *instance_p I2C驱动实例数据
 * @param {u32} evt 中断事件，参考 FI2C_MASTER_INTR_EVT_NUM
 * @param {FI2cEvtHandler} handler 中断事件回调函数
 */
void FI2cMasterRegisterIntrruptHandler(FI2c *instance_p, u32 evt, FI2cEvtHandler handler)
{
    FT_ASSERTVOID(instance_p && evt < FI2C_MASTER_INTR_EVT_NUM);
    instance_p->master_evt_handlers[evt] = handler;
}

/**
 * @name: FI2cMasterSetupIntrrupt
 * @msg: 设置I2C主机的中断
 * @return {FError *} 返回错误码
 * @param {FI2c} *instance_p I2C驱动实例数据
 */
FError FI2cMasterSetupIntrrupt(FI2c *instance_p)
{
	FT_ASSERTZERONUM(instance_p);
    FI2cConfig *config_p = &instance_p->config;
    uintptr base_addr = config_p->base_addr;
    u32 evt;
    u32 mask;

    if (FT_COMPONENT_IS_READY != instance_p->is_ready)
    {
        FI2C_ERROR("i2c driver not ready");
        return FI2C_ERR_NOT_READY;
    }

    if (FI2C_MASTER != instance_p->config.work_mode)
    {
        FI2C_ERROR("i2c work mode shall be master");
        return FI2C_ERR_INVAL_STATE;
    }

    /* disable all i2c irq */
	FI2C_CLEAR_INTR_STATUS(base_addr);

	/* umask i2c irq */
    InterruptSetPriority(config_p->irq_num, config_p->irq_prority);

    /* register intr callback */
    InterruptInstall(config_p->irq_num, 
                     FI2cMasterIntrHandler, 
                     instance_p, 
                     NULL);

    for (evt = FI2C_EVT_MASTER_TRANS_ABORTED; evt < FI2C_MASTER_INTR_EVT_NUM; evt++)
    {
        FI2cMasterRegisterIntrruptHandler(instance_p, evt, FI2cStubHandler);
    }

    mask = FI2C_GET_INTRRUPT_MASK(base_addr);
    mask &= ~(FI2C_INTR_RX_FULL | FI2C_INTR_TX_ABRT | FI2C_INTR_STOP_DET);
    FI2C_SET_INTRRUPT_MASK(base_addr, mask);

    /* enable irq */
    InterruptUmask(config_p->irq_num);

    return FI2C_SUCCESS;
}

/**
 * @name: FI2cSlaveIntrHandler
 * @msg: I2C从机的中断响应函数
 * @return {*}
 * @param {s32} vector
 * @param {void} *param, 输入参数
 */
static void FI2cSlaveIntrHandler(s32 vector, void *param)
{
    FT_ASSERTVOID(param);
    FI2c *instance_p = (FI2c *)param;
    uintptr base_addr = instance_p->config.base_addr;
    u32 last_err = 0;

    u32 stat = FI2C_READ_INTR_STAT(base_addr);
    u32 raw_stat = FI2C_READ_RAW_INTR_STAT(base_addr);
    u32 enabled = FI2C_READ_REG32(base_addr, FI2C_ENABLE_OFFSET);
    boolean slave_active = (FI2C_GET_STATUS(base_addr) & FI2C_STATUS_SLV_ACTIVITY) ? TRUE : FALSE;
    u8 val = 0;
    u32 reg_val;

    FT_ASSERTVOID(FI2C_SLAVE == instance_p->config.work_mode);

    if (!(enabled & FI2C_IC_ENABLE) || !(raw_stat & ~FI2C_INTR_ACTIVITY))
    {
        return;
    }

    if ((stat & FI2C_INTR_RX_FULL) && (stat & FI2C_INTR_STOP_DET))
    {
        FI2cSlaveCallEvtHandler(instance_p, FI2C_EVT_SLAVE_WRITE_REQUESTED, &val);
    }
    
    if (stat & FI2C_INTR_RD_REQ)
    {
        if (slave_active)
        {
            if (stat & FI2C_INTR_RX_FULL)
            {
                val = FI2C_READ_DATA(base_addr);
                FI2cSlaveCallEvtHandler(instance_p, 
                                        FI2C_EVT_SLAVE_WRITE_RECEIVED,
                                        &val);
                FI2C_READ_REG32(base_addr, FI2C_CLR_RD_REQ_OFFSET);
                stat = FI2cClearIntrBits(base_addr, &last_err);
            }
            else
            {
                FI2C_READ_REG32(base_addr, FI2C_CLR_RD_REQ_OFFSET);
                FI2C_READ_REG32(base_addr, FI2C_CLR_RX_UNDER_OFFSET);
                stat = FI2cClearIntrBits(base_addr, &last_err);               
            }

            FI2cSlaveCallEvtHandler(instance_p, FI2C_EVT_SLAVE_READ_REQUESTED, &val);
            reg_val = val;
            FI2C_WRITE_DATA(base_addr, reg_val);                     
        }
    }

    if (stat & FI2C_INTR_RX_DONE)
    {
        FI2cSlaveCallEvtHandler(instance_p, FI2C_EVT_SLAVE_READ_PROCESSED, &val);
        FI2C_READ_REG32(base_addr, FI2C_CLR_RX_DONE_OFFSET);
        FI2cSlaveCallEvtHandler(instance_p, FI2C_EVT_SLAVE_STOP, &val);
        return;
    }

    if (stat & FI2C_INTR_RX_FULL)
    {
        val = FI2C_READ_DATA(base_addr);
        FI2cSlaveCallEvtHandler(instance_p, FI2C_EVT_SLAVE_WRITE_RECEIVED, &val);
    }
    else
    {
        FI2cSlaveCallEvtHandler(instance_p, FI2C_EVT_SLAVE_STOP, &val);
        stat = FI2cClearIntrBits(base_addr, &last_err);  
    }

    return;
}

/**
 * @name: FI2cSlaveRegisterIntrruptHandler
 * @msg: 注册I2C从机中断事件函数
 * @return {*}
 * @param {FI2c} *instance_p I2C驱动实例数据
 * @param {u32} evt 中断事件，参考 FI2C_SLAVE_INTR_EVT_NUM
 * @param {FI2cEvtHandler} handler 中断事件回调函数
 */
void FI2cSlaveRegisterIntrruptHandler(FI2c *instance_p, u32 evt, FI2cEvtHandler handler)
{
    FT_ASSERTVOID(instance_p && evt < FI2C_SLAVE_INTR_EVT_NUM);
    instance_p->slave_evt_handlers[evt] = handler;
}

/**
 * @name: FI2cSlaveSetupIntrrupt
 * @msg: 设置I2C从机的中断
 * @return {FError *} 返回错误码
 * @param {FI2c} *instance_p
 */
FError FI2cSlaveSetupIntrrupt(FI2c *instance_p)
{
	FT_ASSERTZERONUM(instance_p);
    FI2cConfig *config_p = &instance_p->config;
    uintptr base_addr =config_p->base_addr;
    u32 evt;
    u32 mask;

    if (FT_COMPONENT_IS_READY != instance_p->is_ready)
    {
        FI2C_ERROR("i2c driver not ready");
        return FI2C_ERR_NOT_READY;
    }

    if (FI2C_SLAVE != instance_p->config.work_mode)
    {
        FI2C_ERROR("i2c work mode shall be slave");
        return FI2C_ERR_INVAL_STATE;
    }

    /* disable all i2c irq */
	FI2C_CLEAR_INTR_STATUS(base_addr);

	/* umask i2c irq */
    InterruptSetPriority(config_p->irq_num, config_p->irq_prority);

    /* register intr callback */
    InterruptInstall(config_p->irq_num, 
                     FI2cSlaveIntrHandler, 
                     instance_p, 
                     NULL);  

    for (evt = FI2C_EVT_SLAVE_READ_REQUESTED; evt < FI2C_SLAVE_INTR_EVT_NUM; evt++)
    {
        FI2cSlaveRegisterIntrruptHandler(instance_p, evt, FI2cStubHandler);
    }

    mask = FI2C_GET_INTRRUPT_MASK(base_addr);
    mask |= (FI2C_INTR_RX_FULL | FI2C_INTR_STOP_DET |
             FI2C_INTR_RD_REQ  | FI2C_INTR_RX_DONE  |
             FI2C_INTR_RX_UNDER | FI2C_INTR_TX_ABRT |
             FI2C_INTR_START_DET );
    FI2C_SET_INTRRUPT_MASK(base_addr, mask);

    /* enable irq */
    InterruptUmask(config_p->irq_num);

    return FI2C_SUCCESS;
}
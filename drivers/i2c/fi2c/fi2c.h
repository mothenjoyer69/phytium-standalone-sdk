/*
 * Copyright : (C) 2022 Phytium Information Technology, Inc. 
 * All Rights Reserved.
 *  
 * This program is OPEN SOURCE software: you can redistribute it and/or modify it  
 * under the terms of the Phytium Public License as published by the Phytium Technology Co.,Ltd,  
 * either version 1.0 of the License, or (at your option) any later version. 
 *  
 * This program is distributed in the hope that it will be useful,but WITHOUT ANY WARRANTY;  
 * without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the Phytium Public License for more details. 
 *  
 * 
 * FilePath: fi2c.h
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 08:37:04
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */



#ifndef  DRIVERS_I2C_FOOXX_H
#define  DRIVERS_I2C_FOOXX_H

#ifdef __cplusplus
extern "C"
{
#endif

/***************************** Include Files *********************************/

#include "ft_types.h"
#include "ft_assert.h"
#include "ft_error_code.h"

/************************** Constant Definitions *****************************/
#define FI2C_SUCCESS          FT_SUCCESS  
#define FI2C_ERR_INVAL_PARM   FT_MAKE_ERRCODE(ErrModBsp, ErrBspI2c, 1)
#define FI2C_ERR_NOT_READY    FT_MAKE_ERRCODE(ErrModBsp, ErrBspI2c, 2)
#define FI2C_ERR_TIMEOUT      FT_MAKE_ERRCODE(ErrModBsp, ErrBspI2c, 3)
#define FI2C_ERR_NOT_SUPPORT  FT_MAKE_ERRCODE(ErrModBsp, ErrBspI2c, 4)
#define FI2C_ERR_INVAL_STATE  FT_MAKE_ERRCODE(ErrModBsp, ErrBspI2c, 5)

/* add up new error code above and plust FI2C_ERR_CODE_MAX by ONE*/
#define FI2C_ERR_CODE_MAX     FT_MAKE_ERRCODE(ErrModBsp, ErrBspI2c, 6)  
#define FI2C_ERR_CODE_PREFIX  FI2C_ERR_CODE_MAX & (FT_ERRCODE_SYS_MODULE_MASK | FT_ERRCODE_SUB_MODULE_MASK)  
#define FI2C_NUM_OF_ERR_CODE  FI2C_ERR_CODE_MAX & FT_ERRCODE_TAIL_VALUE_MASK

enum
{
    FI2C_MASTER = 0, /* i2c主设备 */
    FI2C_SLAVE       /* i2c从设备 */
};

enum
{
    FI2C_STANDARD_SPEED = 0,
    FI2C_FAST_SPEED,
    
    FI2C_SPEED_MODE_MAX
};

enum
{
    FI2C_SPEED_STANDARD_RATE = 100000, /* 100kb/s */
    FI2C_SPEED_FAST_RATE = 400000      /* 400kb/s */
};

enum
{
    FI2C_EVT_MASTER_TRANS_ABORTED = 0,
    FI2C_EVT_MASTER_READ_DONE,
    FI2C_EVT_MASTER_WRITE_DONE,

    FI2C_MASTER_INTR_EVT_NUM
}; /* master mode evt */

enum
{
	FI2C_EVT_SLAVE_READ_REQUESTED = 0,
	FI2C_EVT_SLAVE_WRITE_REQUESTED,
	FI2C_EVT_SLAVE_READ_PROCESSED,
	FI2C_EVT_SLAVE_WRITE_RECEIVED,
	FI2C_EVT_SLAVE_STOP,

    FI2C_SLAVE_INTR_EVT_NUM
}; /* slave mode evt */

/**************************** Type Definitions *******************************/

typedef struct
{
    u32         instance_id; /* Device instance id */
    uintptr     base_addr;   /* Device base address */
    u32         irq_num;     /* Device intrrupt id */
    u32         irq_prority;  /* Device intrrupt priority */
    u32         ref_clk_hz;   /* Input reference clock frequency in Hz */
    u32         work_mode;   /* Device work mode Slave or Master */
    u32         slave_addr;      /* Slave Address writing/reading to/from */
    u32         slave_addr_len;  /* Slave Address Bytes */    
    boolean     use_7bit_addr;  /* Slave in-chip address offset in 7bit or 10bit */
    u32         speed_rate;  /* I2C speed rate */
} FI2cConfig; /* Device configure setting */

typedef void (*FI2cEvtHandler)(void *instance_p, void *param);

typedef struct
{
    FI2cConfig  config;             /* Current active configs */
    u32         is_ready;           /* Device is initialized and ready */
    /** only apply to master device **/
    /* Master intrrupt handler */
    FI2cEvtHandler master_evt_handlers[FI2C_MASTER_INTR_EVT_NUM];  

    /** only apply to slave device **/
    /* Slave intrrupt handler */
    FI2cEvtHandler slave_evt_handlers[FI2C_SLAVE_INTR_EVT_NUM];

} FI2c; /* Device instance */

/************************** Variable Definitions *****************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/* fi2c_sinit.c */
/* 获取I2C驱动的默认配置参数 */
const FI2cConfig *FI2cLookupConfig(u32 instance_id);

/* fi2c.c */
/* 完成I2C驱动实例的初始化，使之可以使用*/
FError FI2cCfgInitialize(FI2c *instance_p, const FI2cConfig *cofig_p);

/* 完成I2C驱动实例去使能，清零实例数据 */
void FI2cDeInitialize(FI2c *instance_p);

/* 获取I2C模块错误码对应的错误信息 */
const char *FI2cErrorToMessage(FError error);

/* fi2c_master.c */
/* I2C主机读，阻塞直到完成读操作或失败 */
FError FI2cMasterReadPoll(FI2c *instance_p, u32 inchip_addr, u8 *buf_p, int buf_len);

/* I2C主机写，阻塞直到完成写操作或失败 */
FError FI2cMasterWritePoll(FI2c *instance_p, u32 inchip_addr, const u8 *buf_p, size_t buf_len);

/* fi2c_intr.c */
/* 设置I2C主机的中断 */
FError FI2cMasterSetupIntrrupt(FI2c *instance_p);

/* 注册I2C主机中断事件函数 */
void FI2cMasterRegisterIntrruptHandler(FI2c *instance_p, u32 evt, FI2cEvtHandler handler);

/* 设置I2C从机的中断 */
FError FI2cSlaveSetupIntrrupt(FI2c *instance_p);

/* 注册I2C从机中断事件函数 */
void FI2cSlaveRegisterIntrruptHandler(FI2c *instance_p, u32 evt, FI2cEvtHandler handler);

#ifdef __cplusplus
}
#endif

#endif

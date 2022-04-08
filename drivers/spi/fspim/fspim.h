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
 * FilePath: fspim.h
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 09:08:38
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */


#ifndef  DRIVERS_FSPI_M_H
#define  DRIVERS_FSPI_M_H

#ifdef __cplusplus
extern "C"
{
#endif

/***************************** Include Files *********************************/

#include "ft_types.h"
#include "ft_error_code.h"
#include "ft_assert.h"

/************************** Constant Definitions *****************************/

/* Configuration options */
enum
{
    FSPIM_SET_OPTION_SPEED = 0,
    FSPIM_SET_OPTION_N_BYTES,
    FSPIM_SET_OPTION_TRANS_MODE,
    FSPIM_SET_OPTION_SELECT_SLAVE,

    FSPIM_NUM_OF_SET_OPTIONS,
};

#define FSPIM_SUCCESS           FT_SUCCESS  
#define FSPIM_ERR_INVAL_STATE   FT_MAKE_ERRCODE(ErrModBsp, ErrBspSpi, 0)
#define FSPIM_ERR_NOT_READY     FT_MAKE_ERRCODE(ErrModBsp, ErrBspSpi, 1)
#define FSPIM_ERR_INVAL_PARAM   FT_MAKE_ERRCODE(ErrModBsp, ErrBspSpi, 2)
#define FSPIM_ERR_BUS_BUSY      FT_MAKE_ERRCODE(ErrModBsp, ErrBspSpi, 3)
#define FSPIM_ERR_NOT_SUPPORT   FT_MAKE_ERRCODE(ErrModBsp, ErrBspSpi, 4)
#define FSPIM_ERR_TIMEOUT       FT_MAKE_ERRCODE(ErrModBsp, ErrBspSpi, 5)
#define FSPIM_ERR_TRANS_FAIL    FT_MAKE_ERRCODE(ErrModBsp, ErrBspSpi, 6)

/* add up new error code above and plust FSPIM_ERR_CODE_MAX by ONE*/
#define FSPIM_ERR_CODE_PREFIX  FSPIM_ERR_TRANS_FAIL & (FT_ERRCODE_SYS_MODULE_MASK | FT_ERRCODE_SUB_MODULE_MASK)  
#define FSPIM_NUM_OF_ERR_CODE  8

enum
{
    FSPIM_SLAVE_DEV_0 = 0,
    FSPIM_SLAVE_DEV_1,
    FSPIM_SLAVE_DEV_2,
    FSPIM_SLAVE_DEV_3,

    FSPIM_NUM_OF_SLAVE_DEV
};

enum
{
    FSPIM_1_BYTE = 1,
    FSPIM_2_BYTE = 2,

    FSPIM_MAX_BYTES_NUM
};

enum
{
    FSPIM_TRANS_MODE_RX_TX = 0x0,
    FSPIM_TRANS_MODE_TX_ONLY = 0x1,
    FSPIM_TRANS_MODE_RX_ONLY = 0x2,
    FSPIM_TRANS_MODE_READ_EEPROM = 0x3,

    FSPIM_TRANS_MODE_MAX
};

enum
{
    FSPIM_CPOL_LOW  = 0,
    FSPIM_CPOL_HIGH
};

enum
{
    FSPIM_CPHA_1_EDGE = 0,
    FSPIM_CPHA_2_EDGE
};

enum
{
    FSPIM_INTR_EVT_RX_DONE = 0,

    FSPIM_INTR_EVT_NUM
};

/**************************** Type Definitions *******************************/

/**
 * This typedef contains configuration information for the device.
 */
typedef struct
{
    u32     instance_id;  /* Device instance id */
    uintptr base_addr;    /* Device base address */
    u32     irq_num;      /* Device intrrupt id */
    u32     irq_prority;  /* Device intrrupt priority */    
    u32     slave_dev_id; /* Slave device id */
    u32     max_freq_hz;  /* Clock frequency in Hz */
    u32     n_bytes;      /* Bytes in transfer */
    u32     trans_mode;   /* Mode of transfer RX/TX */
    u8      cpol;         /* Polarity of the clock */
    u8      cpha;         /* Phase of the clock */
    u32     tx_fifo_len;  /* Depth of tx fifo */
} FSpimConfig;

typedef void (*FSpimEvtHandler)(void *instance_p, void *param);

/**
 * This typedef contains driver instance data. The user is required to allocate a
 * variable of this type for every device in the system. A pointer
 * to a variable of this type is then passed to the driver API functions.
 */
typedef struct
{
    FSpimConfig         config;      /* Current active configs */
    u32                 is_ready;    /* Device is initialized and ready */
    boolean             is_busy;     /* Device is busy */
    u32                 length;      /* Data length in transfer */
    const void          *tx_buff;    /* Tx buffer beg */
    void                *rx_buff;    /* Rx buffer beg */
    const void          *tx_buff_end; /* Tx buffer end */
    void                *rx_buff_end; /* Rx buffer end */
    FSpimEvtHandler     evt_handler[FSPIM_INTR_EVT_NUM];  /* event handler for interrupt */
    void                *evt_param[FSPIM_INTR_EVT_NUM];   /* parameters ptr of event handler */
} FSpim;

/************************** Variable Definitions *****************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/
/* fspim_sinit.c */
/* 获取FSPIM驱动的默认配置参数 */
const FSpimConfig *FSpimLookupConfig(u32 instance_id);

/* fspim.c */
/* 完成FSPIM驱动实例的初始化，使之可以使用*/
FError FSpimCfgInitialize(FSpim *instance_p, const FSpimConfig *cofig_p);

/* 完成I2C驱动实例去使能，清零实例数据 */
void FSpimDeInitialize(FSpim *instance_p);


/* 先发送后接收数据(阻塞处理)，一个字节一个字节进行处理 */
FError FSpimTransferPollByte(FSpim *instance_p, const void *tx_buf, fsize_t tx_size, 
                             void *rx_buf, fsize_t rx_size);

/* 先发送后接收数据 (阻塞处理)，利用Fifo进行处理 */
FError FSpimTransferPollFifo(FSpim *instance_p, const void *tx_buf, void *rx_buf, fsize_t len);

/* 获取FSPIM模块错误码对应的错误信息 */
const char *FSpimErrorToMessage(FError error);

/* fspim_options.c */
/* 设置FSPIM驱动的配置选项 */
FError FSpimSetOptions(FSpim *instance_p, u32 options, void *data, size_t data_sz);

/* fspim_intr.c */
/* 先发送后接收数据 (中断处理)，利用Fifo进行处理  */
FError FSpimTransferIntrrupt(FSpim *instance_p, const void *tx_buf, void *rx_buf, fsize_t len);

/* SPIM中断处理函数 */
void FSpimInterruptHandler(s32 vector, void *param);

/* 注册FSPIM中断事件处理函数 */
void FSpimRegisterIntrruptHandler(FSpim *instance_p, u32 evt, FSpimEvtHandler handler, void *param);


#ifdef __cplusplus
}
#endif


#endif

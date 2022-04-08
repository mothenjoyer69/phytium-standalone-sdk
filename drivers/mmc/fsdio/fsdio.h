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
 * FilePath: fsdio.h
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 08:49:14
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 *  1.0   zhugengyu  2021/12/2    init
 */

#ifndef  DRIVERS_FSDIO_H
#define  DRIVERS_FSDIO_H

#ifdef __cplusplus
extern "C"
{
#endif

/***************************** Include Files *********************************/

#include "ft_types.h"
#include "ft_error_code.h"
#include "kernel.h"

/************************** Constant Definitions *****************************/
#define FSDIO_SUCCESS FT_SUCCESS
#define FSDIO_ERR_TIMEOUT       FT_MAKE_ERRCODE(ErrModBsp, ErrBspMmc, 1) /* 处理超时 */
#define FSDIO_ERR_NOT_READY     FT_MAKE_ERRCODE(ErrModBsp, ErrBspMmc, 2) /* 控制器未初始化 */
#define FSDIO_ERR_BUS_BUSY      FT_MAKE_ERRCODE(ErrModBsp, ErrBspMmc, 3) /* 总线繁忙无法响应 */
#define FSDIO_ERR_CMD_FAILED    FT_MAKE_ERRCODE(ErrModBsp, ErrBspMmc, 4) /* CMD处理失败 */
#define FSDIO_ERR_INVALID_PARA  FT_MAKE_ERRCODE(ErrModBsp, ErrBspMmc, 5) /* 输入参数非法 */
#define FSDIO_ERR_CARD_NO_FOUND FT_MAKE_ERRCODE(ErrModBsp, ErrBspMmc, 6) /* 卡不在位 */
#define FSDIO_ERR_CARD_CANNOT_WRITE FT_MAKE_ERRCODE(ErrModBsp, ErrBspMmc, 7) /* 卡处于写保护状态 */
#define FSDIO_ERR_INVALID_BUF  FT_MAKE_ERRCODE(ErrModBsp, ErrBspMmc, 8) /* 数据缓冲区长度不符合要求 */
#define FSDIO_ERR_BUF_OVER_SIZE FT_MAKE_ERRCODE(ErrModBsp, ErrBspMmc, 9) /* 数据缓冲区过长*/
#define FSDIO_ERR_DATA_FAILED    FT_MAKE_ERRCODE(ErrModBsp, ErrBspMmc, 10) /* DATA处理失败 */

/**************************** Type Definitions *******************************/

enum
{
    FSDIO_GENERAL_INTR = 0,
    FSDIO_IDMA_INTR,

    FSDIO_MAX_INTR_TYPE
};

enum
{
    FSDIO_BUS_WIDTH_1 = 1, /* 2^0 = 1 */
    FSDIO_BUS_WIDTH_4 = 4, /* 2^2 = 4*/
    FSDIO_BUS_WIDTH_8 = 8  /* 2^3 = 8*/
};

typedef struct 
{
    u8 *buf;
    u32 blksz;
    u32 blkcnt;
    u32 datalen;
} FSdioData;

typedef struct 
{
    u32 cmdidx;
    u32 cmdarg;
    u32 resptype;
    u32 response[4];
    u32 flag;
#define FSDIO_CMD_FLAG_NEED_STOP         BIT(0)
#define FSDIO_CMD_FLAG_NEED_INIT         BIT(1)
#define FSDIO_CMD_FLAG_EXP_RESP          BIT(2)
#define FSDIO_CMD_FLAG_EXP_LONG_RESP     BIT(3)
#define FSDIO_CMD_FLAG_NEED_RESP_CRC     BIT(4)
#define FSDIO_CMD_FLAG_EXP_DATA          BIT(5)
#define FSDIO_CMD_FLAG_WRITE_DATA        BIT(6)
#define FSDIO_CMD_FLAG_READ_DATA         BIT(7)
#define FSDIO_CMD_FLAG_NEED_AUTO_STOP    BIT(8)
#define FSDIO_CMD_FLAG_ADTC              BIT(9)
    FSdioData *data_p;
} FSdioCmd;

typedef struct
{
    u32 attribute; /* ds0描述符 */
#define FSDIO_IDMAC_DES0_DIC	BIT(1)/* 内部描述表不触发TI/RI中断 */
#define FSDIO_IDMAC_DES0_LD	    BIT(2)/* 数据的最后一个描述符 */
#define FSDIO_IDMAC_DES0_FD	    BIT(3)/* 数据的第一个描述符 */
#define FSDIO_IDMAC_DES0_CH	    BIT(4)/* 链接下一个描述符地址 */
#define FSDIO_IDMAC_DES0_ER	    BIT(5)/* 链表已经到达最后一个链表 */
#define FSDIO_IDMAC_DES0_CES	BIT(30)/* RINTSTS寄存器错误汇总 */
#define FSDIO_IDMAC_DES0_OWN	BIT(31)/* 描述符关联DMA，完成传输后该位置置0 */
    u32 non1; /* ds1描述符域不使用 */
    u32 len; /* ds2描述符域 bit[25:13] buffer2 大小，bit[12:0] buffer1 大小*/
#define FSDIO_IDMAC_DES2_BUF1_MASK      GENMASK(12, 0)
#define FSDIO_IDMAC_DES2_BUF1_SIZE(x)  (FSDIO_IDMAC_DES2_BUF1_MASK & (x))
#define FSDIO_IDMAC_DES2_BUF2_MASK      GENMASK(25, 13)
#define FSDIO_IDMAC_DES2_BUF2_SIZE(x)  (FSDIO_IDMAC_DES2_BUF2_MASK & (x << 13))
    u32 non2; /* ds3描述符域不使用 */
    u32 addr_lo; /* ds4 Lower 32-bits of Buffer Address Pointer 1 --> buffer 1 */
    u32 addr_hi; /* ds5 Upper 32-bits of Buffer Address Pointer 1 */
    u32 desc_lo; /* ds6 Lower 32-bits of Next Descriptor Address --> buffer 2 */
    u32 desc_hi; /* ds7 Upper 32-bits of Next Descriptor Address */
} /*__packed __aligned(4)*/ FSdioIDmaDesc;
/* ADMA descriptor. Each descriptor can transfer up to 4KB of data in chained mode */

typedef struct
{
    volatile FSdioIDmaDesc *desc;
    u32 desc_num;
    u32 desc_idx;
} FSdioIDmaChan;

/**
 * This typedef contains configuration information for the device.
 */
typedef struct
{
    u32     instance_id; /* Device instance id */
    uintptr base_addr;   /* Device base address */
    u32     irq_num;     /* Interrupt num */
} FSdioConfig;

/**
 * This typedef contains driver instance data. The user is required to allocate a
 * variable of this type for every device in the system. A pointer
 * to a variable of this type is then passed to the driver API functions.
 */
typedef struct
{
    FSdioConfig config;      /* Current active configs */
    u32         is_ready;    /* Device is initialized and ready */
    FSdioIDmaChan desc_chan; /* Describe the IDMA descriptor table */
} FSdio; /* Device instance */

/************************** Variable Definitions *****************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/* 获取FSDIO驱动的默认配置参数  */
const FSdioConfig *FSdioLookupConfig(u32 instance_id);

/* 完成FSDIO驱动实例的初始化，使之可以使用 */
FError FSdioCfgInitialize(FSdio *instance_p, const FSdioConfig *cofig_p);

/* 完成FSDIO驱动实例去使能，清零实例数据 */
void FSdioDeInitialize(FSdio *instance_p);

/* 获取FSDIO中断屏蔽位 */
u32 FSdioGetInterruptMask(uintptr base_addr, u32 intr_type);

/* 设置FSDIO中断屏蔽位 */
void FSdioSetInterruptMask(uintptr base_addr, u32 intr_type, u32 set_mask, boolean enable);

/* FSDIO中断处理函数 */
void FSdioInterruptHandler(s32 vector, void *param);

/* 通过FSDIO发送数据/命令 */
FError FSdioTransfer(FSdio *instance_p, FSdioCmd *cmd_data_p);


#ifdef __cplusplus
}
#endif


#endif

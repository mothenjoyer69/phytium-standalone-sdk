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
 * FilePath: fsdio_cmd.c
 * Date: 2022-06-01 14:23:59
 * LastEditTime: 2022-06-01 14:24:00
 * Description:  This files is for SDIO command related function
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.1   zhugengyu  2022/6/6     modify according to tech manual.
 */
/***************************** Include Files *********************************/

#include "ft_io.h"
#include "ft_debug.h"
#include "ft_assert.h"
#include "ft_types.h"

#include "cache.h"

#include "fsdio_hw.h"
#include "fsdio.h"

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/
#define FSDIO_DEBUG_TAG "FSDIO-CMD"
#define FSDIO_ERROR(format, ...)   FT_DEBUG_PRINT_E(FSDIO_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSDIO_WARN(format, ...)    FT_DEBUG_PRINT_W(FSDIO_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSDIO_INFO(format, ...)    FT_DEBUG_PRINT_I(FSDIO_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSDIO_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FSDIO_DEBUG_TAG, format, ##__VA_ARGS__)

/************************** Function Prototypes ******************************/

/*****************************************************************************/
/**
 * @name: FSdioTransferCmd
 * @msg: pack and transfer command
 * @return {FError} FSDIO_SUCCESS if transfer success
 * @param {FSdio} *instance_p, SDIO controller instance
 * @param {FSdioCmdData} *cmd_data_p, contents of transfer command and data
 */
FError FSdioTransferCmd(FSdio *const instance_p, FSdioCmdData *const cmd_data_p)
{
    FASSERT(cmd_data_p);
    FError ret = FSDIO_SUCCESS;
    uintptr base_addr = instance_p->config.base_addr;
    u32 cmd_flag = cmd_data_p->flag;
    u32 raw_cmd = FSDIO_CMD_USE_HOLD_REG; /* USE_HOLD_REG必须为1 */

    /* 命令需要进行卡初始化，如CMD-0 */
    if (FSDIO_CMD_FLAG_NEED_INIT & cmd_flag)
    {
        raw_cmd |= FSDIO_CMD_INIT;
    }

    /* 命令涉及电压切换 */
    if (FSDIO_CMD_FLAG_SWITCH_VOLTAGE & cmd_flag)
    {
        raw_cmd |= FSDIO_CMD_VOLT_SWITCH;
    }

    /* 命令传输过程伴随数据传输 */
    if (FSDIO_CMD_FLAG_EXP_DATA & cmd_flag)
    {
        raw_cmd |= FSDIO_CMD_DAT_EXP;

        if (FSDIO_CMD_FLAG_WRITE_DATA & cmd_flag) /* 写卡 */
        {
            raw_cmd |= FSDIO_CMD_DAT_WRITE;
        }
    }

    /* 命令需要进行CRC校验 */
    if (FSDIO_CMD_FLAG_NEED_RESP_CRC & cmd_flag)
    {
        raw_cmd |= FSDIO_CMD_RESP_CRC;
    }

    /* 命令需要响应回复 */
    if (FSDIO_CMD_FLAG_EXP_RESP & cmd_flag)
    {
        raw_cmd |= FSDIO_CMD_RESP_EXP;

        if (FSDIO_CMD_FLAG_EXP_LONG_RESP & cmd_flag) /* 命令需要136字节长回复 */
        {
            raw_cmd |= FSDIO_CMD_RESP_LONG;
        }
    }

    raw_cmd |= FSDIO_CMD_INDX_SET(cmd_data_p->cmdidx);
    raw_cmd |= FSDIO_CMD_START;

    FSDIO_DEBUG("============[CMD-%d]@0x%x begin ============", cmd_data_p->cmdidx, base_addr);
    FSDIO_DEBUG("    cmd: 0x%x", raw_cmd);
    FSDIO_DEBUG("    arg: 0x%x", cmd_data_p->cmdarg);
    FSdioStartCmd(base_addr, raw_cmd, cmd_data_p->cmdarg);
    FSDIO_INFO("cmd send done ...");
    return ret;
}
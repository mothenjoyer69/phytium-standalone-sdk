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
 * FilePath: fspim_options.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 09:08:19
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */


/*
    - The implementation of the options functions for the driver.
    - 用户选项实现
    1. 速度参数配置
    2. 工作模式参数
    3. fifo功能
    1. 深度
    2. 使能
    - 用户常用的功能寄存器读写动作，建议通过option提供快捷方式

*/

/***************************** Include Files *********************************/

#include "ft_debug.h"
#include "fspim.h"
#include "fspim_hw.h"

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/
#define FSPIM_DEBUG_TAG "SPIM-OPT"
#define FSPIM_ERROR(format, ...)   FT_DEBUG_PRINT_E(FSPIM_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSPIM_WARN(format, ...)   FT_DEBUG_PRINT_W(FSPIM_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSPIM_INFO(format, ...)    FT_DEBUG_PRINT_I(FSPIM_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSPIM_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FSPIM_DEBUG_TAG, format, ##__VA_ARGS__)

/************************** Variable Definitions *****************************/

/************************** Function Prototypes ******************************/


/**
 * @name: FSpimSetOptions
 * @msg: 设置FSPIM驱动的配置选项
 * @return {*}
 * @param {FSpim} *instance_p, FSPIM驱动控制数据
 * @param {u32} options, 配置选项，参考FSPIM_NUM_OF_SET_OPTIONS
 * @param {void} *data, 配置参数
 * @param {size_t} data_sz, 配置参数的字节数
 */
FError FSpimSetOptions(FSpim *instance_p, u32 options, void *data, size_t data_sz)
{
    FASSERT(instance_p);
    FError ret = FSPIM_SUCCESS;
    uintptr base_addr = instance_p->config.base_addr;

    if (FT_COMPONENT_IS_READY != instance_p->is_ready)
    {
        FSPIM_ERROR("spi ctrl not ready !!!");
        return FSPIM_ERR_NOT_READY;
    }

    switch (options)
    {
        case FSPIM_SET_OPTION_SPEED:
            FASSERT(sizeof(u32) == data_sz);
            u32 speed = (u32)(uintptr)data;
            if (instance_p->config.max_freq_hz < speed)
            {
                FSPIM_ERROR("speed %d is not support !!!", speed);
                ret = FSPIM_ERR_INVAL_PARAM;                
            }
            else
            {
                ret = FSpimSetSpeed(base_addr, speed);
            }
            break;
        case FSPIM_SET_OPTION_N_BYTES:
            FASSERT(sizeof(u32) == data_sz);
            u32 n_bytes = (u32)(uintptr)data;
            if (FSPIM_MAX_BYTES_NUM <= n_bytes)
            {
                FSPIM_ERROR("%d-bytes transfer is not support !!!", n_bytes);
                ret = FSPIM_ERR_INVAL_PARAM;
            }
            else
            {
                instance_p->config.n_bytes = n_bytes;
            }
            break;
        case FSPIM_SET_OPTION_TRANS_MODE:
            FASSERT(sizeof(u32) == data_sz);
            u32 trans_mode = (u32)(uintptr)data;
            if (FSPIM_TRANS_MODE_MAX <= trans_mode)
            {
                FSPIM_ERROR("transfer mode 0x%x is not support !!!", trans_mode);
                ret = FSPIM_ERR_INVAL_PARAM;
            }
            else
            {
                instance_p->config.trans_mode = trans_mode;
                FSpimSetTransMode(base_addr, trans_mode);
            }
            break;
        case FSPIM_SET_OPTION_SELECT_SLAVE:
            FASSERT(sizeof(u32) == data_sz);
            u32 slave_dev_id = (u32)(uintptr)data;
            if (FSPIM_NUM_OF_SLAVE_DEV <= slave_dev_id)
            {
                FSPIM_ERROR("selected slave dev %d is not support !!!", slave_dev_id);
                ret = FSPIM_ERR_INVAL_PARAM;
            }
            else
            {
                instance_p->config.slave_dev_id = slave_dev_id;
                FSpimSelSlaveDev(base_addr, slave_dev_id);
                FSpimSetSlaveEnable(base_addr, TRUE);
            }
            break;
        default:
            break;
    }

    return ret;
}

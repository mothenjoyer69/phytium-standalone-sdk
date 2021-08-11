/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-08-09 16:58:47
 * @LastEditTime: 2021-08-10 09:11:13
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#ifndef BSP_DRIVERS_F_MCI_H
#define BSP_DRIVERS_F_MCI_H

#ifdef __cplusplus
extern "C"
{
#endif

#include "ft_types.h"
#include "ft_debug.h"

typedef struct
{
    u32 instanceId;/* mci 控制器id */
    u32 baseAddr;  /* 寄存器基地址 */    
}MciHostConfig;

typedef struct
{
    MciHostConfig config; /* mci 配置 */
    u32 isReady; /* mci 初始化完成标志 */
} MciHostCtrl;

const MciHostConfig *MciLookupConfig(u32 instanceId);
u32 MciHostInit(MciHostCtrl *pHost, const MciHostConfig *pConfig);
void MciHostDeInit(MciHostCtrl *pHost);

#define MCI_SUCCESS           FT_SUCCESS  
#define MCI_ERR_TIMEOUT       FT_MAKE_ERRCODE(ErrModBsp, ErrBspMci, BIT(0))

#define MCI_DEBUG_TAG "MCI"
#define MCI_ERROR(format, ...)   FT_DEBUG_PRINT_E(MCI_DEBUG_TAG, format, ##__VA_ARGS__)
#define MCI_INFO(format, ...)    FT_DEBUG_PRINT_I(MCI_DEBUG_TAG, format, ##__VA_ARGS__)
#define MCI_DEBUG(format, ...)   FT_DEBUG_PRINT_D(MCI_DEBUG_TAG, format, ##__VA_ARGS__)

#define MCI_TIMEOUT              500  /* timeout for retries */

#ifdef __cplusplus
}
#endif

#endif
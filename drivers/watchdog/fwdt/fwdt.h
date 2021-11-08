/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-8-26 10:27:00
 * @LastEditTime: 2021-11-05 11:23:43
 * @Description:  This files is for wdt ctrl function definition
 * 
 * @Modify History: 
 *  Ver   Who         Date         Changes
 * ----- ------      --------    --------------------------------------
 * 1.0   Wangxiaodong 2021/8/26   init
 * 1.1   Wangxiaodong 2021/11/5    restruct
 */
#ifndef BSP_DRIVERS_FWDT_H
#define BSP_DRIVERS_FWDT_H

#ifdef __cplusplus
extern "C"
{
#endif

#include "ft_types.h"
#include "ft_debug.h"
#include "ft_error_code.h"
#include "kernel.h"
#include "ft_assert.h"

typedef struct
{
    u32 instance_id;/* wdt id */
    uintptr refresh_base_addr;/* wdt更新寄存器基地址 */
    uintptr control_base_addr;/* wdt控制寄存器基地址 */
    u32 irq_num;/* wdt中断号 */
    u32 irq_prority;/* wdt中断优先级 */
    const char *instance_name;/* instance name */
}FWdtConfig;/* wdt配置 */

typedef struct
{
    FWdtConfig config;/* wdt配置 */
    u32 is_ready;/* wdt初始化完成标志 */
}FWdtCtrl;

#define FWDT_SUCCESS          FT_SUCCESS  
#define FWDT_ERR_INVAL_PARM   FT_MAKE_ERRCODE(ErrModBsp, ErrBspWdt, BIT(1))

#define FWDT_DEBUG_TAG "WDT"
#define FWDT_ERROR(format, ...)   FT_DEBUG_PRINT_E(FWDT_DEBUG_TAG, format, ##__VA_ARGS__)
#define FWDT_INFO(format, ...) FT_DEBUG_PRINT_I(FWDT_DEBUG_TAG, format, ##__VA_ARGS__)
#define FWDT_DEBUG(format, ...) FT_DEBUG_PRINT_D(FWDT_DEBUG_TAG, format, ##__VA_ARGS__)

typedef void (* FWdtIntHandler)(s32 vector, void *param);

/* set wdt timeout interrupt handler*/
u32 FWdtSetupInterrupt(FWdtCtrl *pctrl, FWdtIntHandler wdt_handler);

/* wdt config init */
const FWdtConfig *FWdtLookupConfig(u32 instance_id);

/* set wdt timeout value*/
u32 FWdtSetTimeout(FWdtCtrl *pCtrl, u32 timeout);

/* feed the wdt */
u32 FWdtRefresh(FWdtCtrl *pCtrl);

/* start wdt*/
u32 FWdtStart(FWdtCtrl *pCtrl);

/* stop wdt*/
u32 FWdtStop(FWdtCtrl *pCtrl);


#ifdef __cplusplus
}
#endif

#endif
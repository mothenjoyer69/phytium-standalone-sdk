/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-8-25 13:47:51
 * @LastEditTime: 2021-11-05 15:31:13
 * @Description:  This files is for wdt ctrl function implementation
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   Wangxiaodong   2021/8/25   init
 * 1.1   Wangxiaodong   2021/11/5   restruct
 */
#include <generic_timer.h>
#include <kernel.h>
#include "parameters.h"
#include "ft_types.h"
#include "ft_error_code.h"
#include "ft_debug.h"
#include "fwdt.h"
#include "fwdt_hw.h"

/* max timeout = 0xFFFFFFFF/ WDT_CLK = 89 */
#define FWDT_MAX_TIMEOUT 89

/**
 * @name: FWdtSetTimeout
 * @msg: Set Timeout Value 
 * @return {u32} timeout set status, WDT_ERR_TIMEOUT or WDT_SUCCESS.
 * @param {WdtCtrl} *pctrl, pointer to a WdtCtrl structure that contains
  *                the configuration information for the specified wdt module.
 * @param {u32} timeout, represent in seconds, this parameter must be a number between 1 and 89.
 */
u32 FWdtSetTimeout(FWdtCtrl *pctrl, u32 timeout)
{
    FT_ASSERTNONVOID(pctrl != NULL);
    if (timeout > FWDT_MAX_TIMEOUT)
    {
        FWDT_ERROR("timeout value is invalid, default 1s \n");
        return FWDT_ERR_INVAL_PARM;
    }
    uintptr base_addr = pctrl->config.control_base_addr;
    FWDT_SET_TIMEOUT(base_addr, timeout);
    pctrl->is_ready = FT_COMPONENT_IS_READY;
    return FWDT_SUCCESS;
}

/**
 * @name: FWdtRefresh
 * @msg: Refresh watchdog
 * @return {u32} status
 * @param {*} 
 */
u32 FWdtRefresh(FWdtCtrl *pctrl)
{
    FT_ASSERTNONVOID(pctrl != NULL);
    uintptr base_addr = pctrl->config.refresh_base_addr;
    FWDT_REFRESH(base_addr, FWDT_REFRESH_VALUE);
    return FWDT_SUCCESS;
}

/**
 * @name: FWdtStart
 * @msg: Start watchdog
 * @return {u32} status
 * @param {*} 
 */
u32 FWdtStart(FWdtCtrl *pctrl)
{
    FT_ASSERTNONVOID(pctrl != NULL);
    FT_ASSERTNONVOID(pctrl->is_ready == FT_COMPONENT_IS_READY);
    uintptr base_addr = pctrl->config.control_base_addr;
    FWDT_START(base_addr, FWDT_SBSA_GWDT_WCS_EN);
    pctrl->is_ready = FT_COMPONENT_IS_STARTED;
    return FWDT_SUCCESS;
}

/**
 * @name: FWdtStop
 * @msg: Stop watchdog
 * @return {u32} status
 * @param {WdtCtrl} *pctrl,  pointer to a WdtCtrl structure that contains
  *                the configuration information for the specified wdt module.
 */
u32 FWdtStop(FWdtCtrl *pctrl)
{
    FT_ASSERTNONVOID(pctrl != NULL);
    uintptr base_addr = pctrl->config.control_base_addr;
    FWDT_STOP(base_addr, FWDT_STOP_VALUE);
    return FWDT_SUCCESS;
}

/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-10-20 22:05:37
 * @LastEditTime: 2021-11-15 14:41:08
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include "ft_assert.h"
#include "ft_debug.h"

#include "fgmac.h"
#include "fgmac_hw.h"


/***************************** Include Files *********************************/

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/

/***************** Macros (Inline Functions) Definitions *********************/
#define FGMAC_DEBUG_TAG "FGMAC-HW"
#define FGMAC_ERROR(format, ...)   FT_DEBUG_PRINT_E(FGMAC_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGMAC_WARN(format, ...)    FT_DEBUG_PRINT_W(FGMAC_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGMAC_INFO(format, ...)    FT_DEBUG_PRINT_I(FGMAC_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGMAC_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FGMAC_DEBUG_TAG, format, ##__VA_ARGS__)

/************************** Function Prototypes ******************************/

/**
 * @name: FGmacGetMacAddr
 * @msg: 获取FGMAC控制器配置的MAC地址
 * @return {*}
 * @param {uintptr} base_addr 控制器寄存器基地址
 * @param {FGmacMacAddr} mac_addr 配置的MAC地址
 */
void FGmacGetMacAddr(uintptr base_addr, FGmacMacAddr mac_addr)
{
    u32 mac_high = FGMAC_READ_REG32(base_addr, FGMAC_MAC_ADDR0_UPPER16BIT_OFFSET);
    u32 mac_low = FGMAC_READ_REG32(base_addr, FGMAC_MAC_ADDR0_LOWER32BIT_OFFSET);

    /* get lower 32 bits of mac addr */
	mac_addr[0] = (u8)(mac_low & 0xff);
	mac_addr[1] = (u8)((mac_low >> 8) & 0xff);
	mac_addr[2] = (u8)((mac_low >> 16) & 0xff);
	mac_addr[3] = (u8)((mac_low >> 24) & 0xff);

    /* get upper 16 bits of mac addr */
	mac_addr[4] = (u8)(mac_high & 0xff);
	mac_addr[5] = (u8)((mac_high >> 8) & 0xff);

    return;
}

/**
 * @name: FGmacSetMacAddr
 * @msg: 设置FGMAC控制器的MAC地址
 * @return {*}
 * @param {uintptr} base_addr 控制器寄存器基地址
 * @param {FGmacMacAddr} mac_addr 配置的MAC地址
 */
void FGmacSetMacAddr(uintptr base_addr, const FGmacMacAddr mac_addr)
{
    u32 reg_val;

    reg_val = ((u32)mac_addr[5] << 8) | (u32)mac_addr[4];
    FGMAC_WRITE_REG32(base_addr, FGMAC_MAC_ADDR0_UPPER16BIT_OFFSET, reg_val);
    reg_val = ((u32)mac_addr[3] << 24) | ((u32)mac_addr[2] << 16) | ((u32)mac_addr[1] << 8) | mac_addr[0];
    FGMAC_WRITE_REG32(base_addr, FGMAC_MAC_ADDR0_LOWER32BIT_OFFSET, reg_val);

    return;
}

/**
 * @name: FGmacSoftwareReset
 * @msg: 触发FGMAC控制器软件复位
 * @return {*}
 * @param {uintptr} base_addr 控制器寄存器基地址
 * @param {int} timeout 等待复位完成的状态检测周期数目
 */
FError FGmacSoftwareReset(uintptr base_addr, int timeout)
{
    FT_ASSERTZERONUM(timeout > 1); /* 至少等待一个周期 */
    u32 reg_val;

    FGMAC_SET_REG32(base_addr, FGMAC_DMA_BUS_MODE_OFFSET, FGMAC_DMA_BUS_SWR);
    do
    {
        reg_val = FGMAC_READ_REG32(base_addr, FGMAC_DMA_BUS_MODE_OFFSET);
    } while ((reg_val & FGMAC_DMA_BUS_SWR) && (--timeout > 0));

    if ((0 >= timeout) && (reg_val & FGMAC_DMA_BUS_SWR))
    {
        FGMAC_ERROR("reset dma timeout !!!");
        return FGMAC_ERR_TIMEOUT;
    }

    return FGMAC_SUCCESS;
}

FError FGmacFlushTxFifo(uintptr base_addr, int timeout)
{
    FT_ASSERTZERONUM(timeout > 1); /* 至少等待一个周期 */
    u32 reg_val;

    FGMAC_SET_REG32(base_addr, FGMAC_DMA_OP_OFFSET, FGMAC_DMA_OP_FTF);

    do
    {
        reg_val = FGMAC_READ_REG32(base_addr, FGMAC_DMA_OP_OFFSET);
    } while ((reg_val & FGMAC_DMA_OP_FTF) && (--timeout > 0));

    if ((0 >= timeout) && (reg_val & FGMAC_DMA_OP_FTF))
    {
        FGMAC_ERROR("flush tx fifo timeout !!!");
        return FGMAC_ERR_TIMEOUT;
    }

    return FGMAC_SUCCESS;    
}

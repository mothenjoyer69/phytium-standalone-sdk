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
 * FilePath: fnand_test.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:45:33
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */


#include "fnand.h"
#include "parameters.h"
#include "ft_io.h"
#include "fsleep.h"
#include "interrupt.h"
#include "ft_debug.h"
#define FNAND_TEST_DEBUG_TAG "FNAND_TEST"
#define FNAND_TEST_ERROR(format, ...) FT_DEBUG_PRINT_E(FNAND_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define FNAND_TEST_DEBUG_I(format, ...) FT_DEBUG_PRINT_I(FNAND_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define FNAND_TEST_DEBUG_W(format, ...) FT_DEBUG_PRINT_W(FNAND_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define FNAND_TEST_DEBUG_E(format, ...) FT_DEBUG_PRINT_E(FNAND_TEST_DEBUG_TAG, format, ##__VA_ARGS__)

#define SELECT_NAND_ADDR 0
#define PHY_ADDR_LENGTH 4096

FNand fnand_test;
struct FNandDmaDescriptor dma_descript;
u8 phy_addr[PHY_ADDR_LENGTH] __attribute__((aligned(32)));

volatile static u8 finish_end = 0;

static void FNandCmdFinishEndIrq(void *args)
{
    finish_end = 1;
}

static FError FNandCmdFinishEnd(void *args)
{
    u32 timeout_cnt = 0;
    while (finish_end == 0)
    {
        if (timeout_cnt++ >= 1000)
        {
            FNAND_TEST_DEBUG_E("Wait Irq is timeout");
            return FNAND_CMD_TIMEOUT;
        }
        fsleep_millisec(1);
    }

    finish_end = 0;
    return FT_SUCCESS;
}

static void FNandTestInit(void)
{
    FNAND_TEST_DEBUG_I("dma_descript addr %p ", &dma_descript);
    FNAND_TEST_DEBUG_I("phy_addr addr %p", phy_addr);
    FNandCfgInitialize(&fnand_test, FNandLookupConfig(FNAND_INSTANCE0), &dma_descript, FNAND_WORK_MODE_ISR);
    FNandSetHandler(&fnand_test, FNAND_CMD_FINISH_END_SELECT, FNandCmdFinishEndIrq, NULL);
    FNandCmdFinishCallBackRegister(&fnand_test, FNandCmdFinishEnd, NULL);
    // 添加中断
    InterruptSetPriority(fnand_test.config.irq_num, 0);
    InterruptInstall(fnand_test.config.irq_num, FNandIrqHandler, &fnand_test, "fnand");
    InterruptUmask(fnand_test.config.irq_num);

    FtDumpHexByte((u8 *)fnand_test.config.base_address, 0xff);
}

void FNandTest(void)
{

    FError ret;
    u32 i;

    *(u32 *)0x2807E0C0 = 0x0;
    FNAND_TEST_DEBUG_I("Reg[0x2807E000]=0x%x\r\n", FtIn32(0x2807E000));
    FtOut32(0x32B300FC, 0x41);  /* pad复用: gpio66/nfc_wp 复用关系 */
    FtOut32(0x32B30100, 0x141); /* pad复用: gpio67/nfc_dqs 复用关系. toggle接口要用 */

    FNandTestInit();
    FToggleNandInit(&fnand_test, &dma_descript, phy_addr, PHY_ADDR_LENGTH);
}

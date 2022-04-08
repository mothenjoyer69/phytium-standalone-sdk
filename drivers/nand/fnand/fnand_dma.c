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
 * FilePath: fnand_dma.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 08:56:22
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */


#include "fnand_dma.h"
#include "fnand.h"
#include "fnand_toggle.h"
#include "ft_error_code.h"
#include "ft_debug.h"
#include <string.h>
#include <stdio.h>
#define FNAND_DMA_DEBUG_TAG "FNAND_DMA"
#define FNAND_DMA_DEBUG_I(format, ...) FT_DEBUG_PRINT_I(FNAND_DMA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FNAND_DMA_DEBUG_W(format, ...) FT_DEBUG_PRINT_W(FNAND_DMA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FNAND_DMA_DEBUG_E(format, ...) FT_DEBUG_PRINT_E(FNAND_DMA_DEBUG_TAG, format, ##__VA_ARGS__)

void FNandDmaDump(struct FNandDmaDescriptor *descriptor_p)
{
    FNAND_DMA_DEBUG_I("Phytium NFC cmd dump:\n");
    FNAND_DMA_DEBUG_I("cmd0:%x, cmd1:%x, ctrl:%x, page_cnt:%d\n",
                      descriptor_p->cmd0, descriptor_p->cmd1, descriptor_p->cmd_ctrl.ctrl, descriptor_p->page_cnt);
    FNAND_DMA_DEBUG_I("mem_addr_first:%02x %02x %02x %02x %02x\n",
                      descriptor_p->mem_addr_first[0], descriptor_p->mem_addr_first[1], descriptor_p->mem_addr_first[2], descriptor_p->mem_addr_first[3], descriptor_p->mem_addr_first[4]);
    FNAND_DMA_DEBUG_I("addr:%02x %02x %02x %02x %02x\n",
                      descriptor_p->addr[0], descriptor_p->addr[1], descriptor_p->addr[2], descriptor_p->addr[3], descriptor_p->addr[4]);
}

static void FNandAddrCorrect(struct FNandDmaDescriptor *descriptor_p,
                             u8 *addr_p,
                             u32 addr_length)
{
    int i, j;
    if (addr_length == 0 || addr_p == NULL)
    {
        FNAND_DMA_DEBUG_I("addr_p is null ,Calibration is not required ");
        return;
    }

    if (addr_length >= FNAND_NFC_ADDR_MAX_LEN)
    {
        memcpy(descriptor_p->addr, addr_p, FNAND_NFC_ADDR_MAX_LEN);
        descriptor_p->cmd_ctrl.nfc_ctrl.addr_cyc = FNAND_NFC_ADDR_MAX_LEN;
        return;
    }

    descriptor_p->cmd_ctrl.nfc_ctrl.addr_cyc = 0;
    for (i = addr_length - 1, j = FNAND_NFC_ADDR_MAX_LEN - 1; i >= 0; i--, j--)
    {
        descriptor_p->addr[j] = addr_p[i];
        descriptor_p->cmd_ctrl.nfc_ctrl.addr_cyc++;
    }
}

FError FNandDmaPack(FNandCmdFormat *cmd_format,
                    struct FNandDmaDescriptor *descriptor_p,
                    u8 *addr_p,
                    u32 addr_length,
                    uintptr phy_address,
                    u32 phy_bytes_length,
                    u32 target_addr,
                    u8 contiune_dma)
{
    u32 i;
    FASSERT(cmd_format != NULL);
    FASSERT(descriptor_p != NULL);
    FASSERT(target_addr <= 4);

    descriptor_p->cmd_ctrl.ctrl = 0;

    /* cmd */

    if (cmd_format->end_cmd == TOGGLE_END_CMD_NONE)
    {
        descriptor_p->cmd1 = cmd_format->start_cmd;
        descriptor_p->cmd0 = 0;
    }
    else
    {
        descriptor_p->cmd0 = cmd_format->start_cmd;
        descriptor_p->cmd1 = cmd_format->end_cmd;
        descriptor_p->cmd_ctrl.nfc_ctrl.dbc = 1;
    }

    /* addr */
    FNandAddrCorrect(descriptor_p, addr_p, addr_length);
    descriptor_p->cmd_ctrl.nfc_ctrl.cmd_type = cmd_format->cmd_type;

    if (contiune_dma)
    {
        descriptor_p->cmd_ctrl.nfc_ctrl.nc = 1;
    }

    descriptor_p->cmd_ctrl.nfc_ctrl.csel = (0xf ^ (1 << target_addr));

    if (phy_address && (phy_bytes_length > 0))
    {
        descriptor_p->cmd_ctrl.nfc_ctrl.dc = 1;
        for (i = 0; i < FNAND_NFC_ADDR_MAX_LEN; i++)
        {
            descriptor_p->mem_addr_first[i] = phy_address >> (8 * i) & 0xff;
        }
        descriptor_p->page_cnt = phy_bytes_length;
    }

    if (cmd_format->auto_rs)
        descriptor_p->cmd_ctrl.nfc_ctrl.auto_rs = 1;

    if (cmd_format->ecc_en)
        descriptor_p->cmd_ctrl.nfc_ctrl.ecc_en = 1;

    FNandDmaDump(descriptor_p);

    return FT_SUCCESS;
}

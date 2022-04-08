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
 * FilePath: fsdio_trans_example.c
 * Date: 2022-02-10 14:53:41
 * LastEditTime: 2022-02-17 17:42:09
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include <stdio.h>
#include <string.h>

#include "ft_assert.h"
#include "ft_debug.h"
#include "fsleep.h"
#include "interrupt.h"

#include "fsdio.h"
#include "fsdio_hw.h"

#include "fsdio_sdcard.h"
#include "fsdio_trans_example.h"

static FSdio fsdio_host;
static FSdcard fsdio_card;
static const u32 instance_id = FSDIO_HOST_INSTANCE_0;

#define FSDIO_DEBUG_TAG "FSDIO-TRANS"
#define FSDIO_ERROR(format, ...)   FT_DEBUG_PRINT_E(FSDIO_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSDIO_WARN(format, ...)    FT_DEBUG_PRINT_W(FSDIO_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSDIO_INFO(format, ...)    FT_DEBUG_PRINT_I(FSDIO_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSDIO_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FSDIO_DEBUG_TAG, format, ##__VA_ARGS__)

FError FSdioSetupInterrupt(FSdio *instance_p)
{
    FASSERT(instance_p);
    FSdioConfig *config_p = &instance_p->config;
    uintptr base_addr = config_p->base_addr;
    u32 reg_val;

    /* disable all interrupt (general intr & idma intr) */
    FSdioSetInterruptMask(base_addr, FSDIO_GENERAL_INTR, FSDIO_INT_ALL, FALSE);
    FSdioSetInterruptMask(base_addr, FSDIO_IDMA_INTR, FSDIO_DMAC_INT_ALL, FALSE);

    /* clear interrupt status */
    reg_val = FSDIO_READ_REG(base_addr, FSDIO_REG_RAW_INTS_OFFSET);
    FSDIO_WRITE_REG(base_addr, FSDIO_REG_RAW_INTS_OFFSET, reg_val);
    reg_val = FSDIO_READ_REG(base_addr, FSDIO_REG_DMAC_STATUS_OFFSET);
    FSDIO_WRITE_REG(base_addr, FSDIO_REG_DMAC_STATUS_OFFSET, reg_val); 

    /* register intr, attach interrupt handler */
    InterruptSetPriority(config_p->irq_num, 0);
    InterruptInstall(config_p->irq_num, FSdioInterruptHandler, instance_p, "FSDIO");

    /* umask and enable fsdio interrupt */
    InterruptUmask(config_p->irq_num); 

    /* enable some interrupts */
    reg_val = FSDIO_INT_CD_BIT | FSDIO_INT_CMD_BIT | FSDIO_INT_DTO_BIT | 
              FSDIO_INT_RCRC_BIT | FSDIO_INT_DCRC_BIT | FSDIO_INT_RTO_BIT |
              FSDIO_INT_DRTO_BIT | FSDIO_INT_HTO_BIT | FSDIO_INT_SBE_BCI_BIT |
              FSDIO_INT_EBE_BIT | FSDIO_INT_RE_BIT | FSDIO_INT_HLE_BIT;
    FSdioSetInterruptMask(base_addr, FSDIO_GENERAL_INTR, reg_val, TRUE);

    reg_val = FSDIO_DMAC_INT_ENA_NIS | FSDIO_DMAC_INT_ENA_RI |
              FSDIO_DMAC_INT_ENA_TI;
    FSdioSetInterruptMask(base_addr, FSDIO_IDMA_INTR, reg_val, TRUE);

    /* enable global intrrupt flag */
    FSDIO_SET_BITS(base_addr, FSDIO_REG_CNTRL_OFFSET, FSDIO_CNTRL_INT_ENABLE);

    /* disable generation of busy clear interrupt */
    FSDIO_CLR_BITS(base_addr, FSDIO_REG_CARD_THRCTL_OFFSET, FSDIO_CARD_THRCTL_BUSY_CLR);

    return FSDIO_SUCCESS;
}

int FSdioHostInit(void)
{
    FSdio *instance_p = &fsdio_host;
    const FSdioConfig *input_config_p = FSdioLookupConfig(instance_id);
    FError ret = FSDIO_SUCCESS;

    memset(instance_p, 0, sizeof(*instance_p));
    ret = FSdioCfgInitialize(instance_p, input_config_p);
    if (FSDIO_SUCCESS != ret)
    {
        FSDIO_ERROR("initialize sdio ctrl failed 0x%x", ret);
        return -1;
    }

    ret = FSdioSetupInterrupt(instance_p);
    if (FSDIO_SUCCESS != ret)
    {
        FSDIO_ERROR("initialize sdio interrupt failed 0x%x", ret);
        return -2;
    }

    return 0;
}

int FSdioHostDetectCard(void)
{
    FSdio *instance_p = &fsdio_host;
    FSdcard *card_p = &fsdio_card;

    return FSdioDetectCard(instance_p, card_p);
}
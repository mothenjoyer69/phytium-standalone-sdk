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
 * FilePath: fnand.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 08:57:11
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */


#include "fnand.h"
#include "fnand_hw.h"
#include "stdio.h"
#include "string.h"
#include "fnand_toggle.h"

#include "ft_debug.h"
#define FNAND_DEBUG_TAG "FNAND"
#define FNAND_DEBUG_I(format, ...) FT_DEBUG_PRINT_I(FNAND_DEBUG_TAG, format, ##__VA_ARGS__)
#define FNAND_DEBUG_W(format, ...) FT_DEBUG_PRINT_W(FNAND_DEBUG_TAG, format, ##__VA_ARGS__)
#define FNAND_DEBUG_E(format, ...) FT_DEBUG_PRINT_E(FNAND_DEBUG_TAG, format, ##__VA_ARGS__)

extern void FNandHwInit(FNand *instance_p);

/**
 * @name: FNandAddrCorrect
 * @description: Converts a small - end address to a large - end address 
 * @param {FNand} *instance_p
 * @param {u8} *addr
 * @param {u32} addr_length
 * @return {*}
 */
static void FNandAddrCorrect(FNand *instance_p, struct FNandDmaDescriptor *descriptor_p)
{
    u32 len;
    u8 *addr_p;
    int i, j;
    addr_p = descriptor_p->addr;
    if (descriptor_p->cmd_ctrl.nfc_ctrl.addr_cyc == 0)
    {
        return;
    }

    if (descriptor_p->cmd_ctrl.nfc_ctrl.addr_cyc == 5)
    {
        return;
    }

    len = descriptor_p->cmd_ctrl.nfc_ctrl.addr_cyc > FNAND_NFC_ADDR_MAX_LEN ? FNAND_NFC_ADDR_MAX_LEN : descriptor_p->cmd_ctrl.nfc_ctrl.addr_cyc;

    for (i = len - 1, j = FNAND_NFC_ADDR_MAX_LEN - 1; i >= 0; i--, j--)
    {
        addr_p[j] = addr_p[i];
        addr_p[i] = 0;
    }

    return;
}

u32 FNandWaitBusy(FNand *instance_p)
{
    FASSERT(instance_p != NULL);
    FASSERT(instance_p->is_ready == FT_COMPONENT_IS_READY);
    FNandConfig *config_p;
    config_p = &instance_p->config;

    return FNAND_READREG(config_p->base_address, FNAND_STATE_OFFSET) & FNAND_STATE_BUSY_OFFSET;
}

FError FNandSendCmd(FNand *instance_p, struct FNandDmaDescriptor *descriptor_p)
{
    FNandConfig *config_p;
    u32 timeout_cnt = 0;
    FASSERT(instance_p != NULL);
    FASSERT(instance_p->is_ready == FT_COMPONENT_IS_READY);
    config_p = &instance_p->config;

    //FNandDmaDump(descriptor_p) ;
    FNandHwReset(instance_p);

    if (0 != FNandWaitBusy(instance_p))
    {
        FNAND_DEBUG_E("Nand is busy");
        return FNAND_IS_BUSY;
    }

    FNAND_WRITEREG(config_p->base_address, FNAND_MADDR0_OFFSET, ((uintptr)descriptor_p) & FNAND_MADDR0_DT_LOW_ADDR_MASK);
    FNAND_CLEARBIT(config_p->base_address, FNAND_MADDR1_OFFSET, FNAND_MADDR1_DT_HIGH_8BITADDR_MASK);
    FNAND_SETBIT(config_p->base_address, FNAND_MADDR1_OFFSET, ((uintptr)descriptor_p >> 32) & FNAND_MADDR1_DT_HIGH_8BITADDR_MASK);

    if (instance_p->work_mode == FNAND_WORK_MODE_ISR)
    {
        FNandIrqEnable(instance_p, FNAND_INTRMASK_CMD_FINISH_MASK);
    }

    FNAND_SETBIT(config_p->base_address, FNAND_MADDR1_OFFSET, FNAND_MADDR1_DMA_EN_MASK);

    if (instance_p->work_mode == FNAND_WORK_MODE_POLL)
    {
        while (0 == (FNAND_READREG(config_p->base_address, FNAND_STATE_OFFSET) & FNAND_STATE_CMD_PGFINISH_OFFSET))
        {
            if (timeout_cnt++ >= 0xffffff)
            {
                FNAND_DEBUG_E("Nand cmd is send timeout");
                return FNAND_CMD_TIMEOUT;
            }
        }
    }
    else
    {
        if (instance_p->cmd_finish_callback)
        {
            return instance_p->cmd_finish_callback(instance_p->callback_arg);
        }
    }

    return FT_SUCCESS;
}

void FNandCmdFinishCallBackRegister(FNand *instance_p, FError (*cmd_finish_callback)(void *callback_arg), void *args)
{
    FASSERT(instance_p != NULL);
    FASSERT(instance_p->is_ready == FT_COMPONENT_IS_READY);

    instance_p->cmd_finish_callback = cmd_finish_callback;
    instance_p->callback_arg = args;
}

void FNandDataTimingUpdate(FNand *instance_p)
{
    FNandConfig *config_p;
    const u16 *target_timming_data = NULL;
    u32 i, val = 0;
    u32 reg;
    FASSERT(instance_p != NULL);
    FASSERT(instance_p->is_ready == FT_COMPONENT_IS_READY);
    config_p = &instance_p->config;

    FNandSetOption(instance_p, FNAND_OPS_INTER_MODE_SELECT, config_p->inter_mode);

    FNAND_DEBUG_I("inter_mode is %x ", config_p->inter_mode);
    FNAND_DEBUG_I("timing_mode is %x ", config_p->timing_mode);

    switch (config_p->inter_mode)
    {
    case FNAND_ASYN_SDR:
        FNAND_DEBUG_I("FNAND_ASYN_SDR");
        if (0 == (config_p->timing_mode & 0xf))
        {
            FNAND_DEBUG_I("FNAND_ASYN_SDR mode0");
            target_timming_data = fnand_timing_asy_mode0;
            FNandSetOption(instance_p, FNAND_OPS_SAMPLE_PHASE_SELECT, 1);
            reg = FNAND_ASY_TIMING0_OFFSET;
        }

        for (i = 0; i < FNAND_TIMING_ASY_NUM; i++)
        {
            val = (val << 16) + target_timming_data[i];
            if (i % 2)
            {
                FNAND_WRITEREG(config_p->base_address, reg, val);
                val = 0;
                reg += 4;
            }
        }

        break;
    case FNAND_ONFI_DDR:

        break;
    case FNAND_TOG_ASYN_DDR:
        FNAND_DEBUG_I("FNAND_TOG_ASYN_DDR");
        reg = FNAND_TOG_TIMING13_OFFSET;
        FNAND_WRITEREG(config_p->base_address, FNAND_INTERVAL_OFFSET, FNAND_INTERVAL_TIME_MAKE(0xc8));

        target_timming_data = fnand_timing_tog_ddr_mode0;
        FNandSetOption(instance_p, FNAND_OPS_SAMPLE_PHASE_SELECT, 8);

        for (i = 0; i < FNAND_TIMING_TOG_NUM; i++)
        {
            val = (val << 16) + target_timming_data[i];
            if (i % 2)
            {
                FNAND_WRITEREG(config_p->base_address, reg, val);
                val = 0;
                reg += 4;
            }
        }

        break;
    }
}

FError FNandCfgInitialize(FNand *instance_p,
                          FNandConfig *config_p,
                          struct FNandDmaDescriptor *descriptor_p,
                          u32 work_mode)
{
    /* Assert arguments */
    FASSERT(instance_p != NULL);
    FASSERT(config_p != NULL);
    FASSERT(work_mode <= FNAND_WORK_MODE_ISR);

    /* Clear instance memory and make copy of configuration */
    memset(instance_p, 0, sizeof(FNand));
    memcpy(&instance_p->config, config_p, sizeof(FNandConfig));

    instance_p->is_ready = FT_COMPONENT_IS_READY;

    instance_p->work_mode = work_mode;

    FNandHwInit(instance_p);
    FNandDataTimingUpdate(instance_p);

    return (FT_SUCCESS);
}

FError FNandEraseBlock(FNand *instance_p,
                       u32 block_num,
                       u32 target_addr)
{
    u8 nand_status;
    u8 status;
    u32 page;
    FError ret;
    struct FNandDmaDescriptor descriptor = {0};

    /* Assert arguments */
    FASSERT(instance_p != NULL);
    FASSERT(instance_p->is_ready == FT_COMPONENT_IS_READY);

    ret = FToggleReadStatus(instance_p, &descriptor, &status, target_addr);
    if (ret != FT_SUCCESS)
    {
        FNAND_DEBUG_E("FToggleReadStatus is error %x", ret);
        return FNAND_CMD_FAIL;
    }

    page = block_num * instance_p->nand_geometry[target_addr].pages_per_block;
    ret = FToggleErasePage(instance_p, &descriptor, page, target_addr);
    if (ret != FT_SUCCESS)
    {
        FNAND_DEBUG_E("FToggleErasePage is error %x", ret);
        return FNAND_CMD_FAIL;
    }

    ret = FToggleReadStatus(instance_p, &descriptor, &status, target_addr);
    if (ret != FT_SUCCESS)
    {
        FNAND_DEBUG_E("FToggleReadStatus 2 is error %x", ret);
        return FNAND_CMD_FAIL;
    }

    if (status & 0x1)
    {
        return FNAND_READ_STATUS_ERROR;
    }

    return FT_SUCCESS;
}

FError FNandReadSpareBytes(FNand *instance_p, u32 page, u8 *buffer_p, u32 buffer_length, u32 target_addr)
{
    u32 col;
    u32 length;
    u32 status;
    FError ret;
    struct FNandDmaDescriptor descriptor;
    FASSERT(buffer_p != NULL);

    col = instance_p->nand_geometry[target_addr].bytes_per_page;
    length = instance_p->nand_geometry[target_addr].spare_bytes_per_page;

    ret = FToggleReadPage(instance_p, &descriptor, col, page, instance_p->data_buffer, length, target_addr);
    if (ret != FT_SUCCESS)
    {
        FNAND_DEBUG_E("FToggleReadPage is error %x in spare", ret);
        return FNAND_CMD_FAIL;
    }

    length = (buffer_length > instance_p->nand_geometry[target_addr].spare_bytes_per_page) ? instance_p->nand_geometry[target_addr].spare_bytes_per_page : buffer_length;
    memcpy(buffer_p, instance_p->data_buffer, length);
    return FT_SUCCESS;
}

FError FNandWriteSpareBytes(FNand *instance_p, u32 page, u8 *buffer_p, u32 buffer_length, u32 target_addr)
{
    u32 col;
    u32 length;
    u32 status;
    FError ret;
    struct FNandDmaDescriptor descriptor;

    FASSERT(buffer_p != NULL);

    col = instance_p->nand_geometry[target_addr].bytes_per_page;
    length = (instance_p->nand_geometry[target_addr].spare_bytes_per_page > buffer_length) ? buffer_length : instance_p->nand_geometry[target_addr].spare_bytes_per_page > buffer_length;
    memcpy(instance_p->data_buffer, buffer_p, length);
    ret = FToggleWirtePage(instance_p, &descriptor, col, page, instance_p->data_buffer, length, target_addr);
    if (ret != FT_SUCCESS)
    {
        FNAND_DEBUG_E("FToggleWirtePage is error %x in spare", ret);
        return FNAND_CMD_FAIL;
    }
    return FT_SUCCESS;
}

/**
 * @description:   This function programs the flash device(s) with data specified in the user
 * buffer. The source and destination address must be aligned to the width of the
 * flash's data bus. It doesn't check for the bad blocks while writing to
 * the flash pages that cross block boundary. User must take care of handling
 * bad blocks.
 * @param buffer_p is the source address to write the data from.
 * @param spare_bytes_p is user buffer which contains buffer to write
 *		                into spare data area. only write to first page
 * @param target_addr is
 * @return {*}
 */

FError FNandWritePage(FNand *instance_p,
                      u64 offset,
                      u32 length,
                      void *buffer_p,
                      u8 *spare_bytes_p,
                      u32 target_addr)
{
    u32 row;
    u16 col;
    u32 partial_bytes;
    u32 num_of_bytes;
    u32 copy_offset;
    u32 status;
    u8 *bufptr;
    u8 *ptr = (u8 *)buffer_p;
    struct FNandDmaDescriptor descriptor[2];
    FError ret;

    FASSERT(instance_p != NULL);
    FASSERT(instance_p->is_ready == FT_COMPONENT_IS_READY);
    FASSERT(buffer_p != NULL);
    FASSERT(length != 0);
    FASSERT((offset + length) < instance_p->nand_geometry[target_addr].device_size);

    instance_p->spare_buffer_p = spare_bytes_p;

    /* Write protect check*/
    row = (u32)(offset / instance_p->nand_geometry[target_addr].bytes_per_page);
    col = (u16)(offset & (instance_p->nand_geometry[target_addr].bytes_per_page - 1));
    partial_bytes = instance_p->nand_geometry[target_addr].bytes_per_page - col;
    num_of_bytes = (partial_bytes < length) ? partial_bytes : length;
    copy_offset = instance_p->nand_geometry[target_addr].bytes_per_page - partial_bytes;

    while (length)
    {
        /*
		 * Partial write, fill the remaining buffer with 0xff
        */
        if (num_of_bytes < instance_p->nand_geometry[target_addr].bytes_per_page)
        {
            bufptr = &instance_p->data_buffer[0];
            memset(bufptr, 0xff, instance_p->nand_geometry[target_addr].bytes_per_page);
            memcpy(bufptr + copy_offset, ptr, num_of_bytes);
        }
        else
        {
            bufptr = ptr;
        }

        if (instance_p->spare_buffer_p)
        {
            ret = FToggleWirtePageWithObb(instance_p, &descriptor[0], col, row, bufptr, instance_p->spare_buffer_p, target_addr);

            if (ret != FT_SUCCESS)
            {
                FNAND_DEBUG_E("FToggleWirtePageWithObb is error %x", ret);
                return FNAND_CMD_FAIL;
            }

            instance_p->spare_buffer_p = NULL;
        }
        else
        {
            ret = FToggleWirtePage(instance_p, &descriptor[0], col, row, bufptr, num_of_bytes, target_addr);

            if (ret != FT_SUCCESS)
            {
                FNAND_DEBUG_E("FToggleWirtePage is error %x", ret);
                return FNAND_CMD_FAIL;
            }
        }

        ptr += num_of_bytes;
        length -= num_of_bytes;
        row++;
        num_of_bytes = (length > instance_p->nand_geometry[target_addr].bytes_per_page) ? instance_p->nand_geometry[target_addr].bytes_per_page : length;
        copy_offset = 0;
    }

    return FT_SUCCESS;
}

FError FNandReadPage(FNand *instance_p,
                     u64 offset,
                     u32 length,
                     void *buffer_p,
                     u8 *spare_bytes_p,
                     u32 target_addr)
{
    u32 row;
    u32 col;
    u32 partial_bytes;
    u32 num_of_bytes;
    u32 partial_page_read = 0;
    u32 copy_offset;
    u8 *bufptr;
    u8 *ptr = (u8 *)buffer_p;
    struct FNandDmaDescriptor descriptor[2];
    FError ret;

    FASSERT(instance_p != NULL);
    FASSERT(instance_p->is_ready == FT_COMPONENT_IS_READY);
    FASSERT(buffer_p != NULL);
    FASSERT(length != 0);
    FASSERT((offset + length) < instance_p->nand_geometry[target_addr].device_size);

    instance_p->spare_buffer_p = spare_bytes_p;

    row = (u32)(offset / instance_p->nand_geometry[target_addr].bytes_per_page);
    col = (u32)(offset & (instance_p->nand_geometry[target_addr].bytes_per_page - 1));
    partial_bytes = instance_p->nand_geometry[target_addr].bytes_per_page - col;
    num_of_bytes = (partial_bytes < length) ? partial_bytes : length;
    copy_offset = instance_p->nand_geometry[target_addr].bytes_per_page - partial_bytes;

    while (length)
    {
        /*
		 * Check if partial read
		 */
        if (num_of_bytes < instance_p->nand_geometry[target_addr].bytes_per_page)
        {
            bufptr = &instance_p->data_buffer[0];
            partial_page_read = 1;
        }
        else
        {
            bufptr = (u8 *)ptr;
            partial_page_read = 0;
        }

        if (instance_p->spare_buffer_p)
        {
            ret = FToggleReadPageWithObb(instance_p, &descriptor[0], col, row, bufptr, instance_p->spare_buffer_p, target_addr);

            if (ret != FT_SUCCESS)
            {
                FNAND_DEBUG_E("FToggleReadPageWithObb is error %x", ret);
                return FNAND_CMD_FAIL;
            }

            instance_p->spare_buffer_p = NULL;
        }
        else
        {
            ret = FToggleReadPage(instance_p, &descriptor[0], col, row, bufptr, num_of_bytes, target_addr);

            if (ret != FT_SUCCESS)
            {
                FNAND_DEBUG_E("FToggleReadPage is error %x", ret);
                return FNAND_CMD_FAIL;
            }
        }
        /*
		 * Fill the partial data in the buffer
		 */
        if (partial_page_read)
        {
            memcpy(ptr, bufptr + copy_offset, num_of_bytes);
        }

        ptr += num_of_bytes;
        length -= num_of_bytes;
        row++;
        num_of_bytes = (length > instance_p->nand_geometry[target_addr].bytes_per_page) ? instance_p->nand_geometry[target_addr].bytes_per_page : length;
        copy_offset = 0;
    }

    return FT_SUCCESS;
}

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
 * FilePath: fnand_toggle.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 08:57:01
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */


#include "fnand_toggle.h"
#include "ft_error_code.h"
#include "fnand.h"
#include "parameters.h"
#include <stdio.h>
#include <string.h>
#include "ft_debug.h"
#define FNAND_TOOGLE_DEBUG_TAG "FNAND_TOOGLE"
#define FNAND_TOOGLE_DEBUG_I(format, ...) FT_DEBUG_PRINT_I(FNAND_TOOGLE_DEBUG_TAG, format, ##__VA_ARGS__)
#define FNAND_TOOGLE_DEBUG_W(format, ...) FT_DEBUG_PRINT_W(FNAND_TOOGLE_DEBUG_TAG, format, ##__VA_ARGS__)
#define FNAND_TOOGLE_DEBUG_E(format, ...) FT_DEBUG_PRINT_E(FNAND_TOOGLE_DEBUG_TAG, format, ##__VA_ARGS__)

static FNandCmdFormat cmd_format[CMD_INDEX_LENGTH] =
    {
        {TOGGLE_CMD_RESET, TOGGLE_END_CMD_NONE, 5, FNAND_CMDCTRL_TYPE_RESET, 0, 1},
        {TOGGLE_CMD_READ_ID, TOGGLE_END_CMD_NONE, 1, FNAND_CMDCTRL_TYPE_READ_ID, 0, 0},
        {TOGGLE_CMD_READ1, TOGGLE_CMD_READ2, 5, FNAND_CMDCTRL_TYPE_READ_ID, 0, 1},
        {TOGGLE_CMD_READ_STATUS, TOGGLE_END_CMD_NONE, 0, FNAND_CMDCTRL_READ_STATUS, 0, 0},
        {TOGGLE_CMD_READ_PARAM_PAGE, TOGGLE_END_CMD_NONE, 1, FNAND_CMDCTRL_READ_PARAM, 0, 1},
        {TOGGLE_CMD_PAGE_PROG1, TOGGLE_CMD_PAGE_PROG2, 5, FNAND_CMDCTRL_TYPE_PAGE_PRO, 0, 1},
        {TOGGLE_CMD_BLOCK_ERASE1, TOGGLE_CMD_BLOCK_ERASE2, 2, FNAND_CMDCTRL_TYPE_ERASE, 0, 1},
        {TOGGLE_CMD_PAGE_PROG1, TOGGLE_END_CMD_NONE, 5, FNAND_CMDCTRL_TYPE_ERASE, 0, 0},
        {TOGGLE_CMD_CHANGE_WRITE_COLUMN, TOGGLE_CMD_PAGE_PROG2, 2, FNAND_CMDCTRL_TYPE_PAGE_PRO, 0, 1},
        {TOGGLE_CMD_READ1, TOGGLE_CMD_READ2, 5, FNAND_CMDCTRL_TYPE_READ, 0, 1},
        {TOGGLE_CMD_CHANGE_READ_COLUMN1, TOGGLE_CMD_CHANGE_READ_COLUMN2, 2, FNAND_CMDCTRL_TYPE_READ_ID, 0, 0}};

FError FToggleReadId(FNand *instance_p, struct FNandDmaDescriptor *descriptor_p, u8 address, u8 *id_buffer, u32 buffer_length, u32 target_addr)
{
    memset(descriptor_p, 0, sizeof(struct FNandDmaDescriptor));
    FNandDmaPack(&cmd_format[CMD_READ_ID_INDEX], descriptor_p, &address, 1, (uintptr)id_buffer, buffer_length, target_addr, 0);
    return FNandSendCmd(instance_p, descriptor_p);
}

FError FToggleReadParamPage(FNand *instance_p, struct FNandDmaDescriptor *descriptor_p, u8 *data_buffer, u32 data_buffer_length, u32 target_addr)
{
    u8 address = 0x40;
    memset(descriptor_p, 0, sizeof(struct FNandDmaDescriptor));
    FNandDmaPack(&cmd_format[CMD_READ_PARAM_INDEX], descriptor_p, &address, 1, (uintptr)data_buffer, data_buffer_length, target_addr, 0);
    return FNandSendCmd(instance_p, descriptor_p);
}

FError FToggleReset(FNand *instance_p, struct FNandDmaDescriptor *descriptor_p, u32 target_addr)
{
    memset(descriptor_p, 0, sizeof(struct FNandDmaDescriptor));
    FNandDmaPack(&cmd_format[CMD_RESET_INDEX], descriptor_p, NULL, 0, (uintptr)NULL, 0, target_addr, 0);
    return FNandSendCmd(instance_p, descriptor_p);
}

FError FToggleReadPage(FNand *instance_p,
                       struct FNandDmaDescriptor *descriptor_p,
                       u32 column_addr,
                       u32 row_addr,
                       u8 *page_buffer,
                       u32 page_read_length,
                       u32 target_addr)
{
    u8 addr[5];
    addr[0] = column_addr & 0xff;
    addr[1] = (column_addr >> 8) & 0xff;
    addr[2] = row_addr & 0xff;
    addr[3] = (row_addr >> 8) & 0xff;
    addr[4] = (row_addr >> 16) & 0xff;

    memset(descriptor_p, 0, sizeof(struct FNandDmaDescriptor));
    FNandDmaPack(&cmd_format[CMD_READ1_INDEX], descriptor_p, addr, sizeof(addr), (uintptr)page_buffer, page_read_length, target_addr, 0);
    return FNandSendCmd(instance_p, descriptor_p);
}

FError FToggleReadPageWithObb(FNand *instance_p,
                              struct FNandDmaDescriptor *descriptor_p,
                              u32 length,
                              u32 row_addr,
                              u8 *page_buffer_p,
                              u8 *spare_buffer_p,
                              u32 target_addr)
{
    u8 addr[5];
    struct FNandDmaDescriptor *desc_p;
    addr[0] = 0;
    addr[1] = 0;
    addr[2] = row_addr & 0xff;
    addr[3] = (row_addr >> 8) & 0xff;
    addr[4] = (row_addr >> 16) & 0xff;

    desc_p = descriptor_p;
    memset(desc_p, 0, sizeof(struct FNandDmaDescriptor));
    FNandDmaPack(&cmd_format[CMD_PAGE_READ_WITH_RANDOM1_INDEX], desc_p, addr, sizeof(addr), (uintptr)page_buffer_p, instance_p->nand_geometry[target_addr].bytes_per_page, target_addr, 1);

    desc_p += 1;
    memset(addr, 0, sizeof(addr));
    addr[0] = instance_p->nand_geometry[target_addr].bytes_per_page;
    addr[1] = instance_p->nand_geometry[target_addr].bytes_per_page >> 8;
    memset(desc_p, 0, sizeof(struct FNandDmaDescriptor));
    FNandDmaPack(&cmd_format[CMD_PAGE_READ_WITH_RANDOM2_INDEX], desc_p, addr, 2, (uintptr)spare_buffer_p, instance_p->nand_geometry[target_addr].spare_bytes_per_page, target_addr, 0);
    return FNandSendCmd(instance_p, descriptor_p);
}

FError FToggleWirtePage(FNand *instance_p,
                        struct FNandDmaDescriptor *descriptor_p,
                        u32 column_addr,
                        u32 row_addr,
                        u8 *page_buffer,
                        u32 page_read_length,
                        u32 target_addr)
{
    u8 addr[5];
    addr[0] = column_addr & 0xff;
    addr[1] = (column_addr >> 8) & 0xff;
    addr[2] = row_addr & 0xff;
    addr[3] = (row_addr >> 8) & 0xff;
    addr[4] = (row_addr >> 16) & 0xff;

    memset(descriptor_p, 0, sizeof(struct FNandDmaDescriptor));
    FNandDmaPack(&cmd_format[CMD_READ1_INDEX], descriptor_p, addr, sizeof(addr), (uintptr)page_buffer, page_read_length, target_addr, 0);
    return FNandSendCmd(instance_p, descriptor_p);
}

/**
 * @description: 
 *              
 * @param page_buffer_p  is 长度必须符合bytes_per_page      地址符合32位对齐
 * @param spare_buffer_p is 长度必须符合spare_bytes_per_page  地址符合32位对齐
 * @param descriptor_p is 描述符的个数必须是2个
 * @return FError
 */
FError FToggleWirtePageWithObb(FNand *instance_p,
                               struct FNandDmaDescriptor *descriptor_p,
                               u32 length,
                               u32 row_addr,
                               u8 *page_buffer_p,
                               u8 *spare_buffer_p,
                               u32 target_addr)
{
    u8 addr[5];
    struct FNandDmaDescriptor *desc_p;
    addr[0] = 0;
    addr[1] = 0;
    addr[2] = row_addr & 0xff;
    addr[3] = (row_addr >> 8) & 0xff;
    addr[4] = (row_addr >> 16) & 0xff;

    desc_p = descriptor_p;
    memset(desc_p, 0, sizeof(struct FNandDmaDescriptor));
    FNandDmaPack(&cmd_format[CMD_PAGE_PARAM_WITH_RANDOM1_INDEX], desc_p, addr, sizeof(addr), (uintptr)page_buffer_p, instance_p->nand_geometry[target_addr].bytes_per_page, target_addr, 1);

    desc_p += 1;
    memset(addr, 0, sizeof(addr));
    addr[0] = instance_p->nand_geometry[target_addr].bytes_per_page;
    addr[1] = instance_p->nand_geometry[target_addr].bytes_per_page >> 8;
    memset(desc_p, 0, sizeof(struct FNandDmaDescriptor));
    FNandDmaPack(&cmd_format[CMD_PAGE_PARAM_WITH_RANDOM2_INDEX], desc_p, addr, 2, (uintptr)spare_buffer_p, instance_p->nand_geometry[target_addr].spare_bytes_per_page, target_addr, 0);
    return FNandSendCmd(instance_p, descriptor_p);
}

FError FToggleErasePage(FNand *instance_p,
                        struct FNandDmaDescriptor *descriptor_p,
                        u32 row_addr,
                        u32 target_addr)
{
    u8 addr[3];
    addr[0] = row_addr & 0xff;
    addr[1] = (row_addr >> 8) & 0xff;
    addr[2] = (row_addr >> 16) & 0xff;

    memset(descriptor_p, 0, sizeof(struct FNandDmaDescriptor));
    FNandDmaPack(&cmd_format[CMD_ERASE_INDEX], descriptor_p, addr, sizeof(addr), (uintptr)NULL, 0, target_addr, 0);
    return FNandSendCmd(instance_p, descriptor_p);
}

FError FToggleReadStatus(FNand *instance_p,
                         struct FNandDmaDescriptor *descriptor_p,
                         u8 *status,
                         u32 target_addr)
{
    memset(descriptor_p, 0, sizeof(struct FNandDmaDescriptor));
    FNandDmaPack(&cmd_format[CMD_READ_STATUS_INDEX], descriptor_p, NULL, 0, (uintptr)status, 1, target_addr, 0);
    return FNandSendCmd(instance_p, descriptor_p);
}

FError FToggleNandInit(FNand *instance_p, struct FNandDmaDescriptor *descriptor_p,
                       u8 *get_buffer_p, u32 get_buffer_length)
{
    u32 target, i;
    FNandConfig *config_p;
    FError ret;
    struct ToggleNandGeometry *nand_geometry_p;
    FASSERT(instance_p != NULL);
    FASSERT(instance_p->is_ready == FT_COMPONENT_IS_READY);
    config_p = &instance_p->config;

    for (target = 0; target < FNAND_CONNECT_MAX_NUM; target++)
    {
        FToggleReset(instance_p, descriptor_p, target);
        ret = FToggleReadId(instance_p, descriptor_p, 0x40, get_buffer_p, 6, target); /*  */

        if (ret != FT_SUCCESS)
        {
            FNAND_TOOGLE_DEBUG_E("FToggleReadId is error %x", ret);
            continue;
        }

        for (i = 0; i < 6; i++)
        {
            FNAND_TOOGLE_DEBUG_I("id %d %x", i, get_buffer_p[i]);
        }

        if (get_buffer_p[5] == 2)
        {
            instance_p->config.inter_mode = FNAND_TOG_ASYN_DDR;
        }
        else
        {
            FNAND_TOOGLE_DEBUG_E("FToggleReadId is error %x", ret);
            continue;
        }

        FNandDataTimingUpdate(instance_p);

        memset(get_buffer_p, 0, get_buffer_length);
        ret = FToggleReadParamPage(instance_p, descriptor_p, get_buffer_p, 512, target);
        if (ret != FT_SUCCESS)
        {
            FNAND_TOOGLE_DEBUG_E("FToggleReadParamPage is error %x", ret);
            continue;
        }

        nand_geometry_p = (struct ToggleNandGeometry *)get_buffer_p;

        FNAND_TOOGLE_DEBUG_I("signature %c %c %c %c", nand_geometry_p->signature[0], nand_geometry_p->signature[1], nand_geometry_p->signature[2], nand_geometry_p->signature[3]);
        FNAND_TOOGLE_DEBUG_I("revision %x", nand_geometry_p->revision);
        FNAND_TOOGLE_DEBUG_I("features %x", nand_geometry_p->features);
        FNAND_TOOGLE_DEBUG_I("optionak_cmds %x", nand_geometry_p->optionak_cmds);
        FNAND_TOOGLE_DEBUG_I("device_manufacturer %x %x %x %x %x %x %x %x %x %x %x %x", nand_geometry_p->device_manufacturer[0],
                             nand_geometry_p->device_manufacturer[1], nand_geometry_p->device_manufacturer[2], nand_geometry_p->device_manufacturer[3],
                             nand_geometry_p->device_manufacturer[4], nand_geometry_p->device_manufacturer[5], nand_geometry_p->device_manufacturer[6],
                             nand_geometry_p->device_manufacturer[7], nand_geometry_p->device_manufacturer[8], nand_geometry_p->device_manufacturer[9],
                             nand_geometry_p->device_manufacturer[10], nand_geometry_p->device_manufacturer[11]);

        FNAND_TOOGLE_DEBUG_I("device_model %x %x %x %x %x %x %x %x %x %x %x %x %x %x %x %x %x %x %x %x ", nand_geometry_p->device_model[0],
                             nand_geometry_p->device_model[1], nand_geometry_p->device_model[2], nand_geometry_p->device_model[3],
                             nand_geometry_p->device_model[4], nand_geometry_p->device_model[5], nand_geometry_p->device_model[6],
                             nand_geometry_p->device_model[7], nand_geometry_p->device_model[8], nand_geometry_p->device_model[9],
                             nand_geometry_p->device_model[10], nand_geometry_p->device_model[11], nand_geometry_p->device_model[12],
                             nand_geometry_p->device_model[13], nand_geometry_p->device_model[14], nand_geometry_p->device_model[15],
                             nand_geometry_p->device_model[16], nand_geometry_p->device_model[17], nand_geometry_p->device_model[18],
                             nand_geometry_p->device_model[19]);

        FNAND_TOOGLE_DEBUG_I("jedec_manufacturerid %x %x %x %x %x %x ", nand_geometry_p->jedec_manufacturerid[0],
                             nand_geometry_p->jedec_manufacturerid[1], nand_geometry_p->jedec_manufacturerid[2], nand_geometry_p->jedec_manufacturerid[3],
                             nand_geometry_p->jedec_manufacturerid[4], nand_geometry_p->jedec_manufacturerid[5]);

        FNAND_TOOGLE_DEBUG_I("bytes_perpage %x", nand_geometry_p->bytes_perpage);
        FNAND_TOOGLE_DEBUG_I("spare_bytes_perpage %x", nand_geometry_p->spare_bytes_perpage);
        FNAND_TOOGLE_DEBUG_I("PagesPerBlock %x", nand_geometry_p->PagesPerBlock);
        FNAND_TOOGLE_DEBUG_I("BlocksPerLun %x", nand_geometry_p->BlocksPerLun);
        FNAND_TOOGLE_DEBUG_I("NumLuns %x", nand_geometry_p->NumLuns);

        memcpy(&instance_p->nand_geometry[target], nand_geometry_p, sizeof(struct ToggleNandGeometry));
    }
}

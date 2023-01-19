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
 * FilePath: cmd_usb.c
 * Date: 2022-02-11 13:33:09
 * LastEditTime: 2022-02-17 17:51:50
 * Description:  This files is for USB shell command
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhugengyu  2022/02/07    init commit
 */


#include <string.h>
#include <stdio.h>
#include "strto.h"
#include "fparameters.h"
#include "ftypes.h"
#include "fdebug.h"
#include "fsleep.h"
#include "fio.h"
#include "fcpu_info.h"
#include "finterrupt.h"
#include "../src/shell.h"
#include "fmemory_pool.h"
#include "fusb.h"
#include "fxhci.h"
#include "fusb_hub.h"
#include "fusb_msc.h"
#include "fusb_hid.h"

#define FUSB_MEMP_TOTAL_SIZE     SZ_1M
#define FUSB_DISK_BLOCK_SIZE     512
#define FUSB_MAX_NUM_OF_DEV      10

static boolean usb_started = FALSE;
static FUsb usb;
static FMemp memp;
static u8 memp_buf[FUSB_MEMP_TOTAL_SIZE] __attribute((aligned(64)));

static void UsbCmdUsage(void)
{
    printf("usage:\r\n");
    printf("    usb init [id]\r\n");
    printf("        -- probe usb - [id] host and do init\r\n");
    printf("    usb poll\r\n");
    printf("        -- discovery usb devices plug-in and attach they\r\n");
    printf("    usb exit\r\n");
    printf("        -- deattach all usb devices and shutdown usb host\r\n");
    printf("    usb list-dev\r\n");
    printf("        -- list all usb devices attached\r\n");
    printf("    usb disk-info [dev-address]\r\n");
    printf("        -- print information of target usb disk device\r\n");
    printf("    usb disk-read [dev-address] (start-blk = 0) (blks = 1) \r\n");
    printf("        -- read usb-disk at 'dev-address' from 'start-blk' to 'start-blk + blks'\r\n");
    printf("    usb disk-write [dev-address] (blk = 0) (str = \"write anything to usb-stick\") (start-blk = 0) (blks = 1) \r\n");
    printf("        -- write 'str' usb-disk in 'dev-address' at 'blk' \r\n");
    printf("    usb input \r\n");
    printf("        -- check input from usb-mouse or usb-keyboard \r\n");
}

int UsbPoll(void)
{
    if (FALSE == usb_started)
    {
        return -1;
    }

    FUsbPoll(&usb);
    return 0;
}

static int UsbAddHubSupport(void)
{
    FError ret = FUSB_SUCCESS;
    FUsbDevIndex index;
    FUsbDevInitHandler handler = FUsbHubInit;

    index.category = FUSB_STANDARD_INTERFACE;
    index.class = FUSB_HUB_DEVICE;
    index.sub_class = FUSB_HUB_SUBCLASS_DEFAULT;
    index.protocol = FUSB_HUB_PROTOCOL_FULL_SPEED;

    ret = FUsbAssignDevInitFunc(&usb, &index, handler);
    return (FUSB_SUCCESS == ret) ? 0 : -1;
}

static int UsbAddMassaStorageSupport(void)
{
    FError ret = FUSB_SUCCESS;
    FUsbDevIndex index;
    FUsbDevInitHandler handler = FUsbMassStorageInit;

    index.category = FUSB_STANDARD_INTERFACE;
    index.class = FUSB_MASS_STORAGE_DEVICE;
    index.sub_class = FUSB_MSC_SUBCLASS_SCSI;
    index.protocol = FUSB_MSC_PROTOCOL_BULK_ONLY;

    ret = FUsbAssignDevInitFunc(&usb, &index, handler);
    return (FUSB_SUCCESS == ret) ? 0 : -1;
}

static int UsbAddKeyboardSupport(void)
{
    FError ret = FUSB_SUCCESS;
    FUsbDevIndex index;
    FUsbDevInitHandler handler = FUsbHidInit;

    index.category = FUSB_STANDARD_INTERFACE;
    index.class = FUSB_HID_DEVICE;
    index.sub_class = FUSB_HID_SUBCLASS_BOOT;
    index.protocol = FUSB_HID_BOOT_PROTOCOL_KEYBOARD;

    ret = FUsbAssignDevInitFunc(&usb, &index, handler);
    return (FUSB_SUCCESS == ret) ? 0 : -1;
}

static int UsbAddMouseSupport(void)
{
    FError ret = FUSB_SUCCESS;
    FUsbDevIndex index;
    FUsbDevInitHandler handler = FUsbHidInit;

    index.category = FUSB_STANDARD_INTERFACE;
    index.class = FUSB_HID_DEVICE;
    index.sub_class = FUSB_HID_SUBCLASS_BOOT;
    index.protocol = FUSB_HID_BOOT_PROTOCOL_MOUSE;

    ret = FUsbAssignDevInitFunc(&usb, &index, handler);
    return (FUSB_SUCCESS == ret) ? 0 : -1;
}

static void *UsbMallocAlign(size_t size, size_t align)
{
    void *result = NULL;

    if (FUSB_DEFAULT_ALIGN == align)
    {
        result = FMempCalloc(&memp, 1, size);
    }
    else
    {
        result = FMempMallocAlign(&memp, size, align);
        if (NULL != result)
        {
            memset(result, 0, size);
        }
    }

    return result;
}

void UsbFree(void *ptr)
{
    if (NULL != ptr)
    {
        FMempFree(&memp, ptr);
    }

    return;
}

static int UsbStart(u32 id)
{
    FError ret = FUSB_SUCCESS;
    FUsbConfig input_config;

    if (TRUE == usb_started)
    {
        return 0;
    }

    if (id >= FUSB3_NUM)
    {
        return -1;
    }

    memset(&usb, 0, sizeof(usb));
    memset(&input_config, 0, sizeof(input_config));

    input_config = *FUsbLookupConfig(id); /* lookup config if it is soc usb */

    /* create memory pool to support dynamic memory allocation */
    if (FT_SUCCESS != FMempInit(&memp, &memp_buf[0], &memp_buf[0] + FUSB_MEMP_TOTAL_SIZE))
    {
        return -5;
    }

    input_config.allocator.malloc_align = UsbMallocAlign;
    input_config.allocator.free = UsbFree;

    ret = FUsbCfgInitialize(&usb, &input_config);
    if (FUSB_SUCCESS == ret)
    {
        if (0 != UsbAddHubSupport())
        {
            return -3;
        }

        if (0 != UsbAddMassaStorageSupport())
        {
            return -4;
        }

        if (0 != UsbAddKeyboardSupport())
        {
            return -5;
        }

        if (0 != UsbAddMouseSupport())
        {
            return -6;
        }

        usb_started = TRUE;
    }

    printf("Usb stated, ret = %d\r\n", ret);
    return (FUSB_SUCCESS == ret) ? 0 : -1;
}

static int UsbExit(void)
{
    FUsbExit(&usb);
    FUsbDeInitialize(&usb);
    FMemListAll(&memp);
    FMempRemove(&memp);
    usb_started = FALSE;
    return 0;
}

static int UsbDevList(const fsize_t max_devs_num)
{
    fsize_t devs_num = 0;
    fsize_t loop;
    FUsbHc *hc = usb.hc;
    const char *speed_name[] =
    {
        [FUSB_FULL_SPEED] = "full-speed",
        [FUSB_LOW_SPEED] = "low-speed",
        [FUSB_HIGH_SPEED] = "high-speed",
        [FUSB_SUPER_SPEED] = "super-speed",
        [FUSB_SUPER_SPEED_PLUS] = "super-plus-speed",
    };

    if (NULL == hc)
    {
        return -1;
    }

    FUsbDev **devs = FUSB_ALLOCATE(&usb, sizeof(FUsbDev *) * max_devs_num, FUSB_DEFAULT_ALIGN);
    if (NULL == devs)
    {
        return -2;
    }

    devs_num = FUsbGetAllDevEntries(hc, devs, max_devs_num);
    printf("Total %d devices \r\n", devs_num);
    for (loop = 0; loop < devs_num; loop++)
    {
        printf("    dev@%p \r\n", devs[loop]);
        printf("        ep num %d \r\n", devs[loop]->num_endp);
        printf("        dev address 0x%x \r\n", devs[loop]->address);
        printf("        hub attached %d \r\n", devs[loop]->hub);
        printf("        port attached %d \r\n", devs[loop]->port);
        printf("        rate %s \r\n", devs[loop]->speed >= 0 ?
               speed_name[devs[loop]->speed] :
               "unkonwn-speed");

        FUsbDumpAllDescriptors(devs[loop]);
    }

    FUSB_FREE(&usb, devs);
    return 0;
}

static FUsbDev *UsbFindDevByAddr(int dev_addr)
{
    fsize_t devs_num = 0;
    fsize_t loop;
    FUsbDev *target = NULL;
    FUsbHc *hc = usb.hc;
    if (NULL == hc)
    {
        return target;
    }

    FUsbDev **devs = FUSB_ALLOCATE(&usb, sizeof(FUsbDev *) * FUSB_MAX_NUM_OF_DEV, FUSB_DEFAULT_ALIGN);
    if (NULL == devs)
    {
        return target;
    }

    devs_num = FUsbGetAllDevEntries(hc, devs, FUSB_MAX_NUM_OF_DEV);
    printf("Total %d devices \r\n", devs_num);
    for (loop = 0; loop < devs_num; loop++)
    {
        if (dev_addr == devs[loop]->address)
        {
            printf("Found device @%p \r\n", devs[loop]);
            target = devs[loop];
            break;
        }
    }

    FUSB_FREE(&usb, devs);
    return target;
}

static int UsbDiskInfo(int dev_addr)
{
    FUsbDev *disk = UsbFindDevByAddr(dev_addr);

    if (NULL == disk)
    {
        printf("device not found !!! \r\n");
        return -2;
    }

    if (FUSB_MASS_STORAGE_DEVICE != disk->class)
    {
        printf("target device is not mass storage !!!\r\n");
        return -1;
    }

    printf("capcity: %ld MB\r\n", FUsbMscGetCapcityMB(disk));
    printf("block size: %ld\r\n", FUsbMscGetBlkSize(disk));
    printf("block num: %ld \r\n", FUsbMscGetBlkNum(disk));

    return 0;
}

static int UsbDiskRead(int dev_addr, size_t start_blk, size_t blks)
{
    int ret = -1;
    u8 *buf = FUSB_ALLOCATE(&usb, FUSB_DISK_BLOCK_SIZE * blks, FUSB_DEFAULT_ALIGN);
    if (NULL == buf)
    {
        return ret;
    }

    FUsbDev *disk = UsbFindDevByAddr(dev_addr);
    if (NULL == disk)
    {
        goto free_buf;
    }

    ret = FUsbMscRwBlk512(disk, start_blk, blks, FUSB_DIR_DATA_IN, buf);
    if (0 != ret)
    {
        printf("read disk failed !!!");
    }
    else
    {
        FtDumpHexByte(buf, FUSB_DISK_BLOCK_SIZE * blks);
    }

free_buf:
    FUSB_FREE(&usb, buf);
    return 0;
}

static int UsbDiskWriteBlk(int dev_addr, size_t blk_idx, const char *str)
{
    int ret = -1;
    u8 *buf = FUSB_ALLOCATE(&usb, FUSB_DISK_BLOCK_SIZE, FUSB_DEFAULT_ALIGN);
    if (NULL == buf)
    {
        return ret;
    }

    FUsbDev *disk = UsbFindDevByAddr(dev_addr);
    if (NULL == disk)
    {
        goto free_buf;
    }

    memcpy(buf, str, strlen(str) + 1);
    ret = FUsbMscRwBlk512(disk, blk_idx, 1, FUSB_DIR_DATA_OUT, buf);
    if (0 != ret)
    {
        printf("write disk failed !!!");
    }

free_buf:
    FUSB_FREE(&usb, buf);
    return 0;
}

static int UsbRecvInput(int dev_addr, int times)
{
    int ret = -1;
    FUsbDev *hid = UsbFindDevByAddr(dev_addr);
    if (NULL == hid)
    {
        return -1;
    }

    ret = FUsbHidCheckInput(hid, times);
    if (0 != ret)
    {
        printf("recv input failed !!!\r\n");
    }

    return ret;
}

static int UsbCmdEntry(int argc, char *argv[])
{
    int ret = 0;
    int dev_addr;
    size_t start_blk;
    size_t blks;
    const char *input_str = NULL;

    if (argc < 2)
    {
        UsbCmdUsage();
        return -1;
    }

    if (!strcmp(argv[1], "init"))
    {
        u32 id = 0;

        if (usb_started)
        {
            return 0;    /* Already started */
        }

        if (argc >= 3)
        {
            id = (u32)simple_strtoul(argv[2], NULL, 10);
        }

        printf("starting USB-%d...\r\n", id);
        ret = UsbStart(id);

        if (0 == ret)
        {
            fsleep_millisec(100);
            ret = UsbPoll();
        }
    }
    else if (!strcmp(argv[1], "poll"))
    {
        if (FALSE == usb_started)
        {
            return -1;    /* Need start first */
        }

        printf("poll USB...\n");
        ret = UsbPoll();
    }
    else if (!strcmp(argv[1], "exit"))
    {
        if (FALSE == usb_started)
        {
            return -1;    /* Need start first */
        }

        ret = UsbExit();
    }
    else if (!strcmp(argv[1], "disk-info"))
    {
        if (FALSE == usb_started)
        {
            return -1;    /* Need start first */
        }

        if (argc < 3)
        {
            return -2;
        }

        dev_addr = (int)simple_strtoul(argv[2], NULL, 16);
        ret = UsbDiskInfo(dev_addr);
    }
    else if (!strcmp(argv[1], "list-dev"))
    {
        if (FALSE == usb_started)
        {
            return -1;    /* Need start first */
        }

        ret = UsbDevList(FUSB_MAX_NUM_OF_DEV);
    }
    else if (!strcmp(argv[1], "disk-read"))
    {
        if (FALSE == usb_started)
        {
            return -1;    /* Need start first */
        }

        if (argc < 3)
        {
            return -2;
        }

        dev_addr = (int)simple_strtoul(argv[2], NULL, 16);

        if (argc < 4)
        {
            start_blk = 0;
        }
        else
        {
            start_blk = (size_t)simple_strtoul(argv[3], NULL, 16);
        }

        if (argc < 5)
        {
            blks = 0;
        }
        else
        {
            blks = (size_t)simple_strtoul(argv[4], NULL, 16);
        }

        ret = UsbDiskRead(dev_addr, start_blk, blks);
    }
    else if (!strcmp(argv[1], "disk-write"))
    {
        if (FALSE == usb_started)
        {
            return -1;    /* Need start first */
        }

        if (argc < 3)
        {
            return -2;
        }

        dev_addr = (int)simple_strtoul(argv[2], NULL, 16);

        if (argc < 4)
        {
            start_blk = 0;
        }
        else
        {
            start_blk = (size_t)simple_strtoul(argv[3], NULL, 16);
        }

        if (argc < 5)
        {
            input_str = "write anything to usb stick";
        }
        else
        {
            input_str = (const char *)argv[4];
        }

        ret = UsbDiskWriteBlk(dev_addr, start_blk, input_str);
    }
    else if (!strcmp(argv[1], "input"))
    {
        if (FALSE == usb_started)
        {
            return -1;    /* Need start first */
        }

        if (argc < 3)
        {
            return -2;
        }

        dev_addr = (int)simple_strtoul(argv[2], NULL, 16);

        UsbRecvInput(dev_addr, 1000); /* check inputs for 1000 times */
    }
    else if (!strcmp(argv[1], "auto"))
    {
        u32 id = 0;

        if (usb_started)
        {
            return 0;    /* Already started */
        }

        if (argc >= 3)
        {
            id = (u32)simple_strtoul(argv[2], NULL, 10);
        }

        printf("starting USB-%d...\r\n", id);
        ret = UsbStart(id);

        if (0 == ret)
        {
            fsleep_millisec(100);
            ret = UsbPoll();
        }

        ret = UsbDevList(FUSB_MAX_NUM_OF_DEV);
    }

    return ret;
}

SHELL_EXPORT_EXIT_MSG(usb) =
{
    {-1, "input arg invalid"},
    {0, "success"}
};

SHELL_EXPORT_CMD_MSG(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), usb, UsbCmdEntry, test usb);
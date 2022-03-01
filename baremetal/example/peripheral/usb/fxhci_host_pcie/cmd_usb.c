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
 * 1.0   Zhugengyu  2022-2-7    init commit
 */


#include <string.h>
#include <stdio.h>
#include "strto.h"
#include "ft_types.h"
#include "ft_debug.h"
#include "../src/shell.h"
#include "fusb.h"
#include "fxhci.h"
#include "fxhci_pcie.h"
#include "fusb_hub.h"
#include "fusb_msc.h"

#define FUSB_MEMP_TOTAL_SIZE     SZ_1M
#define FUSB_DISK_BLOCK_SIZE     512
#define FUSB_MAX_NUM_OF_DEV      10

static boolean usb_started = FALSE;
static FUsb usb;
static FPcie pcie;
static FUsbPcieInfo pcie_info[FUSB_MAX_CTRL_NUM];
static u8 memp_buf[FUSB_MEMP_TOTAL_SIZE] __attribute((aligned(64)));

static void UsbCmdUsage(void)
{
	printf("usage:\r\n");
	printf("    usb start\r\n");
    printf("        -- probe usb host and do init\r\n");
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
}

static int UsbPool(void)
{
    if (FALSE == usb_started)
        return -1;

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

static int UsbStart(void)
{
    FError ret = FUSB_SUCCESS;
    FUsbConfig input_config = *FUsbLookupConfig(0);
    if (TRUE == usb_started)
        return 0;

    memset(&usb, 0, sizeof(usb));
    memset(&pcie, 0, sizeof(pcie));
    memset(&input_config, 0, sizeof(input_config));
    input_config.memp_beg = (uintptr)&memp_buf[0];
    input_config.memp_end = (uintptr)&memp_buf[0] + FUSB_MEMP_TOTAL_SIZE;
    input_config.pcie_mode = TRUE;

    FUsbSetPcieBus(&usb, &pcie, pcie_info, FUSB_MAX_CTRL_NUM);
    ret = FUsbCfgInitialize(&usb, &input_config);
    if (FUSB_SUCCESS == ret)
    {
        if (0 != UsbAddHubSupport())
            return -3;

        if (0 != UsbAddMassaStorageSupport())
            return -4;

        ret = FUsbScanPcieBus(&usb);
        if (FUSB_SUCCESS != ret)
            return -2;	

        usb_started = TRUE;
    }

    return (FUSB_SUCCESS == ret) ? 0 : -1;
}

static int UsbExit(void)
{
    FUsbExit(&usb);
    FUsbDeInitialize(&usb);
    usb_started = FALSE;
    return 0;
}

static int UsbDevList(const fsize_t max_devs_num)
{
    fsize_t devs_num = 0;
    fsize_t loop;
    FUsbHc *hc = usb.hc;
    if (NULL == hc)
        return -1;

    FUsbDev **devs = FUSB_ALLOCATE(&usb, sizeof(FUsbDev *) * max_devs_num, FUSB_DEFAULT_ALIGN);
    if (NULL == devs)
        return -2;

    devs_num = FUsbGetAllDevEntries(hc, devs, max_devs_num);
    printf("Total %d devices \r\n", devs_num);
    for (loop = 0; loop < devs_num; loop++)
    {
        printf("    dev@%p \r\n", devs[loop]);
        printf("        ep num %d \r\n", devs[loop]->num_endp);
        printf("        dev address 0x%x \r\n", devs[loop]->address);
        printf("        hub attached %d \r\n", devs[loop]->hub);
        printf("        port attached %d \r\n", devs[loop]->port);
        printf("        speed type %d \r\n", devs[loop]->speed);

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
        return target;

    FUsbDev **devs = FUSB_ALLOCATE(&usb, sizeof(FUsbDev *) * FUSB_MAX_NUM_OF_DEV, FUSB_DEFAULT_ALIGN);
    if (NULL == devs)
        return target;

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
        return ret;

    FUsbDev *disk = UsbFindDevByAddr(dev_addr);
    if (NULL == disk)
        goto free_buf;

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
        return ret;

    FUsbDev *disk = UsbFindDevByAddr(dev_addr);
    if (NULL == disk)
        goto free_buf;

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

static int UsbListErrorCode(void)
{
    printf("- [0x%lx] FUSB_SUCCESS : success\r\n", FUSB_SUCCESS);
    printf("- [0x%lx] FUSB_ERR_WAIT_TIMEOUT : wait for status timeout\r\n", FUSB_ERR_WAIT_TIMEOUT);
    printf("- [0x%lx] FUSB_ERR_INVALID_PARA : invalid input parameters\r\n", FUSB_ERR_INVALID_PARA);
    printf("- [0x%lx] FUSB_ERR_NOT_SUPPORT : parameters or feature not supported\r\n", FUSB_ERR_NOT_SUPPORT);
    printf("- [0x%lx] FUSB_ERR_NON_INSTANCE : cannot find instance\r\n", FUSB_ERR_NON_INSTANCE);
    printf("- [0x%lx] FUSB_ERR_INVALID_DATA : invalid input data\r\n", FUSB_ERR_INVALID_DATA);
    printf("- [0x%lx] FUSB_ERR_DESC_PARSE_ERR : failed to parse descriptor\r\n", FUSB_ERR_DESC_PARSE_ERR);
    printf("- [0x%lx] FUSB_ERR_ALLOCATE_FAIL : failed to allocate memory from memory pool\r\n", FUSB_ERR_ALLOCATE_FAIL);
    printf("- [0x%lx] FUSB_ERR_TRANS_FAIL : failed to transfer data\r\n", FUSB_ERR_TRANS_FAIL);

    printf("- [%d] FUSB_CC_ZERO_BYTES : failed, transfer zero bytes\r\n", FUSB_CC_ZERO_BYTES);
    printf("- [%d] FUSB_CC_SUCCESS : transfer success with bytes unkonwn\r\n", FUSB_CC_SUCCESS);

    printf("- [%d] FXHCI_CC_SUCCESS : success \r\n", FXHCI_CC_SUCCESS);
    printf("- [%d] FXHCI_CC_TIMEOUT : wait transfer timeout \r\n", FXHCI_CC_TIMEOUT);
    printf("- [%d] FXHCI_CC_CONTROLLER_ERROR : usb controller in wrong state \r\n", FXHCI_CC_CONTROLLER_ERROR);
    printf("- [%d] FXHCI_CC_COMMUNICATION_ERROR : communication error \r\n", FXHCI_CC_COMMUNICATION_ERROR);
    printf("- [%d] FXHCI_CC_OUT_OF_MEMORY : memory used up \r\n", FXHCI_CC_OUT_OF_MEMORY);
    printf("- [%d] FXHCI_CC_DRIVER_ERROR : driver in wrong state \r\n", FXHCI_CC_DRIVER_ERROR);
    printf("- [%d] FXHCI_CC_GENERAL_ERROR : general error \r\n", FXHCI_CC_GENERAL_ERROR);
    printf("- [%d] FXHCI_CC_ZERO_BYTES : failed, transfer zero bytes \r\n", FXHCI_CC_ZERO_BYTES);
    printf("- [%d] FXHCI_CC_TRB_ERROR : TRB error (XHCI spec.) \r\n", FXHCI_CC_TRB_ERROR);
    printf("- [%d] FXHCI_CC_STALL_ERROR : stall error (XHCI spec.) \r\n", FXHCI_CC_STALL_ERROR);
    printf("- [%d] FXHCI_CC_RESOURCE_ERROR : resource error (XHCI spec.) \r\n", FXHCI_CC_RESOURCE_ERROR);
    printf("- [%d] FXHCI_CC_BANDWIDTH_ERROR : bandwidth error (XHCI spec.) \r\n", FXHCI_CC_BANDWIDTH_ERROR);
    printf("- [%d] FXHCI_CC_NO_SLOTS_AVAILABLE : No available slot error (XHCI spec.) \r\n", FXHCI_CC_NO_SLOTS_AVAILABLE);
    printf("- [%d] FXHCI_CC_SHORT_PACKET : short packet error (XHCI spec.) \r\n", FXHCI_CC_SHORT_PACKET);
    printf("- [%d] FXHCI_CC_EVENT_RING_FULL_ERROR : event ring full error (XHCI spec.) \r\n", FXHCI_CC_EVENT_RING_FULL_ERROR);
    printf("- [%d] FXHCI_CC_COMMAND_RING_STOPPED : command ring stopped error (XHCI spec.) \r\n", FXHCI_CC_COMMAND_RING_STOPPED);
    printf("- [%d] FXHCI_CC_STOPPED : command abort error (XHCI spec.) \r\n", FXHCI_CC_COMMAND_ABORTED);
    printf("- [%d] FXHCI_CC_TRB_ERROR : stopped error (XHCI spec.) \r\n", FXHCI_CC_STOPPED);
    printf("- [%d] FXHCI_CC_STOPPED_LENGTH_INVALID : stopped invalid length error (XHCI spec.) \r\n", FXHCI_CC_STOPPED_LENGTH_INVALID);

    return 0;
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

    if (!strcmp(argv[1], "start"))
    {
		if (usb_started)
			return 0; /* Already started */

        printf("starting USB...\n");
        ret = UsbStart();
    }
    else if (!strcmp(argv[1], "poll"))
    {
		if (FALSE == usb_started)
			return -1; /* Need start first */

        ret = UsbPool();
    }
    else if (!strcmp(argv[1], "exit"))
    {
        if (FALSE == usb_started)
			return -1; /* Need start first */
        
        ret = UsbExit();
    }
    else if (!strcmp(argv[1], "disk-info"))
    {
        if (FALSE == usb_started)
			return -1; /* Need start first */

        if (argc < 3)
            return -2;

        dev_addr = (int)simple_strtoul(argv[2], NULL, 16);
        ret = UsbDiskInfo(dev_addr);
    }
    else if (!strcmp(argv[1], "list-dev"))
    {
		if (FALSE == usb_started)
			return -1; /* Need start first */

        ret = UsbDevList(FUSB_MAX_NUM_OF_DEV);
    }
    else if (!strcmp(argv[1], "disk-read"))
    {
		if (FALSE == usb_started)
			return -1; /* Need start first */

        if (argc < 3)
            return -2;

        dev_addr = (int)simple_strtoul(argv[2], NULL, 16);

        if (argc < 4)
            start_blk = 0;
        else
            start_blk = (size_t)simple_strtoul(argv[3], NULL, 16);

        if (argc < 5)
            blks = 0;
        else
            blks = (size_t)simple_strtoul(argv[4], NULL, 16);

        ret = UsbDiskRead(dev_addr, start_blk, blks);
    }
    else if (!strcmp(argv[1], "disk-write"))
    {
		if (FALSE == usb_started)
			return -1; /* Need start first */

        if (argc < 3)
            return -2;

        dev_addr = (int)simple_strtoul(argv[2], NULL, 16);

        if (argc < 4)
            start_blk = 0;
        else
            start_blk = (size_t)simple_strtoul(argv[3], NULL, 16);

        if (argc < 5)
            input_str = "write anything to usb stick";
        else
            input_str = (const char *)argv[4];

        ret = UsbDiskWriteBlk(dev_addr, start_blk, input_str);
    }
    else if (!strcmp(argv[1], "list-errorcode"))
    {
        ret = UsbListErrorCode();
    }

    return ret;
}
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), usb, UsbCmdEntry, test usb);
/*
 * Copyright (C) 2025, Phytium Technology Co., Ltd.   All Rights Reserved.
 *
 * Licensed under the BSD 3-Clause License (the "License"); you may not use
 * this file except in compliance with the License. You may obtain a copy of
 * the License at
 *
 *     https://opensource.org/licenses/BSD-3-Clause
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 *
 * FilePath: cmd_usb_device.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:46:03
 * Description:  This file is for the pusb2 cmd catalogue.
 *
 * Modify History:
 *  Ver      Who        Date         Changes
 * -----   -------    --------     --------------------------------------
 * 1.0   zhugengyu  2023/7/18   first release
 */

/***************************** Include Files *********************************/
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#ifdef CONFIG_USE_LETTER_SHELL
#include "shell.h"
#include "strto.h"

#include <string.h>
#include <stdio.h>
#include "strto.h"
#include "ftypes.h"
#include "fparameters.h"

#include "usbd_core.h"

#include "usb_device_mass_storage_example.h"
#include "usb_device_virtual_keyboard_example.h"
#include "usb_device_virtual_serial_example.h"

/* usage info function for pusb2 example */
static void UsbdExampleUsage(void)
{
    printf("Usage:\r\n");
    printf("usbd msc\r\n");
    printf("-- run usbd stack as mass storage device\r\n");
    printf("usbd serial\r\n");
    printf("-- run usbd stack as virtual serial device\r\n");
    printf("usbd keyboard\r\n");
    printf("-- run usbd stack as virtual keyboard device\r\n");
    printf("usbd stop\r\n");
    printf("-- stop usbd stack and destory device\r\n");
}

/* entry function for usb device example */
static int USBCmdEntry(int argc, char *argv[])
{
    int ret = 0;
    u32 usb_id = 0;

    /* check input args of example, exit if invaild */
    if (argc < 2)
    {
        UsbdExampleUsage();
        return -1;
    }

    /* parser example input args and run example */
    if (!strcmp(argv[1], "msc"))
    {
        ret = UsbDeviceMassStorageExample(usb_id);
    }
    else if (!strcmp(argv[1], "serial"))
    {
        ret = UsbDeviceVirtualSerialExample(usb_id);
    }
    else if (!strcmp(argv[1], "keyboard"))
    {
        ret = UsbDeviceVirtualKeyboardExample(usb_id);
    }
    else if (!strcmp(argv[1], "stop"))
    {
        ret = usbd_deinitialize(usb_id);
    }

    return ret;
}

/* register command for pin example */
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), usbd, USBCmdEntry, usb device example);
#endif

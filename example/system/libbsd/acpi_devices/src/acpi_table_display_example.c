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
 * FilePath: acpi_table_display_example.c
 * Date: 2025-07-09 15:22:56
 * LastEditTime: 2025-07-09 15:22:56
 * Description:  This file is for ACPI table display example function.
 *
 * Modify History:
 *  Ver      Who        Date         Changes
 * -----    ------     --------    --------------------------------------
 *  1.0   zhugengyu    2025/7/19   first commit
 */

/***************************** Include Files *********************************/
#include <stdio.h>
#include <string.h>

#include "ftypes.h"
#include "fdebug.h"
#include "fassert.h"
#include "fio.h"
#include "fkernel.h"

#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#include "bsd_core.h"

#define __PHYTIUM_LIBBSD__
#include "aclibbsd.h"
#include "acpi.h"
#include "accommon.h"
#include "actables.h"

/************************** Constant Definitions *****************************/
enum
{
    FACPI_EXAMPLE_OK = 0,
    FACPI_EXAMPLE_FAILED,
};

/**************************** Type Definitions *******************************/
typedef struct _FAcpiMmioDev FAcpiMmioDev;
typedef struct _FAcpiDevHid
{
    char *hid;
    void *cb;
} FAcpiDevHid;

typedef struct _FAcpiMmioDev
{
    ACPI_HANDLE handle;
#define FACPI_DEV_NAME_BUF_LEN 20U
    char name[FACPI_DEV_NAME_BUF_LEN];
    char signtrue[FACPI_DEV_NAME_BUF_LEN];
    boolean valid;
} FAcpiMmioDev;
/************************** Variable Definitions *****************************/
static const FAcpiDevHid dev_hid[] =
{
    {"ARMH0011", NULL}, /* UART */
    {"PHYT0015", NULL}, /* DC */
    {"PHYT0016", NULL}, /* I2S */
    {"PHYT0017", NULL}, /* MMC */
    {"PHYT000E", NULL}, /* SPI */
    {"PHYT0006", NULL}, /* HDA */
    {"PHYT0039", NULL}, /* XHCI */
    {"PHYT0037", NULL}, /* USB2 */
    {"PHYT0020", NULL}, /* AHCI */
    {"PHYT0001", NULL}, /* GPIO */
    {"PHYT0038", NULL}, /* I2C */
    {"PHYT0019", NULL}, /* VPU */
    {"PHYT0036", NULL}, /* ETH */
    {"PHYT000A", NULL}, /* CAN */
    {"PHYT0030", NULL}  /* TACHO */
};

static FAcpiMmioDev dev_enumrated[1024];
static u32 dev_enum_index = 0;
static char *dev_enum_hid = NULL;
/***************** Macros (Inline Functions) Definitions *********************/
#define FACPI_EXAMPLE_TAG "FACPI_EXAMPLE"
#define FACPI_ERROR(format, ...)   FT_DEBUG_PRINT_E(FACPI_EXAMPLE_TAG, format, ##__VA_ARGS__)
#define FACPI_WARN(format, ...)    FT_DEBUG_PRINT_W(FACPI_EXAMPLE_TAG, format, ##__VA_ARGS__)
#define FACPI_INFO(format, ...)    FT_DEBUG_PRINT_I(FACPI_EXAMPLE_TAG, format, ##__VA_ARGS__)
#define FACPI_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FACPI_EXAMPLE_TAG, format, ##__VA_ARGS__)
/************************** Function Prototypes ******************************/
static void FAcpiDecodeDsd(FAcpiMmioDev *dev);

/************************** Function *****************************************/

int FAcpiTableDisplayExample(void)
{
    if (bsd_display_acpi_table())
    {
        printf("%s@%d: ACPICA dump example [failure].\r\n", __func__, __LINE__);
        return FACPI_EXAMPLE_FAILED;
    }
    else
    {
        printf("%s@%d: ACPI dump example [success].\r\n", __func__, __LINE__);
        return FACPI_EXAMPLE_OK;
    }
}

static ACPI_STATUS FAcpiMmioResourceWalkHandler(ACPI_RESOURCE *resource, void *context)
{
    FAcpiMmioDev *dev = context;
    switch (resource->Type)
    {
    case ACPI_RESOURCE_TYPE_FIXED_MEMORY32:
        printf("mmio <0x%x ~ 0x%x> ",
            resource->Data.FixedMemory32.Address,
            resource->Data.FixedMemory32.Address + 
            resource->Data.FixedMemory32.AddressLength);
        break;
    case ACPI_RESOURCE_TYPE_EXTENDED_IRQ:
        if (resource->Data.ExtendedIrq.InterruptCount == 1)
        {
            printf("irq <%d> ", resource->Data.ExtendedIrq.Interrupts[0]);
        }
        break;
    }
    return AE_OK;
}

static ACPI_STATUS FAcpiGetShortName(ACPI_HANDLE handle, char *buffer, size_t buflen)
{
    ACPI_BUFFER buf;

    buf.Length = buflen;
    buf.Pointer = buffer;
    return (AcpiGetName(handle, ACPI_SINGLE_NAME, &buf));
}

static ACPI_STATUS FAcpiMmioParse(ACPI_HANDLE object, u32 nesting_level, void *context,
                                  void **return_value)
{
    FAcpiMmioDev *dev = &dev_enumrated[dev_enum_index];
    FASSERT(dev);

    if (strlen(dev_enum_hid))
    {
        strncpy(dev->signtrue, dev_enum_hid, min(strlen(dev_enum_hid), (size_t)FACPI_DEV_NAME_BUF_LEN));
        ACPI_STATUS status = FAcpiGetShortName(object, dev->name, FACPI_DEV_NAME_BUF_LEN);

        if (ACPI_SUCCESS(status))
        {
            printf("\n(%d): %s[%s]:", dev_enum_index, dev->name, dev->signtrue);
        }
        else
        {
            return status;
        }
    }

    ACPI_STATUS rv = AcpiWalkResources(object, METHOD_NAME__CRS, FAcpiMmioResourceWalkHandler, dev);
    if (ACPI_SUCCESS(rv))
    {
        dev->handle = object;
        dev->valid = TRUE;
        dev_enum_index++;
        FAcpiDecodeDsd(dev);
    }
    else
    {
        dev->valid = FALSE;
    }

    return rv;
}

static void FAcpiDeviceSearch(char *signtrue)
{
    dev_enum_hid = signtrue;
    AcpiGetDevices(signtrue, FAcpiMmioParse, NULL, NULL);
}

static void FAcpiPrintPackage(const ACPI_OBJECT *pkg, UINT32 indent)
{
    for (UINT32 i = 0; i < pkg->Package.Count; i++)
    {
        const ACPI_OBJECT *element = &pkg->Package.Elements[i];

        for (UINT32 j = 0; j < indent; j++)
        {
            printf("  ");
        }

        switch (element->Type)
        {
        case ACPI_TYPE_INTEGER:
            printf("[%u] Integer: %llu\n", i, element->Integer.Value);
            break;
        case ACPI_TYPE_STRING:
            printf("[%u] String: %s\n", i, element->String.Pointer);
            break;
        case ACPI_TYPE_BUFFER:
            printf("[%u] Buffer: ", i);
            for (UINT32 j = 0; j < element->Buffer.Length; j++)
            {
                printf("%02X ", element->Buffer.Pointer[j]);
            }
            printf("\n");
            break;
        case ACPI_TYPE_PACKAGE:
            printf("[%u] Nested Package:\n", i);
            FAcpiPrintPackage(element, indent + 1);
            break;
        default:
            printf("[%u] Unknown Type: %u\n", i, element->Type);
            break;
        }
    }
}

static void FAcpiDecodeDsd(FAcpiMmioDev *dev)
{
    ACPI_STATUS status = AE_OK;
    ACPI_BUFFER dsd_buffer;

    dsd_buffer.Length = ACPI_ALLOCATE_BUFFER;
    dsd_buffer.Pointer = NULL;

    status = AcpiEvaluateObject(dev->handle, "_DSD", NULL, &dsd_buffer);
    if (ACPI_FAILURE(status))
    {
        return;
    }

    const ACPI_OBJECT *dsd = dsd_buffer.Pointer;
    if (dsd->Type != ACPI_TYPE_PACKAGE)
    {
        printf("_DSD is not a package\n");
        ACPI_FREE(dsd_buffer.Pointer);
        return;
    }

    for (UINT32 i = 0; i < dsd->Package.Count; i++)
    {
        const ACPI_OBJECT *element = &dsd->Package.Elements[i];

        if (element->Type == ACPI_TYPE_PACKAGE)
        {
            printf("\nFound Package at index %u:\n", i);
            FAcpiPrintPackage(element, 1);
        }
    }

    ACPI_FREE(dsd_buffer.Pointer);
}

int FAcpiWalkThroughDeviceExample(void)
{
    ACPI_STATUS status = AE_OK;
    FAcpiMmioDev *dev;
    int i, j;

    memset(&dev_enumrated, 0, sizeof(dev_enumrated));
    dev_enum_index = 0U;

    for (i = 0; i < sizeof(dev_hid) / sizeof(dev_hid[0]); i++)
    {
        FAcpiDeviceSearch(dev_hid[i].hid);
    }

    if (status != AE_OK)
    {
        printf("%s@%d: ACPICA devie walk through example [failure].\r\n", __func__, __LINE__);
        return FACPI_EXAMPLE_FAILED;
    }
    else
    {
        printf("%s@%d: ACPICA devie walk through example [success].\r\n", __func__, __LINE__);
        return FACPI_EXAMPLE_OK;
    }
}
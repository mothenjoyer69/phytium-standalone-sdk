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
 * FilePath: fdt_display_table_example.c
 * Date: 2025-07-09 15:22:56
 * LastEditTime: 2025-07-09 15:22:56
 * Description:  This file is for FDT display example function.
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

#include "fdt_display_table_example.h"

#include "bsd_core.h"

#include "libfdt_env.h"
#include "libfdt.h"

/************************** Constant Definitions *****************************/
enum
{
    FFDT_EXAMPLE_OK = 0,
    FFDT_EXAMPLE_FAILED,
};

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/

/***************** Macros (Inline Functions) Definitions *********************/
#define FACPI_EXAMPLE_TAG "FACPI_EXAMPLE"
#define FACPI_ERROR(format, ...)   FT_DEBUG_PRINT_E(FACPI_EXAMPLE_TAG, format, ##__VA_ARGS__)
#define FACPI_WARN(format, ...)    FT_DEBUG_PRINT_W(FACPI_EXAMPLE_TAG, format, ##__VA_ARGS__)
#define FACPI_INFO(format, ...)    FT_DEBUG_PRINT_I(FACPI_EXAMPLE_TAG, format, ##__VA_ARGS__)
#define FACPI_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FACPI_EXAMPLE_TAG, format, ##__VA_ARGS__)
/************************** Function Prototypes ******************************/
void *bsd_osal_get_fdt(void);

/************************** Function *****************************************/
int FFdtTableDisplayExample(void)
{
    if (bsd_display_fdt_table())
    {
        printf("%s@%d: FDT dump example [failure].\r\n", __func__, __LINE__);
        return FFDT_EXAMPLE_FAILED;
    }
    else
    {
        printf("%s@%d: FDT dump example [success].\r\n", __func__, __LINE__);
        return FFDT_EXAMPLE_OK;
    }
}

int FFdtFindWdtNodeExample(void)
{
    const void *fdt;
    int node;
    int ret = FFDT_EXAMPLE_OK;
    uint32_t max_wdt_index;

    fdt = bsd_osal_get_fdt();
    max_wdt_index = 0;
    node = -1;

    while ((node = fdt_node_offset_by_compatible(fdt, node, "phytium,wdt")) >= 0) 
    {
        int subnode;
        const uint32_t *val;
        int len;
        uint32_t phandle;
        uint32_t wdt_index;

        const char *node_name = fdt_get_name(fdt, node, NULL);
        if (node_name == NULL)
        {
            printf("failed to get node name\n");
            continue;
        }

        printf("%s:\n", node_name);

        val = fdt_getprop(fdt, node, "reg", &len);
        if (val == NULL || len != 8 * sizeof(uint32_t))
        {
            printf("failed to get node reg, len = %d\n", len);
            ret = FFDT_EXAMPLE_FAILED;
            break;
        }

        uint32_t base_addr1 = fdt32_to_cpu(val[1]);
        uint32_t length1 = fdt32_to_cpu(val[3]);
        uint32_t base_addr2 = fdt32_to_cpu(val[5]);
        uint32_t length2 = fdt32_to_cpu(val[7]);

        printf("\treg <0x%x ~ 0x%x> <0x%x ~ 0x%x>\n", 
               base_addr1, base_addr1 + length1,
               base_addr2, base_addr2 + length2);

        val = fdt_getprop(fdt, node, "interrupts", &len);
        if (val == NULL || len != 3 * sizeof(uint32_t)) 
        {
            printf("failed to get node interrupts, len = %d\n", len);
            ret = FFDT_EXAMPLE_FAILED;
            break;
        }
    
        uint32_t irqnum = (fdt32_to_cpu(val[0]) == 0 ? 32 : 16) + fdt32_to_cpu(val[1]);
        printf("\tirq: %u\n", irqnum);
    
        val = fdt_getprop(fdt, node, "timeout-sec", &len);
        if (val == NULL || len != 1 * sizeof(uint32_t))
        {
            printf("failed to get node timeout-sec, len = %d\n", len);
            ret = FFDT_EXAMPLE_FAILED;
            break;
        }

        uint32_t timeout = fdt32_to_cpu(*val);
        printf("\ttimeout: %u\n", timeout);
    }

    if (ret != FFDT_EXAMPLE_OK)
    {
        printf("%s@%d: LibFDT find device node example [failure].\r\n", __func__, __LINE__);
    }
    else
    {
        printf("%s@%d: LibFDT find device node example [success].\r\n", __func__, __LINE__);
    }

    return ret;
}
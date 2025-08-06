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
 * FilePath: acpi_cpu_freq_ctrl_example.c
 * Date: 2025-07-09 15:22:56
 * LastEditTime: 2025-07-09 15:22:56
 * Description:  This file is for ACPI CPU frequency scale example function.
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

/************************** Constant Definitions *****************************/
enum
{
    FACPI_EXAMPLE_OK = 0,
    FACPI_EXAMPLE_FAILED,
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

/************************** Function *****************************************/

int FAcpiCpuFreqScaleExample(uint32_t new_freq)
{
    uint32_t old_freq = 0, cur_freq = 0;
    int ret;

    ret = bsd_get_acpi_cppc_cpu_frequency(0U, &old_freq);
    if (ret)
    {
        printf("failed to get init cpu freq !!!\r\n");
        goto err_exit;
    }

    ret = bsd_set_acpi_cppc_cpu_frequency(0U, new_freq);
    if (ret)
    {
        printf("failed to set cpu freq !!!\r\n");
        goto err_exit;
    }

    ret = bsd_get_acpi_cppc_cpu_frequency(0U, &cur_freq);
    if (ret)
    {
        printf("failed to get new cpu freq !!!\r\n");
        goto err_exit;
    }

    if (cur_freq == new_freq)
    {
        printf("cpu freqency has been change from %dMHz to %dMHz success\n", 
            old_freq, cur_freq);
    }

err_exit:
    if (ret)
    {
        printf("%s@%d: ACPI CPU frequency scale example [failure].\r\n", __func__, __LINE__);
        return FACPI_EXAMPLE_FAILED;
    }
    else
    {
        printf("%s@%d: ACPI CPU frequency scale example [success].\r\n", __func__, __LINE__);
        return FACPI_EXAMPLE_OK;
    }
}

int FAcpiCpuFreqGetExample(void)
{
    uint32_t cur_freq = 0;
    int ret;

    ret = bsd_get_acpi_cppc_cpu_frequency(0U, &cur_freq);
    if (ret)
    {
        printf("failed to get current cpu freq !!!\r\n");
        goto err_exit;
    }

    printf("current cpu freqency is %dMHz\n", cur_freq);

err_exit:
    if (ret)
    {
        printf("%s@%d: ACPI CPU frequency scale example [failure].\r\n", __func__, __LINE__);
        return FACPI_EXAMPLE_FAILED;
    }
    else
    {
        printf("%s@%d: ACPI CPU frequency scale example [success].\r\n", __func__, __LINE__);
        return FACPI_EXAMPLE_OK;
    }
}
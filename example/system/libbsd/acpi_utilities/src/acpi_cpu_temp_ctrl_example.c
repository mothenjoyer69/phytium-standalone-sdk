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
 * FilePath: acpi_cpu_temp_ctrl_example.c
 * Date: 2025-07-09 15:22:56
 * LastEditTime: 2025-07-09 15:22:56
 * Description:  This file is for ACPI CPU temp example function.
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
int FAcpiCpuTempertureGetExample(void)
{
    uint32_t temp;
    int ret;

    ret = bsd_get_acpi_cpu_temperature(&temp);
    if (ret)
    {
        goto err_exit;
    }

    printf("current CPU temperture is %f C\n", (float)temp / 10);

err_exit:
    if (ret)
    {
        printf("%s@%d: ACPI CPU temperture example [failure].\r\n", __func__, __LINE__);
        return FACPI_EXAMPLE_FAILED;
    }
    else
    {
        printf("%s@%d: ACPI CPU temperture [success].\r\n", __func__, __LINE__);
        return FACPI_EXAMPLE_OK;
    }
}
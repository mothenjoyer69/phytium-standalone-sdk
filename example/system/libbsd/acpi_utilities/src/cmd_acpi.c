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
 * FilePath: cmd_acpi.c
 * Date: 2025-07-09 15:22:56
 * LastEditTime: 2025-07-09 15:22:56
 * Description:  This file is for ACPI example entry.
 *
 * Modify History:
 *  Ver      Who        Date         Changes
 * -----    ------     --------    --------------------------------------
 *  1.0   zhugengyu    2025/7/19   first commit
 */

/***************************** Include Files *********************************/
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#ifdef CONFIG_USE_LETTER_SHELL
#include "shell.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "ftypes.h"

#include "acpi_cpu_temp_ctrl_example.h"
#include "acpi_cpu_freq_ctrl_example.h"

enum
{
    FACPI_EXAMPLE_OK = 0,
    FACPI_EXAMPLE_INVALID_PARAM,
};

/* usage info function for xxx example */
static void FAcpiExampleUsage(void)
{
    printf("Usage:\r\n");
    printf("acpi cpu_tempature_example\r\n");
    printf("-- get current cpu tempature.\r\n");
    printf("acpi cpu_freqency_set_example\r\n");
    printf("-- set cpu frequency.\r\n");
    printf("acpi cpu_freqency_get_example\r\n");
    printf("-- get cpu frequency.\r\n");
}

/* entry function for SD example */
static int FAcpiExampleEntry(int argc, char *argv[])
{
    int ret = 0;

    if (argc < 2)
    {
        FAcpiExampleUsage();
        return FACPI_EXAMPLE_INVALID_PARAM;
    }

    if (!strcmp(argv[1], "cpu_tempature_example"))
    {
        ret = FAcpiCpuTempertureGetExample();
    }
    else if (!strcmp(argv[1], "cpu_freqency_set_example"))
    {
        uint32_t new_freq = 2500;
        if (argc >= 3)
        {
            new_freq = strtol(argv[2], NULL, 0);
        }

        ret = FAcpiCpuFreqScaleExample(new_freq);
    }
    else if (!strcmp(argv[1], "cpu_freqency_get_example"))
    {
        ret = FAcpiCpuFreqGetExample();
    }

    return ret;
}

/* register command for SD example */
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), acpi, FAcpiExampleEntry, ACPI example);
#endif
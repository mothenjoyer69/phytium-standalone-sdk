/*
 * Copyright (C) 2023, Phytium Technology Co., Ltd.   All Rights Reserved.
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
 * FilePath: main.c
 * Date: 2023-09-25 14:53:41
 * LastEditTime: 2023-09-27 17:36:39
 * Description:  This file is for the template example functions
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   wangxiaodong  2023/9/27  first release
 */

#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#ifdef CONFIG_USE_LETTER_SHELL
#include "shell_port.h"
#else
#include "acpi_cpu_freq_ctrl_example.h"
#include "acpi_cpu_temp_ctrl_example.h"
#endif

#include "bsd_core.h"

int main()
{
    int ret = bsd_system_init();
    if (ret != 0)
    {
        return ret;
    }

#ifdef CONFIG_USE_LETTER_SHELL
    /* if shell command is enabled, register example entry as shell command */
    LSUserShellLoop();    
#else
    /* if shell command is not enabled, run example one by one */
#ifdef CONFIG_TARGET_PD2308
    FAcpiCpuTempertureGetExample();
    FAcpiCpuFreqGetExample();
    FAcpiCpuFreqScaleExample(625);
    FAcpiCpuFreqGetExample();
    FAcpiCpuTempertureGetExample();
#endif
#endif

    return ret;
}
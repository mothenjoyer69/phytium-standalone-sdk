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
 * FilePath: acpi_cpu_freq_ctrl_example.h
 * Date: 2025-07-09 15:22:56
 * LastEditTime: 2025-07-09 15:22:56
 * Description:  This file is for ACPI CPU frequency scale example function.
 *
 * Modify History:
 *  Ver      Who        Date         Changes
 * -----    ------     --------    --------------------------------------
 *  1.0   zhugengyu    2025/7/19   first commit
 */

#ifndef  ACPI_CPPC_CPU_FREQ_SCALE_EXAMPLE_H
#define  ACPI_CPPC_CPU_FREQ_SCALE_EXAMPLE_H

/***************************** Include Files *********************************/
#include "ftypes.h"

#ifdef __cplusplus
extern "C"
{
#endif

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/
int FAcpiCpuFreqScaleExample(uint32_t new_freq);
int FAcpiCpuFreqGetExample(void);

#ifdef __cplusplus
}
#endif

#endif
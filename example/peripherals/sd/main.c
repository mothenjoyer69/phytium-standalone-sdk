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
 * Date: 2023-04-05 15:22:56
 * LastEditTime: 2023-04-07 13:49:25
 * Description:  This file is for SD example main function.
 *
 * Modify History:
 *  Ver      Who        Date         Changes
 * -----    ------     --------    --------------------------------------
 *  1.0   liqiaozhong  2023/4/7    first commit with init and RW examples
 */
/***************************** Include Files *********************************/
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#ifdef CONFIG_USE_LETTER_SHELL
    #include "shell_port.h"
#endif

#include "fsl_sdmmc_osa.h"

#if defined(CONFIG_FSL_SDMMC_USE_FSDIF) || defined(CONFIG_FSL_SDMMC_USE_FSDIF_V2)
    #include "sdif_tf_detect_example.h"
    #include "sdif_tf_read_write_example.h"
    #include "sdif_tf_bench_example.h"
    #include "sdif_emmc_detect_example.h"
    #include "sdif_emmc_read_write_example.h"
    #include "sdif_emmc_bench_example.h"
#endif

#if defined(CONFIG_FSL_SDMMC_USE_FSDMMC)
    #include "sdmmc_tf_detect_example.h"
    #include "sdmmc_tf_read_write_example.h"
#endif
/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/************************** Function *****************************************/
int main()
{
#ifdef CONFIG_USE_LETTER_SHELL
    /* if shell command is enabled, register example entry as shell command */
    LSUserShellLoop();    
#else
    /* if shell command is not enabled, run example one by one */

#if defined(CONFIG_FSL_SDMMC_USE_FSDIF) || defined(CONFIG_FSL_SDMMC_USE_FSDIF_V2)
    FSdifSDHCCardDetectExample();
    FSdifSDHCCardReadWriteExample();
    FSdifSDHCCardBenchExample(0U);
#if defined(CONFIG_FSL_SDMMC_ENABLE_MMC)
    FSdifEmmcDetectExample();
    FSdifEmmcReadWriteExample();
    FSdifEmmcBenchExample(0U);
#endif
#endif

#if defined(CONFIG_FSL_SDMMC_USE_FSDMMC)
    FSdmmcTfCardDetectExample();
    FSdmmcTfCardReadWriteExample();
#endif

#endif

    return 0;
}
/*
 * Copyright : (C) 2023 Phytium Information Technology, Inc.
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

#if defined(CONFIG_FSL_SDMMC_USE_FSDIF)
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

#if defined(CONFIG_FSL_SDMMC_USE_FSDIF)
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
/*
 * Copyright (C) 2022, Phytium Technology Co., Ltd.   All Rights Reserved.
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
 * Date: 2022-02-10 14:53:41
 * LastEditTime: 2022-02-17 17:36:17
 * Description:  This file is for fatfs example main function
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhangyan   2023/8/3   first release
 */
/***************************** Include Files *********************************/

#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#ifdef CONFIG_USE_LETTER_SHELL
#include "shell_port.h"
#endif

#include "ram_fatfs_example.h"
#include "tf_fatfs_example.h"
#include "emmc_fatfs_example.h"
#include "sata_fatfs_example.h"
#include "sata_pcie_fatfs_example.h"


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

#ifdef CONFIG_FATFS_RAM_DISK
    FRamFatfsExample();
#endif
#ifdef CONFIG_FATFS_SDMMC_FSDIF_TF
    FTfFatfsExample();
#endif
#ifdef CONFIG_FATFS_SDMMC_FSDIF_EMMC
    FEmmcFatfsExample();
#endif
#ifdef CONFIG_FATFS_FSATA
    FSataFatfsExample();
#endif
#ifdef CONFIG_FATFS_FSATA_PCIE
    FSataPcieFatfsExample();
#endif

#endif
    return 0;
}

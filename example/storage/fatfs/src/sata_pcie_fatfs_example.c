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
 * FilePath: sata_pcie_fatfs_example.c
 * Date: 2023-08-07 14:53:42
 * LastEditTime: 2023-08-07 17:46:03
 * Description:  This file is for sata pcie fatfs example function implmentation
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhangyan   2023/8/3   first release
 */

/***************************** Include Files *********************************/
#include <stdio.h>
#include <string.h>

#include "ftypes.h"
#include "ff_utils.h"

#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#include "sata_pcie_fatfs_example.h"
/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/
/* variables used in example */
static ff_fatfs sata_pcie_fatfs;
static TCHAR path_buff[256];
/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/************************** Function *****************************************/

/* function of sata pcie fatfs example*/
int FSataPcieFatfsExample()
{
    int ret = 0;

    MKFS_PARM opt = {0};
    /*cyc test time*/
    u32 cyc = 3;
    /*set the mount point*/
    const char *mount_point = FF_SATA_PCIE_DISK_MOUNT_POINT;
    /*set the mount point*/
    const char *file_path = "logfile.txt";
    /*format option (FM_FAT, FM_FAT32, FM_EXFAT and FM_SFD)*/
    opt.fmt = FM_EXFAT;

    sprintf(path_buff, "%s", mount_point);
    /*format and set up fatfs*/
    ret = ff_setup(&sata_pcie_fatfs, path_buff, &opt, TRUE);
    if (ret != 0)
    {
        printf("ff_setup failed.ret = %d\n", ret);
        goto exit;
    }
    /*print relevant information after successful set up fatfs*/
    ff_dump_info(path_buff);

    /*basic test*/
    ret = ff_basic_test(mount_point, file_path);
    if (ret != 0)
    {
        printf("mount_point failed.\n");
        goto exit;
    }
    /*cycle test*/
    ret = ff_cycle_test(path_buff, cyc);
    if (ret != 0)
    {
        printf("ff_cycle_test failed.\n");
        goto exit;
    }
    
exit:
    /* print message on sata pcie fatfs example run result */
    if (0 == ret)
    {
        printf("%s@%d: sata pcie fatfs example [success].\r\n", __func__, __LINE__);
    }
    else
    {
        printf("%s@%d: sata pcie fatfs example [failure].\r\n", __func__, __LINE__);
    }

    return ret;
}
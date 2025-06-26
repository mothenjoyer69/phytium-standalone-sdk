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
 * FilePath: emmc_fatfs_example.c
 * Date: 2023-08-07 14:53:42
 * LastEditTime: 2023-08-07 17:46:03
 * Description:  This file is for emmc fatfs example function implmentation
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

#if defined(CONFIG_FATFS_SDMMC_FSDIF_TF) || defined(CONFIG_FATFS_SDMMC_FSDIF_EMMC)
#include "fsdif_timing.h"
#endif
#include "fsl_sdmmc.h"
#include "emmc_fatfs_example.h"
/************************** Constant Definitions *****************************/
#define EMMC_BLK_SIZE       512U
#define EMMC_TRANS_BLK      256U
#define EMMC_START_SECTOR   0U
#define EMMC_BENCH_CYC      5U

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/
/* variables used in example */
static ff_fatfs emmc_fatfs;
static TCHAR path_buff[256];
static BYTE test_buf[EMMC_BLK_SIZE * EMMC_TRANS_BLK] __attribute((aligned(EMMC_BLK_SIZE))) = {0xCF};
static const QWORD test_tot_len = SZ_1M * 200;
/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/************************** Function *****************************************/

/* function of emmc fatfs example*/
int FEmmcFatfsExample()
{
    int ret = 0;

    MKFS_PARM opt = {0};
    /*bench test cycle*/
    u32 cyc = 3;
    /*set the mount point*/

#ifdef CONFIG_FATFS_SDMMC_FSDMMC_TF
    const char *mount_point = FF_FSDMMC_TF_DISK_MOUNT_POINT;/*support FT2000/4,D2000*/
#elif defined CONFIG_FATFS_SDMMC_FSDIF_EMMC
    const char *mount_point = FF_FSDIF_EMMC_DISK_MOUNT_POINT;/*support E2000,PhytiumPi*/
#endif

    FSdifTimingInit();
    SDMMC_OSAInit();

    /*set the mount point*/
    const char *file_path = "logfile.txt";
    /*format option (FM_FAT, FM_FAT32, FM_EXFAT and FM_SFD)*/
    opt.fmt = FM_EXFAT;
    opt.align = EMMC_BLK_SIZE;
    /* set allocate unit as 512KB to speed up read/write, 
     if not set. cluster size is 32KB(32768) by default */
    opt.au_size = 512 * 1024;

    sprintf(path_buff, "%s", mount_point);
    /*format and set up fatfs*/
    ret = ff_setup(&emmc_fatfs, path_buff, &opt, TRUE);
    if (ret != 0)
    {
        printf("ff_setup failed.\n");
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

    cyc = EMMC_BENCH_CYC;
    while (cyc--)
    {
        /*fileio speed bench*/
        ret = ff_fileio_speed_test(path_buff, test_buf, sizeof(test_buf), test_tot_len);
        if (ret != 0)
        {
            printf("ff_fileio_speed_test failed.\n");
            goto exit;
        }
    }

    cyc = EMMC_BENCH_CYC;
    while (cyc--)
    {
        /*diskio speed bench*/
        ret = ff_diskio_speed_bench(path_buff, EMMC_START_SECTOR, test_buf, sizeof(test_buf), test_tot_len);
        if (ret != 0)
        {
            printf("ff_diskio_speed_bench failed.\n");
            goto exit;
        }
    }
    

    SDMMC_OSADeInit();
    FSdifTimingDeinit();
    
exit:
    /* print message on emmc fatfs example run result */
    if (0 == ret)
    {
        printf("%s@%d: emmc fatfs example [success].\r\n", __func__, __LINE__);
    }
    else
    {
        printf("%s@%d: emmc fatfs example [failure].\r\n", __func__, __LINE__);
    }

    return ret;
}
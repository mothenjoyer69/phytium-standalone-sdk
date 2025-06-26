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
 * FilePath: cmd_canfd.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:46:03
 * Description:  This file is for can cmd catalogue
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhangyan   2023/2/24   first release
 * 2.0   huangjin   2023/12/06  add can box test
 */

/***************************** Include Files *********************************/
#include <stdio.h>
#include <string.h>
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#ifdef CONFIG_USE_LETTER_SHELL
#include "shell.h"
#include "strto.h"

#include "canfd_intr_loopback_mode_example.h"
#include "canfd_polled_loopback_mode_example.h"
#include "canfd_id_filter_example.h"
#include "canfd_box_example.h"

/* usage info function for canfd example */
static void FCanfdExampleUsage(void)
{
    printf("Usage:\r\n");
    printf("canfd intr \r\n");
    printf("-- run canfd interrupt loopback mode example at controller \r\n");
    printf("canfd polled \r\n");
    printf("-- run canfd polled loopback mode example at controller\r\n");
#if defined(CONFIG_TARGET_PE220X)
    printf("canfd filter \r\n");
    printf("-- run canfd id filter example at controller\r\n");
#endif
    printf("canfd box \r\n");
    printf("-- run can box test example at controller\r\n");
    printf("-- <can_id> 0/1, default can_id=1 \r\n");
    printf("-- <arb_baud> 50~1000kbps, default arb_baud=1000kbps \r\n");
    printf("-- <data_baud> 50~5000kbps, default data_baud=1000kbps \r\n");
    printf("-- <ide> 0/1, default ide=0\r\n");
    printf("-- <send_times> send number of times, default times=1\r\n");
    printf("-- <recv_times> recv number of times, default times=1\r\n");
}

/* entry function for canfd example */
static int FCanfdExampleEntry(int argc, char *argv[])
{
    int ret = 0;
    u32 can_id = 0;
    u32 arb_baud = 0;
    u32 data_baud = 0;
    boolean ide = 0;
    u32 send_times = 0;
    u32 recv_times = 0;

    /* check input args of example, exit if invaild */
    if (argc < 2)
    {
        FCanfdExampleUsage();
        return -1;
    }

    /* parser example input args and run example */
    if (!strcmp(argv[1], "intr"))
    {
        ret = FCanfdIntrLoopbackExample();
    }

    if (!strcmp(argv[1], "polled"))
    {
        ret = FCanfdPolledLoopbackExample();
    }

#if defined(CONFIG_TARGET_PE220X)
    if (!strcmp(argv[1], "filter"))
    {
        ret = FCanfdIdFilterExample();
    }
#endif

    else if (!strcmp(argv[1], "box"))
    {
        if (argc >= 8)
        {
            can_id = (u32)simple_strtoul(argv[2], NULL, 10);
            arb_baud = (u32)simple_strtoul(argv[3], NULL, 10);
            data_baud = (u32)simple_strtoul(argv[4], NULL, 10);
            ide = (u32)simple_strtoul(argv[5], NULL, 10);
            send_times = (u32)simple_strtoul(argv[6], NULL, 10);
            recv_times = (u32)simple_strtoul(argv[7], NULL, 10);
        }
        else
        {
            can_id = 1;
            arb_baud = 1000000;
            data_baud = 1000000;
            ide = 0;
            send_times = 1;
            recv_times = 1;
        }

        ret = FCanfdBoxTestExample(can_id, arb_baud, data_baud, ide, send_times, recv_times);
    }

    return ret;
}

/* register command for canfd example */
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), canfd, FCanfdExampleEntry, canfd example);
#endif
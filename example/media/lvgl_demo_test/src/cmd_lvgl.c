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
 * FilePath: cmd_media.c
 * Date: 2022-12-06 14:53:42
 * LastEditTime: 2023-02-20 18:48:42
 * Description:  This file is for defining the lvgl test commands
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 *  1.0  liusm      2023/07/12      example test init
 */

/***************************** Include Files *********************************/
#include <string.h>
#include <stdio.h>
#include "strto.h"
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif
#ifdef CONFIG_USE_LETTER_SHELL
#include "ftypes.h"
#include "fdebug.h"
#include "shell.h"
#include "ferror_code.h"

#include "lvgl_example.h"



/************************** Variable Definitions *****************************/

/************************** Function Prototypes ******************************/

static void FMediaCmdUsage(void)
{
    printf("Usage:\r\n");
    printf("    lvgl run \r\n");
    printf("        -- probe media,lvgl running\r\n");
}

static FError FMediaCmdEntry(int argc, char *argv[])
{
    FError ret = FT_SUCCESS ;
    if (argc < 2)
    {
        FMediaCmdUsage();
        return -1;
    }

    if (!strcmp(argv[1], "run"))
    {
        ret = FMediaLvglExample();
    }

    return  ret;
}


SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), lvgl, FMediaCmdEntry, test Lvgl);
#endif //CONFIG_USE_LETTER_SHELL
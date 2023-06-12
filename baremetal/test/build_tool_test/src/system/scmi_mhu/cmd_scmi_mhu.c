/*
 * @Copyright : (C) 2022 Phytium Information Technology, Inc. 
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
 * @FilePath: cmd_scmi_mhu.c
 * @Date: 2023-05-04 15:46:00
 * @LastEditTime: 2023-05-04 15:46:00
 * @Description:  This file is for 
 * 
 * @Modify History: 
 *  Ver   Who  Date   Changes
 * ----- ------  -------- --------------------------------------
 */
/*
 * Copyright : (C) 2022 Phytium Information Technology, Inc. 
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
 * FilePath: cmd_scmi_mhu.c
 * Date: 2023-01-04 13:44:57
 * LastEditTime: 2023-01-04 13:44:57
 * Description:  This file is for shell command
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0 liushengming 2023/01/04 init
 */

/***************************** Include Files *********************************/
#include <string.h>
#include <stdio.h>
#include "strto.h"
#include "ftypes.h"
#include "fdebug.h"
#include "shell.h"
#include "fassert.h"
#include "fparameters.h"
#include "fsleep.h"

#include "scmi_mhu_example.h"
/************************** Function Prototypes ******************************/
#define FCHAN_ID (1U << 0)

static void FScmiCmdUsage()
{
    printf("Usage:\r\n");
    printf("scmi init\r\n");
    printf("-- Scmi init, scmi will use the mhu transport message\r\n");
    printf("scmi auto\r\n");
    printf("-- Auto running,use base protocol\r\n");
}

static int FScmiCmdEntry(int argc, char *argv[])
{
    int ret = 0;

    if (argc < 2)
    {
        FScmiCmdUsage();
        return -1;
    }

    if (!strcmp(argv[1], "auto"))
    {
        return FScmiRun(FCHAN_ID, TRUE);
    }
    else
    {
        FScmiCmdUsage();
        return -1;
    }
}

SHELL_EXPORT_EXIT_MSG(scmi) =
{
    {0, "success"},
    {-1, "input args is not enough"},
    {-2, "can't get version"}
};

SHELL_EXPORT_CMD_MSG(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), scmi, FScmiCmdEntry, test scmi);

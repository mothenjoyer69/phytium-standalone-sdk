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
 * Date: 2023-03-27 14:54:41
 * Last Modified: 2024-02-04 11:04:42
 * Description:  This file is for gdma main function.
 *
 * Modify History:
 *  Ver      Who         Date         Changes
 * -----   ------      --------     --------------------------------------
 *  1.0  liqiaozhong   2023/3/28    first commit
 *  2.0  liqiaozhong   2024/2/4     mark error func when shell command is not enabled
 */
/***************************** Include Files *********************************/
#include "ftypes.h"
#include <stdio.h>

#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#ifdef CONFIG_USE_LETTER_SHELL
#include "shell_port.h"
#endif

#include "gdma_direct_transfer_example.h"
#include "gdma_bdl_transfer_example.h"
#include "gdma_performance_example.h"
#include "gdma_abort_example.h"
#include "gdma_multi_channel_example.h"
/******************************* Main Function *******************************/
#ifdef CONFIG_USE_LETTER_SHELL /* if shell command is enabled, register example entry as shell command */
int main()
{
    LSUserShellLoop();
    return 0;
}
#else /* if shell command is not enabled, run examples one by one */
typedef int (*SysExampleFuncPtr)(void);

int main()
{
    int err_func_num = 0;
    int ret = 0;
    SysExampleFuncPtr functions[] = {
        FGdmaDirectTransferExample,
        FGdmaBDLTransferExample,
        FGdmaPerformanceExample,
        FGdmaAbortExample,
        FGdmaMultiChannelExample
    };
    const char* func_names[] = {
        "GDMA direct transfer example",
        "GDMA BDL transfer example",
        "GDMA performance example",
        "GDMA abort example",
        "GDMA multi-channel example"
    };
    int func_num = sizeof(functions) / sizeof(SysExampleFuncPtr);
    const char* error_func_names[func_num];
    
    /* Mark error function(s) */
    for (int i = 0; i < func_num; i++) {
        printf("\r\nStart %s...\r\n", func_names[i]);
        ret = functions[i]();
        if (ret != 0) 
        {
            error_func_names[err_func_num] = func_names[i];
            err_func_num++;
        }
    }
    
    if (err_func_num > 0)
    {
        printf("\r\nError occurred, function(s) with error:\r\n");
        for (int i = 0; i < err_func_num; i++) {
            printf("%s\r\n", error_func_names[i]);
        }
        printf("[system_project_failure]\r\n");
    }
    else
    {
        printf("\r\nAll GDMA examples ran successfully.\r\n");
        printf("[system_project_success]\r\n");
    }

    return 0;
}
#endif
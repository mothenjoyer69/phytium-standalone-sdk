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
 * FilePath: cmd_timer_tacho.c
 * Date: 2022-05-10 14:53:42
 * LastEditTime: 2022-05-10 17:48:28
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
/***************************** Include Files *********************************/
#include <string.h>
#include <stdio.h>
#include "strto.h"
#include "kernel.h"

#include "sdkconfig.h"
#include "ft_types.h"
#include "ft_debug.h"
#include "ft_assert.h"

#include "../src/shell.h"
#include "timer_tacho_example.h"
#include "fsleep.h"
#include "parameters.h"
/************************** Constant Definitions *****************************/
#define TACHO_ID 12 /*E2000 release board*/ 
/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/************************** Variable Definitions *****************************/

/*****************************************************************************/
static void FTimerCmdUsage()
{
    printf("usage:\r\n");
    printf("    timer init <num> <time-mode> <times>\r\n");
    printf("        --init timer <num> range is [0~37].\r\n");
    printf("                    <time-mode> is set [0] once or [1] cycle.\r\n");
    printf("                    <times> [u32 or u64] microseconds.\r\n");
    printf("    timer start <times> <ForceLoad>\r\n");
    printf("        -- start timer <times> microseconds 'parameter can be omitted' .\r\n");
    printf("                       <ForceLoad> 'Acting on times' 0 effective next time  or 1 Effective immediately.\r\n");
    printf("    timer auto\r\n");
    printf("        -- running all timers auto.\r\n");
    printf("    timer stop\r\n");
    printf("        -- stop timer.\r\n");
    printf("    timer deinit\r\n");
    printf("        -- deinit timer.\r\n");
}

static void FTachoCmdUsage()
{
    printf("usage:\r\n");
    printf("    tacho probe <num> <tacho_mode>\r\n");
    printf("        --<num> is use tacho(num),range is [0~16].\r\n");
    printf("        --<tacho_mode> select tachometer [1] or capture [0] mode.\r\n");
    printf("    tacho getrpm\r\n");
    printf("        --Tacho Get RPM,and print RPM value.\r\n");
    printf("    tacho getcnt\r\n");
    printf("        --Tacho Get pulse times,and print the value.\r\n");
    printf("    tacho auto\r\n");
    printf("        -- running tacho 12 auto.\r\n");
    printf("    tacho deinit\r\n");
    printf("        --deinit tacho.\r\n");
}

static int FTimerCmdEntry(int argc, char *argv[])
{
    int ret = 0;
    u8 num;
    boolean timer_mode;
    boolean force_load;

    u64 times;
    if (argc < 2)
    {
		FTimerCmdUsage();
        return -1;
	} 

    if (!strcmp(argv[1], "init"))
    {
        if (argc < 5)
        {
            FTimerCmdUsage();
            return -1;
        }
        num = (u8)simple_strtoul(argv[2], NULL, 16);
        timer_mode = (boolean)simple_strtoul(argv[3], NULL, 16);
        if (timer_mode)
        {
            timer_mode = TRUE;
        }
        else
        {
            timer_mode = FALSE;
        }

        times = (u64)simple_strtoul(argv[4], NULL, 10);
        ret = FTimerFunctionInit(num,timer_mode,times);
    }
    else if (!strcmp(argv[1], "start"))
    {
        if (argc == 2)
        {
            times = 0;
        }
        else if (argc == 4)
        {
            times = (u64)simple_strtoul(argv[2], NULL, 10);
            force_load = (boolean)simple_strtoul(argv[3], NULL, 16);
            if (force_load)
            {
                force_load = TRUE;
            }
            else
            {
                force_load = FALSE;
            }
        }
        else
        {
            FTimerCmdUsage();
            return -1;
        }

        FTimerStartTest(times, force_load);
    }
    else if (!strcmp(argv[1], "stop"))
    {
        FTimerStopTest();
    }
    else if (!strcmp(argv[1], "deinit"))
    {
        FTimerDeInitTest();
    }
    else if (!strcmp(argv[1], "dump"))
    {
        FTimerDebug();
    }
    else if (!strcmp(argv[1], "runtimer"))
    {
        ret = FTimerFunctionInit(0,1,1000000);/*循环模式，定时1s*/
        if(FTIMER_TACHO_SUCCESS != ret)
        {
            return ret;
        }
        
        ret = FTimerStartTest(0, 1);/*使用初始化值，立即生效计时器*/
        if(FTIMER_TACHO_SUCCESS != ret)
        {
            return ret;
        }
    }
    else if (!strcmp(argv[1], "auto"))
    {
        u32 id = 0;
        while (id < TIMER_NUM)
        {
            printf("Once timer id:%d start...\r\n", id);
            ret = FTimerFunctionInit(id, 0, 2000000); /*1s单次定时*/
            if(FTIMER_TACHO_SUCCESS != ret)
            {
                return ret;
            }
            ret = FTimerStartTest(0, 1);/*使用初始化值，立即生效计时器*/
            if(FTIMER_TACHO_SUCCESS != ret)
            {
                return ret;
            }
            fsleep_millisec(2100);/*2.1s*/
            FTimerDeInitTest();


            printf("Cyc timer id:%d start...\r\n",id);
            ret = FTimerFunctionInit(id, 1, 1000000); /*1s循环定时*/
            if(FTIMER_TACHO_SUCCESS != ret)
            {
                return ret;
            }
            ret = FTimerStartTest(0, 1);/*使用初始化值，立即生效计时器*/
            if(FTIMER_TACHO_SUCCESS != ret)
            {
                return ret;
            }
            fsleep_millisec(10100);/*10.1s*/
            FTimerDeInitTest();
            id++;
        }
    }
    else
    {
        FTimerCmdUsage();
        return -1;
    }
    
    return ret;
}

static int FTachoCmdEntry(int argc, char *argv[])
{
    int ret = 0;
    u8 id;
    boolean tacho_mode;
    if (argc < 2)
    {
		FTachoCmdUsage();
        return -1;
	} 

    if (!strcmp(argv[1], "probe"))
    {
        if (argc < 4)
        {
            FTachoCmdUsage();
            return -1;
        }

        id = (u8)simple_strtoul(argv[2], NULL, 10);
        tacho_mode = (boolean)simple_strtoul(argv[3], NULL, 16);

        if (tacho_mode)
        {
            tacho_mode = TRUE;
        }
        else
        {
            tacho_mode = FALSE;
        }

        ret = FTachoFunctionInit(id,tacho_mode);
        return ret;
    }
    else if (!strcmp(argv[1], "getrpm"))
    {
        ret = FTachoGetRPM();
        return ret;
    }
    else if (!strcmp(argv[1], "auto"))
    {
        ret = FTachoFunctionInit(TACHO_ID,1);
        if(FTIMER_TACHO_SUCCESS != ret)
        {
            return ret;
        }
        fsleep_millisec(10);
        ret = FTachoGetRPM();
        FTachoDeinitTest();
        
        ret = FTachoFunctionInit(TACHO_ID, 0);
        if(FTIMER_TACHO_SUCCESS != ret)
        {
            return ret;
        }
        for (size_t i = 0; i < 5; i++)
        {
            FTachoPrintCaptureCnt();
            fsleep_millisec(33*i);
        }
        fsleep_millisec(400);
        FTachoDeinitTest();
    }
    else if (!strcmp(argv[1], "getcnt"))
    {
        FTachoPrintCaptureCnt();
    }
    else if(!strcmp(argv[1], "deinit"))
    {
        FTachoDeinitTest();
    }
    else
    {
        FTachoCmdUsage();
    }

    return ret;
}

SHELL_EXPORT_EXIT_MSG(timer) =
{
    {0, "success"},
    {-1, "input args is not enough"},
    {-2, "invalid input args"},

    {FTIMER_TACHO_ERR_IS_READ, "timer test alreay inited,maybe you should deinit."},
    {FTIMER_TACHO_ERR_NOT_READY, "timer test not yet init"},
    {FTIMER_TACHO_ERR_INVAL_PARM, "invalid paras for timer test"},
    {FTIMER_TACHO_ERR_INIT_FAILED, "timer test initialization failed"},
    {FTIMER_TACHO_ERR_ABORT, "timer test abort"},
    {FTIMER_TACHO_ERR_FAILED, "timer test failed"},
    {FTIMER_TACHO_ERR_NOT_SUPPORT, "timer test config not support"}
};

SHELL_EXPORT_EXIT_MSG(tacho) =
{
    {0, "success"},
    {-1, "input args is not enough"},
    {-2, "invalid input args"},

    {FTIMER_TACHO_ERR_IS_READ, "tacho test alreay inited,maybe you should deinit."},
    {FTIMER_TACHO_ERR_NOT_READY, "tacho test not yet init"},
    {FTIMER_TACHO_ERR_INVAL_PARM, "invalid paras for tacho test"},
    {FTIMER_TACHO_ERR_INIT_FAILED, "tacho test initialization failed"},
    {FTIMER_TACHO_ERR_ABORT, "tacho test abort"},
    {FTIMER_TACHO_ERR_FAILED, "tacho test failed"},
    {FTIMER_TACHO_ERR_NOT_SUPPORT, "tacho test config not support"}
};

SHELL_EXPORT_CMD_MSG(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), timer, FTimerCmdEntry, test timer driver);
SHELL_EXPORT_CMD_MSG(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), tacho, FTachoCmdEntry, test tacho driver);

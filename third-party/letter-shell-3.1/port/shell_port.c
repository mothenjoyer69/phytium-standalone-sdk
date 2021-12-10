/*
 * Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-08-27 16:10:29
 * @LastEditTime: 2021-11-17 15:25:50
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include "../src/shell.h"
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "ft_assert.h"
#include "parameters.h"
#include "interrupt.h"
#include "fpl011.h"
#include "fpl011_hw.h"
#include "shell_port.h"

Shell shell_object;
u32 shell_last_result = 0;
char shell_buffer[4096];
extern void LSUserShellWrite(char data);
extern signed char LSUserShellRead(char *data);
extern void LSSerialConfig();
extern void LSSerialWaitLoop();

/**
 * @brief 用户shell初始化
 *
 * Note: Call this function will lead to infinite loop
 */
void LSUserShellLoop(void)
{
    u32 reg_val;

    LSSerialConfig();

    shell_object.write = LSUserShellWrite;
    shell_object.read = LSUserShellRead;
    shellInit(&shell_object, shell_buffer, 4096);

    LSSerialWaitLoop();
}

/**
 * @name: LSUserGetLastRet
 * @msg: 获取上一条命令的执行返回值
 * @return {*}
 */
int LSUserGetLastRet(void)
{
    return shell_object.lastRet;
}

/**
 * @name: 通过letter shell执行一行命令
 * @msg: 
 * @return {*}
 * @param {char} *cmd
 */
void LSUserExec(const char *cmd)
{
    LSUserPrintf("exec: '%s'==========\r\n", cmd);
    shellRun(&shell_object, cmd);
    LSUserPrintf("================\r\n");
    return;
}

void LSUserSetResult(u32 result)
{
    shell_last_result = result;
}

u32 LSUserGetResult()
{
    return shell_last_result;
}

void LSUserSlient(boolean slient)
{
    shell_object.slient = slient ? 1 : 0;
}

boolean LSUserIsSlient(void)
{
    return (1 == shell_object.slient);
}

void LSUShowVersion(void)
{
    shellWriteVersion(&shell_object);
}

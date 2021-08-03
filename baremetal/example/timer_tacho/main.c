/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-07-09 08:08:39
 * @LastEditTime: 2021-07-16 14:17:25
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include <stdio.h>
#include "ft_types.h"
#include "ft_assert.h"

extern void TimerTest();

static void AssertCallback(const char *File, s32 Line)
{
    printf("Assert Error is %s : %d \r\n", File, Line);
}

extern void TimerFunctionTestCases();
int main()
{
    FtAssertSetCb((FtAssertCallback)AssertCallback);
    TimerFunctionTestCases();
    return 0;
}
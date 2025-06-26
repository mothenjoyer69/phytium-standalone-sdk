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
 * FilePath: main.c
 * Created Date: 2023-06-16 13:26:03
 * Last Modified: 2025-06-11 09:39:51
 * Description:  This file is for
 * 
 * Modify History:
 *  Ver      Who        Date               Changes
 * -----  ----------  --------  ---------------------------------
 * 1.0     huanghe     2023-06-16          init code
 */



#include <stdio.h>
#include "sdkconfig.h"
#include "ftypes.h"
#include "fpsci.h"
#include "fsleep.h"


void SlaveTestCode(void)
{
    int cnt = 5;
    printf("stat to slave test\n");
    do
    {
        /* code */
        fsleep_millisec(1000) ;
        printf("slave: count down %d \n",cnt);
        cnt -- ;
    } while (cnt > 0);
    FPsciCpuOff() ;
    printf("code must die \n");
}


int main(void)
{
    SlaveTestCode();

    return 0;
}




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
 * FilePath: loop_test.c
 * Created Date: 2023-12-04 16:44:36
 * Last Modified: 2023-12-04 17:38:51
 * Description:  This file is for
 * 
 * Modify History:
 *  Ver      Who        Date               Changes
 * -----  ----------  --------  ---------------------------------
 */
#include "funwind.h"



static void FUnwindtestB(void);

static void FUnwindtestC(void);


void FUnwindtestA(void) 
{

    FUnwindtestB();

}

static void FUnwindtestB(void) 
{
    FUnwindtestC();
}

static void FUnwindtestC(void) 
{
    FUnwindBacktrace(NULL) ;
}
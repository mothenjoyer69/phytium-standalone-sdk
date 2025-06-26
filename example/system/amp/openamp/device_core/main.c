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
 * @FilePath: main.c
 * @Date: 2023-04-17 17:06:27
 * @LastEditTime: 2023-04-17 17:06:27
 * @Description:  This file is for 
 * 
 * @Modify History: 
 *  Ver     Who         Date        Changes
 * -----    ------      --------    --------------------------------------
 * 1.0  liushengming    2023/04/17  first release
 */
/***************************** Include Files *********************************/

#include "ftypes.h"
#include "fpsci.h"
#include "fsleep.h"
#include "fprintk.h"
#include "fdebug.h"

/************************** Function Prototypes ******************************/

extern int rpmsg_demo_listening(int argc, char *argv[]);

int main(void)
{
    int ret = 0;

    while (!ret)
    {
        ret = rpmsg_demo_listening(0,NULL);
    }

    return ret;
}



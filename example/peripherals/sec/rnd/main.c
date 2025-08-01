/*
 * Copyright (C) 2025, Phytium Technology Co., Ltd.   All Rights Reserved.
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
 * Created Date: 2025-07-04 18:21:24
 * Last Modified: 2025-07-30 14:51:24
 * @Description:  This file is for fsec rnd test
 *
 * @Modify History:
 *  Ver   Who           Date         Changes
 * ----- ------         --------    --------------------------------------
 * 1.0   kkp        2025/06/20      first release
 */
/***************************** Include Files *********************************/
#include <stdio.h>
#include "ftypes.h"
#include "fsleep.h"
#include "fprintk.h"
#include "stdio.h"
#include "fdebug.h"
#include "fcache.h"
#include "sdkconfig.h"
#ifdef CONFIG_USE_LETTER_SHELL
#include "shell_port.h"
#endif


/************************** Function Prototypes ******************************/
int main(int argc, char **argv)
{

#ifdef CONFIG_USE_LETTER_SHELL
    /* if shell command is enabled, register example entry as shell command */
    LSUserShellLoop();  
#else
    /*run the rnd example*/
  	FSecRndPtrngExample(0,100);
#endif
    return 0;
}


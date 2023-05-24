/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc.
 *
 * SPDX-License-Identifier: Apache-2.0.
 *
 * @Date: 2021-12-09 17:12:52
 * LastEditTime: 2023-01-11 15:36:09
 * @Description:  This file is for openamp test
 *
 * @Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   huanghe    2022/06/20      first release
 */
/***************************** Include Files *********************************/

#include "ftypes.h"
#include "fpsci.h"
#include "shell.h"
#include "fsleep.h"
#include "fprintk.h"
#include "fdebug.h"



/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/

/***************** Macros (Inline Functions) Definitions *********************/

#define OPENAMP_MAIN_DEBUG_TAG "OPENAMP_MAIN"
#define OPENAMP_MAIN_DEBUG_I(format, ...) FT_DEBUG_PRINT_I(OPENAMP_MAIN_DEBUG_TAG, format, ##__VA_ARGS__)
#define OPENAMP_MAIN_DEBUG_W(format, ...) FT_DEBUG_PRINT_W(OPENAMP_MAIN_DEBUG_TAG, format, ##__VA_ARGS__)
#define OPENAMP_MAIN_DEBUG_E(format, ...) FT_DEBUG_PRINT_E(OPENAMP_MAIN_DEBUG_TAG, format, ##__VA_ARGS__)


/************************** Function Prototypes ******************************/

extern void TestLetterShell() ;
extern int rpmsg_echo(int argc, char *argv[]) ;

#ifdef CONFIG_DEBUG_CODE

int main(void)
{
    s32 ret ;
    ret = 0 ;
    if (ret)
    {
        OPENAMP_MAIN_DEBUG_E("Failed to initialize system. \n");
        return ret;
    }
    TestLetterShell() ;
}

#else

int main(void)
{
    OPENAMP_MAIN_DEBUG_I("complier %s ,%s \r\n", __DATE__, __TIME__) ;
    rpmsg_echo(0, NULL);
    return 0 ;
}

#endif


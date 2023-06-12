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
 * FilePath: cmd_fspim.c
 * Date: 2022-03-30 13:42:53
 * LastEditTime: 2022-03-30 13:42:54
 * Description:  This file is for providing user command functions.
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0  zhugengyu   2022/4/15    first commit
 * 1.1  zhugengyu   2022/5/17    add spi lookback example
 */
/***************************** Include Files *********************************/
#include <string.h>
#include <stdio.h>
#include "strto.h"
#include "fkernel.h"

#include "sdkconfig.h"
#include "ftypes.h"
#include "fdebug.h"
#include "fassert.h"

#include "../src/shell.h"
#include "fspim_ops.h"
/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/************************** Variable Definitions *****************************/

/*****************************************************************************/
static void FSpimCmdUsage()
{
    printf("usage:\r\n");
    printf("    spim init [id] <test-type>\r\n");
    printf("        -- Initialize the spim\r\n");
    printf("            1: test mode\r\n");
    printf("            x: not test mode\r\n");
    printf("    spim deinit\r\n");
    printf("        -- Deinitialize spim\r\n");
    printf("    spim loopback <type>\r\n");
    printf("        -- The loopback test is started at the spim\r\n");
    printf("            0: Poll transmission is carried out via fifo\r\n");
    printf("            1: The transmission is interrupted by the fifo\r\n");
}

static int FSpimCmdEntry(int argc, char *argv[])
{
    int ret = 0;

    if (argc < 2)
    {
        FSpimCmdUsage();
        return -1;
    }

    if (!strcmp(argv[1], "init"))
    {
        boolean test_mode = FALSE;
        boolean bit_16 = FALSE;
        u32 spi_id = 2;

        if (argc >= 3)
        {
            spi_id = (u32)simple_strtoul(argv[2], NULL, 10);
        }

        if (argc >= 4)
        {
            if (1 == (u32)simple_strtoul(argv[3], NULL, 10))
            {
                test_mode = TRUE;
            }
            else
            {
                test_mode = FALSE;
            }
        }

        if (argc >= 5)
        {
            if (!strcmp(argv[4], "16"))
            {
                bit_16 = TRUE;
            }
            else
            {
                bit_16 = FALSE;
            }
        }

        if (test_mode)
        {
            printf("spi-%d internal loop back in test mode \r\n", spi_id);
        }
        else
        {
            printf("spi-%d loop back by connect MOSI and MISO \r\n", spi_id);
        }

        ret = FSpimOpsInit(spi_id, test_mode, FALSE, bit_16);
    }
    else if (!strcmp(argv[1], "deinit"))
    {
        ret = FSpimOpsDeInit();
    }
    else if (!strcmp(argv[1], "loopback"))
    {
        u32 test_type = 0;
        u32 bytes = 32;
        if (argc >= 3)
        {
            test_type = (u32)simple_strtoul(argv[2], NULL, 10);
        }

        if (argc >= 4)
        {
            bytes = (u32)simple_strtoul(argv[3], NULL, 10);
        }

        if (FSPIM_OPS_LOOPBACK_POLL_FIFO == test_type)
        {
            printf("The fifo transmits %d bytes in a round robin\r\n", bytes);
        }
        else if (FSPIM_OPS_LOOPBACK_INTERRUPT == test_type)
        {
            printf("interrupt transfer %d bytes by fifo\r\n", bytes);
        }
        else
        {
            return -2;
        }

        ret = FSpimLoopBack(bytes, test_type);
    }

    return ret;
}

SHELL_EXPORT_EXIT_MSG(spim) =
{
    {0, "success"},
    {-1, "Not enough input parameters"},
    {-2, "Invalid input parameters"},
    {FSPIM_OPS_ALREADY_INIT, "Loopback testing has started"},
    {FSPIM_OPS_NOT_YET_INIT, "Loopback tests don't have init yet"},
    {FSPIM_OPS_INVALID_PARA, "Invalid loopback test parameter"},
    {FSPIM_OPS_INIT_FAILED, "loopback test initialization failed"},
    {FSPIM_OPS_TEST_ABORT, "Loopback test aborted"},
    {FSPIM_OPS_TEST_FAILED, "The loopback test failed"},
    {FSPIM_OPS_TRANS_TIMEOUT, "The spi transmission timeout time"},
    {FSPIM_OPS_TRANS_FAILED, "The spi transmission failure"},
    {FSPIM_OPS_NOT_SUPPORT, "The loopback test configuration is not supported"}
};

SHELL_EXPORT_CMD_MSG(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), spim, FSpimCmdEntry, test spim driver);
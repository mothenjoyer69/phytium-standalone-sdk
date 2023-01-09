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
 * FilePath: cmd_gdma.c
 * Date: 2022-05-17 17:21:48
 * LastEditTime: 2022-05-17 17:21:49
 * Description:  This files is for gdma cmd
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   huanghe    2021-11-5    init commit
 * 1.1   zhugengyu  2022-5-16    modify according to tech manual.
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
#include "fparameters.h"

#include "../src/shell.h"
#include "fgdma_ops.h"
/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/
#define FGDMA_RD_BUF_LEN  256

/************************** Function Prototypes ******************************/

/************************** Variable Definitions *****************************/
static u8 src_buf[FGDMA_RD_BUF_LEN] __attribute__((aligned(64))) = {0};
static u8 dst_buf[FGDMA_RD_BUF_LEN] __attribute__((aligned(64))) = {0};

/*****************************************************************************/
static void FGdmaCmdUsage()
{
    printf("usage:\r\n");
    printf("    gdma init <poll>\r\n");
    printf("        -- Initialize the gdma instance\r\n");
    printf("            <poll>: Wait for dma to end by polling, otherwise wait by interrupt\r\n");
    printf("    gdma deinit\r\n");
    printf("        -- Deinitialize the gdma instance\r\n");
    printf("    gdma memcpy <chan_id> <bytes> <content>\r\n");
    printf("        -- do memcpy in direct mode\r\n");
    printf("            <chan_id>: The Gdma channel does memcpy, e.g 0\r\n");
    printf("            <bytes>: The total number of bytes in memcpy, e.g. 64\r\n");
    printf("            <cotent>: Custom strings in memcpy, e.g. 'hello-world gdma'\r\n");
    printf("    gdma 2dmemcpy <chan_id> <bytes> <content> <pre_buf_bytes>\r\n");
    printf("        -- do memcpy in BDL mode by multiple ways\r\n");
    printf("            <chan_id>: The Gdma channel does memcpy, e.g 0\r\n");
    printf("            <bytes>: The total number of bytes in memcpy, e.g. 64\r\n");
    printf("            <cotent>: Custom strings in memcpy, e.g. 'hello-world gdma'\r\n");
    printf("            <pre_buf_bytes>: Bytes in each BDL, e.g. 8\r\n");
    printf("    gdma 4dmemcpy <chan_id> <chan_num> <bytes> <content>\r\n");
    printf("        -- memcpy is in BDL mode with multiple channels\r\n");
    printf("            <chan_id>: The first Gdma channel does memcpy, e.g 0\r\n");
    printf("            <chan_num>: The number of the Gdma channel executes memcpy, e.g 0\r\n");
    printf("            <bytes>: The total number of bytes in memcpy, e.g. 64\r\n");
    printf("            <cotent>: Custom strings in memcpy, e.g. 'hello-world gdma'\r\n");
    printf("    gdma auto\r\n");
    printf("        -- Automated memcpy testing\r\n");
}

static int FGdmaCmdEntry(int argc, char *argv[])
{
    int ret = 0;

    if (argc < 2)
    {
        FGdmaCmdUsage();
        return -1;
    }

    if (!strcmp(argv[1], "init"))
    {
        u32 id = FGDMA0_ID;
        boolean intr_en = TRUE;

        if (argc >= 3)
        {
            id = (u32)simple_strtoul(argv[2], NULL, 10);
        }

        if (argc >= 4)
        {
            intr_en = FALSE;
        }

        ret = FGdmaOpsInit(id, intr_en);
    }
    else if (!strcmp(argv[1], "deinit"))
    {
        ret = FGdmaOpsDeInit();
    }
    else if (!strcmp(argv[1], "memcpy"))
    {
        fsize_t bytes = 32;
        u32 chan_id = 0;
        const char *content = "copy whatever u like";
        fsize_t cp_len;

        if (argc >= 3)
        {
            chan_id = (u32)simple_strtoul(argv[2], NULL, 10);
        }

        if (argc >= 4)
        {
            bytes = (fsize_t)simple_strtoul(argv[3], NULL, 10);
        }

        if (argc >= 5)
        {
            content = argv[4];
        }

        cp_len = strlen(content) + 1;
        if ((FGDMA_RD_BUF_LEN < bytes) || (FGDMA_RD_BUF_LEN < cp_len) || (bytes < cp_len))
        {
            return FGDMA_OPS_INVALID_PARAM;
        }

        memcpy(src_buf, content, cp_len);
        memset(dst_buf, 0xff, bytes);
        ret = FGdmaOpsMemCopy(chan_id, (u8 *)dst_buf, (u8 *)src_buf, bytes);
    }
    else if (!strcmp(argv[1], "2dmemcpy"))
    {
        fsize_t bytes = 32;
        u32 chan_id = 0;
        const char *content = "copy whatever u like";
        fsize_t cp_len;
        fsize_t pre_buf_bytes = 8;

        if (argc >= 3)
        {
            chan_id = (u32)simple_strtoul(argv[2], NULL, 10);
        }

        if (argc >= 4)
        {
            bytes = (fsize_t)simple_strtoul(argv[3], NULL, 10);
        }

        if (argc >= 5)
        {
            content = argv[4];
        }

        if (argc >= 6)
        {
            pre_buf_bytes = (fsize_t)simple_strtoul(argv[5], NULL, 10);
        }

        cp_len = strlen(content) + 1;
        if ((FGDMA_RD_BUF_LEN < bytes) || (FGDMA_RD_BUF_LEN < cp_len) ||
            (bytes < pre_buf_bytes) || (bytes % pre_buf_bytes))
        {
            return FGDMA_OPS_INVALID_PARAM;
        }

        memset(src_buf, 0xaa, bytes);
        memcpy(src_buf, content, cp_len);
        memset(dst_buf, 0xff, bytes);
        ret = FGdmaOpsMemCopyMulBuf(chan_id, (u8 *)dst_buf, (u8 *)src_buf,
                                    bytes, pre_buf_bytes);
    }
    else if (!strcmp(argv[1], "4dmemcpy"))
    {
        fsize_t bytes = 256;
        u32 chan_id = 0;
        u32 chan_num = 4;
        const char *content = "copy whatever u like";
        fsize_t cp_len;

        if (argc >= 3)
        {
            chan_id = (u32)simple_strtoul(argv[2], NULL, 10);
        }

        if (argc >= 4)
        {
            chan_num = (u32)simple_strtoul(argv[3], NULL, 10);
        }

        if (argc >= 5)
        {
            bytes = (fsize_t)simple_strtoul(argv[4], NULL, 10);
        }

        if (argc >= 6)
        {
            content = argv[5];
        }

        cp_len = strlen(content) + 1;
        if ((FGDMA_RD_BUF_LEN < bytes) || (FGDMA_RD_BUF_LEN < cp_len))
        {
            return FGDMA_OPS_INVALID_PARAM;
        }

        memset(src_buf, 0xaa, bytes);
        memcpy(src_buf, content, cp_len);
        memset(dst_buf, 0xff, bytes);
        ret = FGdmaOpsMemCopyMulChan(chan_id, chan_num, (u8 *)dst_buf, (u8 *)src_buf, bytes);
    }
    else if (!strcmp(argv[1], "auto"))
    {
        u32 id = FGDMA0_ID;
        boolean intr_en = TRUE;
        uintptr buf_len = SZ_1M;
        uintptr src_addr = 0xa0000000;
        uintptr dst_addr = 0xa0000000 + 2 * buf_len;

        if (argc >= 3)
        {
            src_addr = (uintptr)simple_strtoul(argv[2], NULL, 16);
        }

        if (argc >= 4)
        {
            dst_addr = (uintptr)simple_strtoul(argv[3], NULL, 16);
        }

        ret = FGdmaOpsAutoTest(id, intr_en, (u8 *)src_addr, (u8 *)dst_addr, buf_len);
    }

    return ret;
}

SHELL_EXPORT_EXIT_MSG(gdma) =
{
    {0, "success"},
    {-1, "Insufficient input parameters"},
    {FGDMA_OPS_ALREADY_INITED, "It's already initialized"},
    {FGDMA_OPS_NOT_YET_INIT, "Not initialized"},
    {FGDMA_OPS_INIT_FAILED, "Initialization failure"},
    {FGDMA_OPS_INVALID_PARAM, "Invalid input parameter"},
    {FGDMA_OPS_ALLOCATE_FAILED, "Failed to allocate dynamic memory"},
    {FGDMA_OPS_CREATE_CHAN_FAILED, "Failed to create a channel"},
    {FGDMA_OPS_CHAN_TRANS_FAILED, "Channel transmission failure"},
    {FGDMA_OPS_MEMCPY_TEST_FAILED, "memcpy test failure"}
};

SHELL_EXPORT_CMD_MSG(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), gdma, FGdmaCmdEntry, test gdma driver);
/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-08-05 17:40:56
 * @LastEditTime: 2021-08-06 15:05:20
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#include <stdio.h>
#include <string.h>
#include "ft_types.h"
#include "parameters.h"
#include "fsleep.h"
#include "sdci.h"

#define START_BLOCK 0
#define BLOCK_COUNT 1
#define BLOCK_SIZE  512

static u8 readBuf[BLOCK_COUNT * BLOCK_SIZE];
static u8 writeBuf[BLOCK_COUNT * BLOCK_SIZE] = 
"TEST SDCI Write and Read @@ Friday 2021-8-6 14:56";
static const u32 bufSize = BLOCK_COUNT * BLOCK_SIZE;
static SdciHostCtrl sdci;

void SdcardDiscoverTest()
{
    u32 ret = SDCI_SUCCESS;
    u32 loop;
    u32 cnt = 0;

    memset(&sdci, 0, sizeof(sdci));

    sdci.config = *SdciLookupConfig(SDCI_HOST_INSTANCE_0);
    ret = SdciHostInit(&sdci, &sdci.config);
    if (SDCI_SUCCESS != ret)
    {
        SDCI_ERROR("init failed 0x%x", ret);
        return;
    }

    ret = SdciSetClk(&sdci, 25*1000*1000);
    if (SDCI_SUCCESS != ret)
    {
        SDCI_ERROR("set clock failed 0x%x", ret);
        return;
    }

    ret = SdciCardDetect(&sdci);
    if (SDCI_SUCCESS != ret)
    {
        SDCI_ERROR("detect card failed 0x%x", ret);
        return;
    }

    printf("SD Card Discovered 0x%x\r\n", ret);
}

void SdcardWRTest()
{
    u32 ret = SDCI_SUCCESS;
    u32 loop;
    u32 cnt = 0;

    SdcardDiscoverTest();

    memset(readBuf, 0, bufSize);

    printf("card %s\r\n", SdciCardExists(&sdci) ? "exists":"not exists");

    printf("write buf is \r\n");
    FtDumpHexByte(writeBuf, bufSize);
    ret = SdciWriteBlk(&sdci, writeBuf, START_BLOCK, BLOCK_COUNT);
    if (SDCI_SUCCESS != ret)
    {
        SDCI_ERROR("write failed 0x%x", ret);
        return;
    }

    ret = SdciReadBlk(&sdci, readBuf, START_BLOCK, BLOCK_COUNT);
    if (SDCI_SUCCESS != ret)
    {
        SDCI_ERROR("read failed 0x%x", ret);
        return;
    }    

    printf("read buf is \r\n");
    FtDumpHexByte(readBuf, bufSize);

    printf("SD Card Read/Write finish 0x%x\r\n", ret);
}

void SdcardWRLoopTest()
{
    u32 ret = SDCI_SUCCESS;
    u32 loop;
    u32 cnt = 0;

    SdcardDiscoverTest();

    for (loop = 0; loop < bufSize; loop++)
    {
        readBuf[loop] = 0;
        writeBuf[loop] = loop % 256;
    }

    printf("start test!\r\n");
    while (1)
    {
        ret = SdciWriteBlk(&sdci,writeBuf, START_BLOCK, BLOCK_COUNT);
        if (SDCI_SUCCESS != ret)
        {
            SDCI_ERROR("write failed 0x%x", ret);
            break;
        }

        memset(readBuf, 0, bufSize);
        ret = SdciReadBlk(&sdci, readBuf, START_BLOCK, BLOCK_COUNT);
        if (SDCI_SUCCESS != ret)
        {
            SDCI_ERROR("read failed 0x%x", ret);
            break;
        }

        printf("buffer cmp count %d\r\n",cnt++);

        if (memcmp(readBuf, writeBuf, bufSize) == 0)
        {
            printf("buffer cmp same!\r\n");
        }
        else
        {
            printf("==============buffer cmp differrnt!==================\r\n");
            printf("writebuf is \r\n");
            FtDumpHexWord((u32 *)writeBuf, bufSize);
            printf("readbuf is \r\n");
            FtDumpHexWord((u32 *)readBuf, bufSize);
            break;
        }

        fsleep_seconds(2);
    }

    printf("sd card test finished 0x%x\r\n", ret);
}
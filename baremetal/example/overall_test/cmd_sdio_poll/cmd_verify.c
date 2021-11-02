/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-09-27 13:38:29
 * @LastEditTime: 2021-10-19 19:37:07
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "strto.h"
#include "fsleep.h"
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif
#include "ft_debug.h"
#include "cache.h"
#include "parameters.h"
#include "../src/shell.h"
#include "../port/shell_port.h"
#include "parameters.h"
#include "f_sdio.h"
#include "f_sdio_hw.h"

static u32 base_addr = FSDIO_HOST_0_BASE_ADDR;

#define FSDIO_OUT32(reg_off, reg_val) FtOut32(base_addr + (u32)(reg_off), (u32)(reg_val))
#define FSDIO_IN32(reg_off)  FtIn32(base_addr + (u32)(reg_off))

static void SdioSendPrivateCmd(u32 cmd, u32 arg)
{
    FSDIO_OUT32(FSDIO_REG_CMDARG_OFFSET, arg);

    int retries = 0;
    do
    {
        if ((0 == retries % 100) && (0 != retries))
            printf("card busy\r\n");
        fsleep_microsec(1);
    } while ((FSDIO_STATUS_CARD_BUSY & FSDIO_IN32(FSDIO_REG_STATUS_OFFSET)) && 
             (FSDIO_TIMEOUT > ++retries));

    if (FSDIO_TIMEOUT <= retries)
    {
        printf("wait card busy timeout\r\n");
    }

    FSDIO_OUT32(FSDIO_REG_CMD_OFFSET, cmd | FSDIO_CMD_START);

    retries = 0;
    do
    {
        if ((0 == retries % 100) && (0 != retries))
            printf("cmd sending\r\n");
        fsleep_microsec(1);
    } while ((FSDIO_IN32(FSDIO_CMD_START & FSDIO_REG_CMD_OFFSET)) && 
             (FSDIO_TIMEOUT > ++retries));

    if (FSDIO_TIMEOUT <= retries)
    {
        printf("wait cmd sending timeout\r\n");
    }             
}

static void SdioWaitCmd()
{
    u32 raw_stats, dma_status;
    int retries = 0;    

    //wait cmd
    while(1)
    {
        raw_stats = FSDIO_IN32(FSDIO_REG_RAW_INTS_OFFSET);
        //dma_status = FSDIO_IN32(FSDIO_REG_DMAC_STATUS_OFFSET);

        if (FSDIO_INT_CMD_BIT & raw_stats)
        {
            printf("cmd success\r\n");
            break;
        }
        else if (raw_stats)
        {
            printf("cmd exit 0x%x\r\n", raw_stats);
            break;
        }

        FSDIO_OUT32(FSDIO_REG_RAW_INTS_OFFSET, 0xffffffff);

        if (1000 < ++retries)
        {
            break;
        }

        if ((0 == retries % 100) && (0 != retries))
            printf("status: 0x%x \r\n", FSDIO_IN32(FSDIO_REG_STATUS_OFFSET));
    }
}

static void SdioSendCmd(u32 cmd, u32 arg, u32 opcode, const char *cmd_str)
{
    printf("====cmd %d [%s] start=======\r\n", opcode, cmd_str);

    if (FSDIO_CARD_DETECTED == (FSDIO_CARD_DETECTED & FSDIO_IN32(FSDIO_REG_CARD_DETECT_OFFSET)))
    {
        printf("card not exists\r\n");
        return;
    }

    SdioSendPrivateCmd(cmd, arg);
    SdioWaitCmd();
    printf("====cmd %d done=======\r\n", opcode);
}

static void SdioWaitDat()
{
    u32 status, raw_ints, dma_status;
    int retries = 0;

    printf("====wait data start===\r\n");

    while (1)
    {
        status = FSDIO_IN32(FSDIO_REG_STATUS_OFFSET);
        raw_ints = FSDIO_IN32(FSDIO_REG_RAW_INTS_OFFSET);
        dma_status = FSDIO_IN32(FSDIO_REG_DMAC_STATUS_OFFSET); 

        if (raw_ints & FSDIO_INT_DTO_BIT)
        {
            printf("data transfer success 0x%x 0x%x\r\n", raw_ints, dma_status);
            if (FSDIO_DMAC_STATUS_TI & dma_status)
            {
                printf("send data done \r\n");
            }

            if (FSDIO_DMAC_STATUS_RI & dma_status)
            {
                printf("recv data done \r\n");
            }
            break;
        }
        else if (raw_ints)
        {
            /*
                0x1114 bit 12, 8, 4, 2 HLE, Response timeout, Transmit FIFO data request, Command done
            */            
            printf("data transfer exit with status: 0x%x raw_ints: 0x%x dma_status: 0X%x\r\n", 
                    status, raw_ints, dma_status);
            break;
        }

        FSDIO_OUT32(FSDIO_REG_RAW_INTS_OFFSET, 0xffffffff);

        if (1000 < ++retries)
        {
            break;
        }

        /* 
            WRITE:
            status: 0x80001906 bit 31 12 11 8 3 2: DMA ACK, FIFO COUNT, DAT[3] FIFO FULL FIFO EMPTY
            raw_ints: 0x114 bit 8 4 2: RESP TIMEOUT, TX FIFO, COMMAND DONE
            dma: 0x2000 bit 13: SUSPEND

            READ:
            status: 0x1906 bit 12 11 8 3 2
            raw_ints: 0x114
            dma: 0x2000            
        */
        /*
            WRITE
            status: 0x8001f906 bit 31 16 15 14 13 12 11 8 3 2:  

            ints: 0x1114 bit 12 8 4 2 HLE
            dma: 0x2000
        */
        if ((0 == retries % 100) && (0 != retries))
            printf("status: 0x%x, ints: 0x%x dma: 0x%x\r\n", status, raw_ints, dma_status);        
    }

    printf("====wait data end===\r\n");
}

static int SdioVerifyEntry(int argc, char *argv[])
{
    int i;
    printf("====init=======\r\n");

    FSDIO_OUT32(FSDIO_REG_FIFOTH_OFFSET, 0x20070008);
    FSDIO_OUT32((FSDIO_REG_CLKENA_OFFSET), 0x0);
    FSDIO_OUT32((FSDIO_REG_UHS_REG_EXT_OFFSET), 0x0502);

    FSDIO_OUT32((FSDIO_REG_UHS_REG_OFFSET), 0x0); //设置电压为3.3v
    FSDIO_OUT32((FSDIO_REG_PWREN_OFFSET), 0x1); //打开供电开关
    FSDIO_OUT32((FSDIO_REG_CLKENA_OFFSET), 0x1);

    /* reset dma and fifo */
    FSDIO_OUT32(FSDIO_REG_CNTRL_OFFSET, FSDIO_CNTRL_FIFO_RESET | FSDIO_CNTRL_DMA_RESET | FSDIO_CNTRL_CONTROLLER_RESET);

    do
    {
        printf("wait fifo and dma reset done\r\n");
    } while ((FSDIO_CNTRL_FIFO_RESET | FSDIO_CNTRL_DMA_RESET | FSDIO_CNTRL_CONTROLLER_RESET) & FSDIO_IN32(FSDIO_REG_CNTRL_OFFSET));

    FSDIO_OUT32((FSDIO_REG_BUS_MODE_OFFSET), 0x80); //bit[7] 使能idma
    /* this lead to cmd timeout */
    //FSDIO_OUT32((FSDIO_REG_CNTRL_OFFSET), FSDIO_CNTRL_INT_ENABLE | FSDIO_CNTRL_USE_INTERNAL_DMAC);//bit[23,4] card voltage, enable int

    FSDIO_OUT32((FSDIO_REG_TMOUT_OFFSET), 0xffffffff); //set timeout

    /* reset card */
    FSDIO_OUT32(FSDIO_REG_CARD_RESET_OFFSET, FSDIO_CARD_RESET_ENABLE);

    /* clr intr */
    FSDIO_OUT32(FSDIO_REG_INT_MASK_OFFSET, 0);
    FSDIO_OUT32(FSDIO_REG_RAW_INTS_OFFSET, FSDIO_IN32(FSDIO_REG_RAW_INTS_OFFSET));
    FSDIO_OUT32(FSDIO_REG_DMAC_INT_ENA_OFFSET, 0);
    FSDIO_OUT32(FSDIO_REG_DMAC_STATUS_OFFSET, FSDIO_IN32(FSDIO_REG_DMAC_STATUS_OFFSET));

    /* update clk reg */
    FSDIO_OUT32((FSDIO_REG_CLKENA_OFFSET), 0x0);
    FSDIO_OUT32((FSDIO_REG_CLKDIV_OFFSET), 0x7e7dfa);
    FSDIO_OUT32((FSDIO_REG_CLKENA_OFFSET), 0x1); 
    SdioSendPrivateCmd(0x80200000, 0);

    SdioSendCmd(0xa0008000, 0x0, 0, "MMC_GO_IDLE_STATE");

    SdioSendCmd(0xa0000148, 0x000001aa, 8, "SD_SEND_IF_COND");

    u32 OCR_BUSY = 0x80000000;
    for (i = 0; i < 100; i++)
    {
        SdioSendCmd(0xa0000177, 0x0, 55, "MMC_APP_CMD");

        SdioSendCmd(0xa0000069, 0x41ff8000, 41, "SD_APP_OP_COND");

        if (OCR_BUSY & FSDIO_IN32(FSDIO_REG_RESP0_OFFSET))
        {
            printf("CMD 8 success \r\n");
            break;
        }
    }

    SdioSendCmd(0xb000014b, 0x0, 11, "Voltage Switch");

    FSDIO_OUT32((FSDIO_REG_CLKENA_OFFSET), 0x0);
    FSDIO_OUT32(FSDIO_REG_UHS_REG_EXT_OFFSET, 0x0);
    FSDIO_OUT32(FSDIO_REG_UHS_REG_OFFSET, 0x1);
    FSDIO_OUT32(FSDIO_REG_UHS_REG_EXT_OFFSET, 0x00000502);
    FSDIO_OUT32((FSDIO_REG_CLKENA_OFFSET), 0x1); 
    SdioSendPrivateCmd(0x80200000, 0);

    SdioSendCmd(0xa00001c2, 0x0, 2, "MMC_ALL_SEND_CID");

    SdioSendCmd(0xa0000143, 0x0, 3, "SD_SEND_RELATIVE_ADDR");
    u32 reg_val = FSDIO_IN32(FSDIO_REG_RESP0_OFFSET);
    u32 t = ((GENMASK(20, 4) &reg_val) >> 4);
    printf("t: 0x%x\r\n", t); /* 0x1a0 */

    /* 缺cmd9 */

    SdioSendCmd(0xa0000147, t, 7, "MMC_SELECT_CARD");

    //sd初始化完成
    //设置时钟25M
    /*
    printf("====update clk (25M)=======\r\n");
    FSDIO_OUT32((FSDIO_REG_UHS_REG_EXT_OFFSET), 0x0);
    FSDIO_OUT32((FSDIO_REG_UHS_REG_EXT_OFFSET), 0x202);
    printf("CCLK_READY: 0x%x\r\n", FSDIO_IN32((FSDIO_REG_CCLK_READY_OFFSET)));
    //read bit[1] ==1
    FSDIO_OUT32((FSDIO_REG_CLKENA_OFFSET), 0x0);

    printf("use clkdiv=0x080710\r\n");
    FSDIO_OUT32((FSDIO_REG_CLKDIV_OFFSET), 0x080710);

    FSDIO_OUT32((FSDIO_REG_CLKENA_OFFSET), 0x1);
    SdioSendPrivateCmd(0x80200000, 0);
    fsleep_microsec(1);
    printf("CMD: 0x%x\r\n", FSDIO_IN32((FSDIO_REG_CMD_OFFSET)));
    printf("====update clk done =======\r\n"); */

    fsleep_microsec(2);

    //设置4线宽模式：
    SdioSendCmd(0xa0000177, t, 55,  "MMC_APP_CMD");

    FSDIO_OUT32(FSDIO_REG_CTYPE_OFFSET, 1);
    SdioSendCmd(0xa0000146, 0x00000002, 6, "MMC_SWITCH");
    printf("set 4 width\r\n");

    SdioSendCmd(0xa0000150, 0x00000200, 16, "MMC_SET_BLOCKLEN");
    printf("set block length\r\n");

    //设置描述符表，写，首地址：0x234fb02000
    //FtOut32(0x234fb00000 0x8000002c
    FtOut32(0x234fb00000, 0x8000000c);
    FtOut32(0x234fb00004, 0x0);
    FtOut32(0x234fb00008, 0x200);
    FtOut32(0x234fb0000c, 0x0);
    FtOut32(0x234fb00010, 0x4fb02000);
    FtOut32(0x234fb00014, 0x23);
    FtOut32(0x234fb00018, 0x0);
    FtOut32(0x234fb0001c, 0x0);

    //写数据物理地址：234f002000 及地址+8K偏移：
    FtOut32(0x234fb02000, 0x55555555);
    FtOut32(0x234fb02004, 0xaaaaaaaa);
    FtOut32(0x234fb02008, 0xaaaaaaaa);
    FtOut32(0x234fb0200c, 0xaaaaaaaa);
    FtOut32(0x234fb02010, 0xaaaaaaaa);
    FtOut32(0x234fb02014, 0xaaaaaaaa);
    FtOut32(0x234fb02018, 0xaaaaaaaa);
    FtOut32(0x234fb0201c, 0xaaaaaaaa);
    FtOut32(0x234fb02020, 0xaaaaaaaa);
    FtOut32(0x234fb02024, 0xaaaaaaaa);
    FtOut32(0x234fb02028, 0xaaaaaaaa);
    FtOut32(0x234fb0202c, 0xaaaaaaaa);
    FtOut32(0x234fb02030, 0xaaaaaaaa);
    FtOut32(0x234fb02034, 0xaaaaaaaa);
    FtOut32(0x234fb02038, 0xaaaaaaaa);
    FtOut32(0x234fb0203c, 0xaaaaaaaa);
    FtOut32(0x234fb02040, 0xaaaaaaaa);
    FtOut32(0x234fb02044, 0xaaaaaaaa);
    FtOut32(0x234fb02048, 0xaaaaaaaa);
    FtOut32(0x234fb0204c, 0xaaaaaaaa);
    FtOut32(0x234fb02050, 0xaaaaaaaa);
    FtOut32(0x234fb02054, 0xaaaaaaaa);
    FtOut32(0x234fb02058, 0xaaaaaaaa);
    FtOut32(0x234fb0205c, 0xaaaaaaaa);
    FtOut32(0x234fb02060, 0xaaaaaaaa);
    FtOut32(0x234fb02064, 0xaaaaaaaa);
    FtOut32(0x234fb02068, 0x55555555);

    /* invalidate cache for write buffer */
    FCacheDCacheInvalidateRange(0x234fb02000, 0x200);

    //10）设置写描述符地址：
    FSDIO_OUT32((FSDIO_REG_DESC_LIST_ADDRL_OFFSET), 0x4fb00000);
    FSDIO_OUT32((FSDIO_REG_DESC_LIST_ADDRH_OFFSET), 0x23);
    FSDIO_OUT32(FSDIO_REG_BLKSIZ_OFFSET, 0x200);
    FSDIO_OUT32(FSDIO_REG_BYTCNT_OFFSET, 0x200);

    SdioSendCmd(0xa0000758, 0, 24, "MMC_WRITE_BLOCK_SINGLE");
    SdioWaitDat();

    //设置读描述符表：描述符表基地址addr:234f000000
    //FtOut32(0x234fb00000 0x8000002c
    FtOut32(0x234fb00000,0x8000000c);
    FtOut32(0x234fb00004,0x0);
    FtOut32(0x234fb00008,0x200);
    FtOut32(0x234fb0000c,0x0);
    FtOut32(0x234fb00010,0x4fb01000);
    FtOut32(0x234fb00014,0x23);
    FtOut32(0x234fb00018,0x0);
    FtOut32(0x234fb0001c,0x0);

    //10）设置读描述符地址：
    FSDIO_OUT32((FSDIO_REG_DESC_LIST_ADDRL_OFFSET), 0x4fb00000);
    FSDIO_OUT32((FSDIO_REG_DESC_LIST_ADDRH_OFFSET), 0x23);
    FSDIO_OUT32(FSDIO_REG_BLKSIZ_OFFSET, 0x200);
    FSDIO_OUT32((FSDIO_REG_BYTCNT_OFFSET), 0x200);

    FtOut32(0x234fb01000,0);
    FtOut32(0x234fb01004,0);
    FtOut32(0x234fb01008,0);
    FtOut32(0x234fb0100c,0);
    FtOut32(0x234fb01010,0);
    FtOut32(0x234fb01014,0);
    FtOut32(0x234fb01018,0);
    FtOut32(0x234fb0101c,0);
    FtOut32(0x234fb01020,0);
    FtOut32(0x234fb01024,0);
    FtOut32(0x234fb01028,0);
    FtOut32(0x234fb0102c,0);
    FtOut32(0x234fb01030,0);
    FtOut32(0x234fb01034,0);
    FtOut32(0x234fb01038,0);
    FtOut32(0x234fb0103c,0);
    FtOut32(0x234fb01040,0);
    FtOut32(0x234fb01044,0);
    FtOut32(0x234fb01048,0);

    SdioSendCmd(0xa0000351, 0x0, 17, "MMC_READ_BLOCK_SINGLE");
    SdioWaitDat();

    FCacheDCacheInvalidateRange(0x234fb01000, 0x200);
    FtDumpHexByte((u8 *)(void *)0x234fb01000, 30);

    return 0;
}
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), sdio_verify, SdioVerifyEntry, test sdio register);

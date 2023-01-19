/*
 * Copyright : (C) 2022 Phytium Information Technology, Inc. 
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
 * FilePath: nand_test.c
 * Date: 2022-12-15 17:54:48
 * LastEditTime: 2022-12-21 16:41:06
 * Description:  This file is for nand test
 * 
 * Modify History: 
 *  Ver   Who       Date   Changes
 * ----- ------  -------- --------------------------------------
 * 1.0   huanghe  2022/06/20 first release
 */

#include <string.h>
#include <stdio.h>
#include "strto.h"
#include "fparameters.h"
#include "ftypes.h"
#include "../src/shell.h"
#include "fio.h"
#include "fnand.h"
#include "fnand_hw.h"
#include "finterrupt.h"
#include "fsleep.h"
#include "fiopad.h"
#include "fpinctrl.h"
#include "fcpu_info.h"
#include "fdebug.h"
#define FNAND_TEST_DEBUG_TAG "FNAND_TEST"
#define FNAND_TEST_ERROR(format, ...) FT_DEBUG_PRINT_E(FNAND_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define FNAND_TEST_DEBUG_I(format, ...) FT_DEBUG_PRINT_I(FNAND_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define FNAND_TEST_DEBUG_W(format, ...) FT_DEBUG_PRINT_W(FNAND_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define FNAND_TEST_DEBUG_E(format, ...) FT_DEBUG_PRINT_E(FNAND_TEST_DEBUG_TAG, format, ##__VA_ARGS__)

#define PAGE_BUFF_STRING "TEST COED IS WRITE IN THIS SPACE"
#define PAGE_BUFF_OOB_STRING "abc"

FNand  fnand_instance;

#define SELECT_NAND_ADDR 0
#define PHY_ADDR_LENGTH 4096

static u8 finish_end = 0;
u8 page_buff[8 * 1024];
u8 page_oob_buff[64];

extern FError FNandSkipExample(int argc, char *argv[]);
extern FError FNandEccExample(int argc, char *argv[]);

static void FNandUsage(void)
{
    printf("usage:\r\n");
    printf("    fnand init\r\n");
    printf("        -- init fnand driver\r\n");
    printf("    fnand erase <page>\r\n");
    printf("        -- erase page ,page num is Page plus block address \r\n");
    printf("    fnand r_oob <page>\r\n");
    printf("        -- read page oob space,page num is Page plus block address \r\n");
    printf("    fnand w_oob <page>\r\n");
    printf("        -- write page oob space,page num is Page plus block address,write certian data \r\n");
    printf("    fnand r_hw_ecc <page>\r\n");
    printf("        -- read page with ecc ,page num is Page plus block address \r\n");
    printf("    fnand w_hw_ecc <page>\r\n");
    printf("        -- write page with ecc ,page num is Page plus block address,write certian data \r\n");
    printf("    fnand w_o_hw_ecc <page>\r\n");
    printf("        -- write page with ecc ,page num is Page plus block address,write certian data \r\n");
    printf("    fnand r_o_hw_ecc <page>\r\n");
    printf("        -- read page with ecc ,page num is Page plus block address,write certian data \r\n");
    printf("    fnand w_raw <page>\r\n");
    printf("        -- write page with ecc ,page num is Page plus block address,write certian data \r\n");
    printf("    fnand r_raw <page>\r\n");
    printf("        -- read page with ecc ,page num is Page plus block address,write certian data \r\n");
    printf("    fnand ecc_check \r\n");
    printf("        -- start check ecc data \r\n");
    printf("    fnand bbm \r\n");
    printf("        -- start bad block management test \r\n");
    printf("    fnand skip \r\n");
    printf("        -- start skip test \r\n");
    printf("    fnand erase_all \r\n");
    printf("        -- start erase all blocks test \r\n");


}


FError FNandPageFinishEnd(void *args)
{
    u32 timeout_cnt = 0;
    while (finish_end == 0)
    {
        if (timeout_cnt++ >= 10000)
        {
            FNAND_TEST_DEBUG_E("Wait Irq is timeout");
            return FNAND_OP_TIMEOUT;
        }
        fsleep_microsec(1);
    }

    finish_end = 0;
    /* 关闭所有中断 */
    FNandIrqDisable(&fnand_instance, FNAND_INTRMASK_ALL_INT_MASK);
    return 0;
}



void FnandIrqEventCallBack(void *args, FNAND_CALL_BACK_EVENT event)
{
    switch (event)
    {
        case FNAND_IRQ_BUSY_EVENT :
            FNAND_TEST_DEBUG_I("FNAND_IRQ_BUSY_EVENT");
            break;
        case FNAND_IRQ_DMA_BUSY_EVENT :
            FNAND_TEST_DEBUG_I("FNAND_IRQ_DMA_BUSY_EVENT");
            break;
        case FNAND_IRQ_DMA_PGFINISH_EVENT :
            finish_end = 1;
            break;
        case FNAND_IRQ_DMA_FINISH_EVENT :
            finish_end = 1;
            break;
        case FNAND_IRQ_FIFO_EMP_EVENT :
            FNAND_TEST_DEBUG_I("FNAND_IRQ_FIFO_EMP_EVENT");
            break;
        case FNAND_IRQ_FIFO_FULL_EVENT :
            FNAND_TEST_DEBUG_I("FNAND_IRQ_FIFO_FULL_EVENT");
            break;
        case FNAND_IRQ_FIFO_TIMEOUT_EVENT :
            FNAND_TEST_DEBUG_I("FNAND_IRQ_FIFO_TIMEOUT_EVENT");
            break;
        case FNAND_IRQ_CMD_FINISH_EVENT :
            finish_end = 1;
            break;
        case FNAND_IRQ_PGFINISH_EVENT :
            finish_end = 1;
            break;
        case FNAND_IRQ_RE_EVENT :
            FNAND_TEST_DEBUG_I("FNAND_IRQ_RE_EVENT");
            break;
        case FNAND_IRQ_DQS_EVENT :
            FNAND_TEST_DEBUG_I("FNAND_IRQ_DQS_EVENT");
            break;
        case FNAND_IRQ_RB_EVENT :
            FNAND_TEST_DEBUG_I("FNAND_IRQ_RB_EVENT");
            break;
        case FNAND_IRQ_ECC_FINISH_EVENT :
            finish_end = 1;
            // FNAND_TEST_DEBUG_I("FNAND_IRQ_ECC_FINISH_EVENT");
            break;
        case FNAND_IRQ_ECC_ERR_EVENT :
            FNAND_TEST_DEBUG_I("FNAND_IRQ_ECC_ERR_EVENT");
            break;
        default:
            FNAND_TEST_DEBUG_E("Event %d is invalid \r\n", event);
            return;
    }

}


static FError FNandTestInit(void)
{
    FError ret = 0;

    ret = FNandCfgInitialize(&fnand_instance, FNandLookupConfig(FNAND_INSTANCE0));
    if (ret != FT_SUCCESS)
    {
        printf("FNandCfgInitialize is failed \r\n");
        return -1;
    }

    u32 cpu_id;
    GetCpuId(&cpu_id);
    InterruptSetTargetCpus(fnand_instance.config.irq_num, cpu_id);

    FNandSetIsrHandler(&fnand_instance, FnandIrqEventCallBack, NULL);
    FNandOperationWaitIrqRegister(&fnand_instance, FNandPageFinishEnd, NULL);

    InterruptSetPriority(fnand_instance.config.irq_num, 0);
    InterruptInstall(fnand_instance.config.irq_num, FNandIrqHandler, &fnand_instance, "fnand");
    InterruptUmask(fnand_instance.config.irq_num);


    ret = FNandScan(&fnand_instance);

    if (ret != 0)
    {
        printf("FNandScan is failed \r\n");
        return -2;
    }

    return ret;
}




static int FNandTestInitEntry(int argc, char *argv[])
{
    int ret = 0;

#if defined(CONFIG_TARGET_E2000D) || defined(CONFIG_TARGET_E2000S)
    FPinSetConfig(FIOPAD_AL43, FPIN_FUNC1, FPIN_PULL_DOWN, FPIN_DRV4); /* nfc_dqs */
    FPinSetConfig(FIOPAD_AL45, FPIN_FUNC1, FPIN_PULL_NONE, FPIN_DRV4); /* nfc_wp_n */

    FPinSetConfig(FIOPAD_AC51, FPIN_FUNC0, FPIN_PULL_NONE, FPIN_DRV7); /* nfc_rb_n[0] */
    FPinSetConfig(FIOPAD_AC49, FPIN_FUNC0, FPIN_PULL_NONE, FPIN_DRV7); /* nfc_wen_clk */
    FPinSetConfig(FIOPAD_AE47, FPIN_FUNC0, FPIN_PULL_NONE, FPIN_DRV7); /* nfc_ren_wrn */
    FPinSetConfig(FIOPAD_W47, FPIN_FUNC0, FPIN_PULL_NONE, FPIN_DRV7);  /* nfc_cle */
    FPinSetConfig(FIOPAD_W51, FPIN_FUNC0, FPIN_PULL_NONE, FPIN_DRV7);  /* nfc_ale */

    FPinSetConfig(FIOPAD_W49, FPIN_FUNC0, FPIN_PULL_NONE, FPIN_DRV7);  /* nfc_data[0] */
    FPinSetConfig(FIOPAD_U51, FPIN_FUNC0, FPIN_PULL_NONE, FPIN_DRV7);  /* nfc_data[1] */
    FPinSetConfig(FIOPAD_U49, FPIN_FUNC0, FPIN_PULL_NONE, FPIN_DRV7);  /* nfc_data[2] */
    FPinSetConfig(FIOPAD_AE45, FPIN_FUNC0, FPIN_PULL_NONE, FPIN_DRV7); /* nfc_data[3] */
    FPinSetConfig(FIOPAD_AC45, FPIN_FUNC0, FPIN_PULL_NONE, FPIN_DRV7); /* nfc_data[4] */

    FPinSetConfig(FIOPAD_AE43, FPIN_FUNC0, FPIN_PULL_NONE, FPIN_DRV7); /* nfc_data[5] */
    FPinSetConfig(FIOPAD_AA43, FPIN_FUNC0, FPIN_PULL_NONE, FPIN_DRV7); /* nfc_data[6] */
    FPinSetConfig(FIOPAD_AA45, FPIN_FUNC0, FPIN_PULL_NONE, FPIN_DRV7); /* nfc_data[7] */
    FPinSetConfig(FIOPAD_W45, FPIN_FUNC0, FPIN_PULL_NONE, FPIN_DRV7);  /* nfc_ce_n[0] */
    FPinSetConfig(FIOPAD_AA47, FPIN_FUNC0, FPIN_PULL_NONE, FPIN_DRV7); /* nfc_ce_n[1] */
    FPinSetConfig(FIOPAD_U45, FPIN_FUNC0, FPIN_PULL_NONE, FPIN_DRV7);  /* nfc_rb_n[1] */
#elif defined(CONFIG_TARGET_E2000Q)
    FPinSetConfig(FIOPAD_AL47, FPIN_FUNC1, FPIN_PULL_DOWN, FPIN_DRV4); /* nfc_dqs */
    FPinSetConfig(FIOPAD_AL49, FPIN_FUNC1, FPIN_PULL_NONE, FPIN_DRV4); /* nfc_wp_n */

    FPinSetConfig(FIOPAD_AC55, FPIN_FUNC0, FPIN_PULL_NONE, FPIN_DRV7); /* nfc_rb_n[0] */
    FPinSetConfig(FIOPAD_AC53, FPIN_FUNC0, FPIN_PULL_NONE, FPIN_DRV7); /* nfc_wen_clk */
    FPinSetConfig(FIOPAD_AE51, FPIN_FUNC0, FPIN_PULL_NONE, FPIN_DRV7); /* nfc_ren_wrn */
    FPinSetConfig(FIOPAD_W51, FPIN_FUNC0, FPIN_PULL_NONE, FPIN_DRV7);  /* nfc_cle */
    FPinSetConfig(FIOPAD_W55, FPIN_FUNC0, FPIN_PULL_NONE, FPIN_DRV7);  /* nfc_ale */

    FPinSetConfig(FIOPAD_W53, FPIN_FUNC0, FPIN_PULL_NONE, FPIN_DRV7);  /* nfc_data[0] */
    FPinSetConfig(FIOPAD_U55, FPIN_FUNC0, FPIN_PULL_NONE, FPIN_DRV7);  /* nfc_data[1] */
    FPinSetConfig(FIOPAD_U53, FPIN_FUNC0, FPIN_PULL_NONE, FPIN_DRV7);  /* nfc_data[2] */
    FPinSetConfig(FIOPAD_AE49, FPIN_FUNC0, FPIN_PULL_NONE, FPIN_DRV7); /* nfc_data[3] */
    FPinSetConfig(FIOPAD_AC49, FPIN_FUNC0, FPIN_PULL_NONE, FPIN_DRV7); /* nfc_data[4] */

    FPinSetConfig(FIOPAD_AE47, FPIN_FUNC0, FPIN_PULL_NONE, FPIN_DRV7); /* nfc_data[5] */
    FPinSetConfig(FIOPAD_AA47, FPIN_FUNC0, FPIN_PULL_NONE, FPIN_DRV7); /* nfc_data[6] */
    FPinSetConfig(FIOPAD_AA49, FPIN_FUNC0, FPIN_PULL_NONE, FPIN_DRV7); /* nfc_data[7] */
    FPinSetConfig(FIOPAD_W49, FPIN_FUNC0, FPIN_PULL_NONE, FPIN_DRV7);  /* nfc_ce_n[0] */
    FPinSetConfig(FIOPAD_AA51, FPIN_FUNC0, FPIN_PULL_NONE, FPIN_DRV7); /* nfc_ce_n[1] */
    FPinSetConfig(FIOPAD_U49, FPIN_FUNC0, FPIN_PULL_NONE, FPIN_DRV7);  /* nfc_rb_n[1] */
#endif

    ret = FNandTestInit();
    if (ret != 0)
    {
        printf("Eerror FNandScan is failed \r\n");
        return ret;
    }

    return ret;
}


static FError FNandReadHwEccTest(int argc, char *argv[])
{
    u32 page = 0 ;
    memset(page_buff, 0xff, sizeof(page_buff));
    memset(page_oob_buff, 0xff, sizeof(page_oob_buff));
    FError ret;
    switch (argc)
    {
        case 3:
            page = simple_strtoul(argv[2], NULL, 16);
            printf("FNandToggleReadPageHwEcc is %d \r\n", page);
        case 2:
            ret = FNandReadPage(&fnand_instance, page, page_buff, 0, 2048, page_oob_buff, 0, sizeof(page_oob_buff), 0);

            if (ret != FT_SUCCESS)
            {
                return -5 ;
            }

            printf("read data is ok \r\n");
            FtDumpHexWord((const u32 *)page_buff, 2048);
            printf("read oob data is ok \r\n");
            FtDumpHexWord((const u32 *)page_oob_buff, sizeof(page_oob_buff));
            printf("%s \r\n", page_oob_buff);
            break;
        default:
            break ;
    }

    return  0;
}

static FError FNandReadHwEccTestOnly(int argc, char *argv[])
{
    u32 page = 0 ;
    memset(page_buff, 0xff, sizeof(page_buff));
    memset(page_oob_buff, 0xff, sizeof(page_oob_buff));
    FError ret;
    switch (argc)
    {
        case 3:
            page = simple_strtoul(argv[2], NULL, 16);
            printf("FNandToggleReadPageHwEcc is %d \r\n", page);
        case 2:
            ret = FNandReadPage(&fnand_instance, page, page_buff, 0, 2048, NULL, 0, sizeof(page_oob_buff), 0);

            if (ret != FT_SUCCESS)
            {
                return -5 ;
            }

            printf("read data is ok \r\n");
            FtDumpHexWord((const u32 *)page_buff, 2048);

            break;
        default:
            break ;
    }

    return  0;
}

static FError FNandReadRawTestOnly(int argc, char *argv[])
{
    u32 page = 0 ;
    memset(page_buff, 0xff, sizeof(page_buff));
    memset(page_oob_buff, 0xff, sizeof(page_oob_buff));
    FError ret;
    switch (argc)
    {
        case 3:
            page = simple_strtoul(argv[2], NULL, 16);
            printf("FNandReadRawTestOnly is %d \r\n", page);
        case 2:
            ret = FNandReadPageRaw(&fnand_instance, page, page_buff, 0, 2048, NULL, 0, sizeof(page_oob_buff), 0);

            if (ret != FT_SUCCESS)
            {
                return -5 ;
            }

            printf("read raw data is ok \r\n");
            FtDumpHexWord((const u32 *)page_buff, 2048);

            break;
        default:
            break ;
    }

    return  0;
}

static int FNandReadOObTest(int argc, char *argv[])
{
    u32 page = 0 ;
    memset(page_oob_buff, 0xff, sizeof(page_oob_buff));
    FError ret;
    switch (argc)
    {
        case 3:
            page = simple_strtoul(argv[2], NULL, 16);
            printf("FNandReadOObTest is %d \r\n", page);
        case 2:
            ret = FNandReadPageOOb(&fnand_instance, page, page_oob_buff, 0, sizeof(page_oob_buff), 0);

            if (ret != FT_SUCCESS)
            {
                return -5;
            }

            printf("read oob data is ok \r\n");
            FtDumpHexWord((const u32 *)page_oob_buff, sizeof(page_oob_buff));

            break ;
        default:
            break ;
    }

    return  0;
}

static int FNandWriteHwEccTest(int argc, char *argv[])
{
    u32 page = 0 ;
    FError ret;

    memset(page_buff, 0xff, sizeof(page_buff));
    memset(page_oob_buff, 0xff, sizeof(page_oob_buff));
    memcpy(page_buff, PAGE_BUFF_STRING, strlen(PAGE_BUFF_STRING));
    memcpy(page_oob_buff, PAGE_BUFF_OOB_STRING, strlen(PAGE_BUFF_OOB_STRING));

    switch (argc)
    {
        case 3:
            page = simple_strtoul(argv[2], NULL, 16);
            printf("FNandWriteTest is %d \r\n", page);
        case 2:
            ret = FNandWritePage(&fnand_instance, page, page_buff, 0, strlen(PAGE_BUFF_STRING), page_oob_buff, 0, strlen(PAGE_BUFF_OOB_STRING), 0);

            if (ret != FT_SUCCESS)
            {
                return -4;
            }
            break;
        default:
            break ;
    }

    return  0;
}

static int FNandWriteHwEccTestOnly(int argc, char *argv[])
{
    u32 page = 0 ;
    FError ret;
    u32 i;

    memset(page_buff, 0xff, sizeof(page_buff));
    for (i = 0; i < sizeof(page_buff); i++)
    {
        page_buff[i] = i % 0xff;
    }
    memset(page_oob_buff, 0xff, sizeof(page_oob_buff));

    memcpy(page_oob_buff, PAGE_BUFF_OOB_STRING, strlen(PAGE_BUFF_OOB_STRING));

    switch (argc)
    {
        case 3:
            page = simple_strtoul(argv[2], NULL, 16);
            printf("FNandWriteTest is %d \r\n", page);
        case 2:
            ret = FNandWritePage(&fnand_instance, page, page_buff, 0, 2048, NULL, 0, strlen(PAGE_BUFF_OOB_STRING), 0);

            if (ret != FT_SUCCESS)
            {
                return -4;
            }
            break;
        default:
            break ;
    }

    return  0;
}


static FError FNandWriteOObTest(int argc, char *argv[])
{
    u32 page = 0 ;
    FError ret;

    memset(page_oob_buff, 0xff, sizeof(page_oob_buff));
    memcpy(page_oob_buff, PAGE_BUFF_OOB_STRING, strlen(PAGE_BUFF_OOB_STRING));

    switch (argc)
    {
        case 3:
            page = simple_strtoul(argv[2], NULL, 16);
            printf("FNandWriteTest is %d \r\n", page);
        case 2:
            ret = FNandWritePageOOb(&fnand_instance, page, page_oob_buff, 0, strlen(PAGE_BUFF_OOB_STRING), 0);
            if (ret != FT_SUCCESS)
            {
                return -4;
            }
            break;
        default:
            break ;
    }

    return  0;
}


static int FNandEraseTest(int argc, char *argv[])
{
    u32 block = 0 ;
    FError ret;
    switch (argc)
    {
        case 3:
            block = simple_strtoul(argv[2], NULL, 16);
            printf("erase block is %d \r\n", block);
        case 2:
            ret = FNandEraseBlock(&fnand_instance, block, 0);

            if (ret != FT_SUCCESS)
            {
                return -3 ;
            }

            break;
        default:
            break ;
    }

    return  0;
}

static int FNandEraseAllTest(int argc, char *argv[])
{
    u32 block = 0 ;
    FError ret;
    for (block = 0; block < fnand_instance.nand_geometry[0].blocks_per_lun - 0x10; block ++)
    {
        ret = FNandEraseBlock(&fnand_instance, block, 0);
        if (ret != FT_SUCCESS)
        {
            printf("erase block %d is error \r\n", block);
        }
    }

    return  0;
}

static int FNandBbmTest(int argc, char *argv[])
{
    u32 page = 0 ;
    FError ret;
    printf("start FNandBbmTest \r\n");
    FNandInitBbtDesc(&fnand_instance);
    printf("FNandInitBbtDesc is ok \r\n");
    ret = FNandScanBbt(&fnand_instance, 0);

    if (ret != FT_SUCCESS)
    {
        return -6;
    }

    return 0;
}


static int FNandTestCmdEntry(int argc, char *argv[])
{
    static int init_flg = 0 ;
    int ret = 0 ;
    if (argc < 2)
    {
        FNandUsage();
        return -1;
    }
    if (!strcmp(argv[1], "init"))
    {
        ret = FNandTestInitEntry(argc, argv);
        init_flg = 1;
    }
    else if (!strcmp(argv[1], "skip"))
    {
        ret = FNandSkipExample(argc, argv);
        init_flg = 1;
    }
    else if (init_flg  == 1)
    {
        if (!strcmp(argv[1], "erase"))
        {
            ret = FNandEraseTest(argc, argv);
        }
        else if (!strcmp(argv[1], "r_oob"))
        {
            ret = FNandReadOObTest(argc, argv);
        }
        else if (!strcmp(argv[1], "w_oob"))
        {
            ret = FNandWriteOObTest(argc, argv);
        }
        else if (!strcmp(argv[1], "r_hw_ecc"))
        {
            ret = FNandReadHwEccTest(argc, argv);
        }
        else if (!strcmp(argv[1], "r_o_hw_ecc"))
        {
            ret = FNandReadHwEccTestOnly(argc, argv);
        }
        else if (!strcmp(argv[1], "w_hw_ecc"))
        {
            ret = FNandWriteHwEccTest(argc, argv);
        }
        else if (!strcmp(argv[1], "w_o_hw_ecc"))
        {
            ret = FNandWriteHwEccTestOnly(argc, argv);
        }
        else if (!strcmp(argv[1], "r_raw"))
        {
            ret = FNandReadRawTestOnly(argc, argv);
        }
        else if (!strcmp(argv[1], "ecc_check"))
        {
            ret = FNandEccExample(argc, argv);
        }
        else if (!strcmp(argv[1], "bbm"))
        {
            ret = FNandBbmTest(argc, argv);
        }
        else if (!strcmp(argv[1], "erase_all"))
        {
            ret = FNandEraseAllTest(argc, argv);
        }
    }
    else
    {
        if (init_flg  == 0)
        {
            printf("please enter fnand init ,initialize nand controler");
        }
        FNandUsage();
        return -1;
    }


    return 0;
}



SHELL_EXPORT_EXIT_MSG(fnand) =
{
    {0, "success"},
    {-1, "init is error"},
    {-2, "scan is error"},
    {-3, "erase is error"},
    {-4, "write is error"},
    {-5, "read is error"},
    {-6, "Bbm is error"},

};

SHELL_EXPORT_CMD_MSG(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), fnand, FNandTestCmdEntry, test fnand driver);

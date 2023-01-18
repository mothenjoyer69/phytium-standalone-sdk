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
 * FilePath: nand_ecc_test.c
 * Date: 2022-07-01 11:41:35
 * LastEditTime: 2022-07-01 11:41:35
 * Description:  This file is for test ecc validation
 *
 * Modify History:
 *  Ver   Who  Date   Changes
 * ----- ------  -------- --------------------------------------
 * 1.0   huanghe  2022/06/20 first release
 */

#include "string.h"
#include "fnand.h"
#include "ftypes.h"
#include "finterrupt.h"
#include "fio.h"
#include "fpinctrl.h"
#include "nand_test.h"
#include "fcpu_info.h"
#include "fdebug.h"
#define FNAND_ECC_TESK_DEBUG_TAG "FNAND_ECC_TESK"
#define FNAND_ECC_TESK_ERROR(format, ...) FT_DEBUG_PRINT_E(FNAND_ECC_TESK_DEBUG_TAG, format, ##__VA_ARGS__)
#define FNAND_ECC_TESK_DEBUG_I(format, ...) FT_DEBUG_PRINT_I(FNAND_ECC_TESK_DEBUG_TAG, format, ##__VA_ARGS__)
#define FNAND_ECC_TESK_DEBUG_W(format, ...) FT_DEBUG_PRINT_W(FNAND_ECC_TESK_DEBUG_TAG, format, ##__VA_ARGS__)
#define FNAND_ECC_TESK_DEBUG_E(format, ...) FT_DEBUG_PRINT_E(FNAND_ECC_TESK_DEBUG_TAG, format, ##__VA_ARGS__)

#define FNAND_DEFAULT_CHIP_ADDRESS 0
#define FNAND_DEFAULT_TEST_BLOCK 0

static u8 test_page_buff[8 * 1024];
static u8 read_page_buff[8 * 1024];
static u8 test_page_oob_buff[64];


extern FNand  fnand_instance;


FError FNandEccExample(int argc, char *argv[])
{
    FError ret;
    u32 i;
    u32 cpu_id;
    u32 per_page_size = 512;
    u32 per_block_page_num = 64;
    printf("Nand Flash ecc example test\r\n");


    /* step1 initalize the nand controller */
    ret = FNandCfgInitialize(&fnand_instance, FNandLookupConfig(FNAND_INSTANCE0));
    if (ret != FT_SUCCESS)
    {
        FNAND_ECC_TESK_DEBUG_E("%s ,FNandCfgInitialize is error", __func__);
        return -1;
    }

    /* step2 interrupt init */
    GetCpuId(&cpu_id);
    InterruptSetTargetCpus(fnand_instance.config.irq_num, cpu_id);

    FNandSetIsrHandler(&fnand_instance, FnandIrqEventCallBack, NULL);
    FNandOperationWaitIrqRegister(&fnand_instance, FNandPageFinishEnd, NULL);

    InterruptSetPriority(fnand_instance.config.irq_num, 0);
    InterruptInstall(fnand_instance.config.irq_num, FNandIrqHandler, &fnand_instance, "fnand");
    InterruptUmask(fnand_instance.config.irq_num);

    /* step3 init nand flash */
    ret = FNandScan(&fnand_instance);
    if (ret != FT_SUCCESS)
    {
        FNAND_ECC_TESK_DEBUG_E("%s ,FNandScan is error %x", __func__, ret);
        return -2;
    }

    /* step4 start to erase block */
    ret = FNandEraseBlock(&fnand_instance, FNAND_DEFAULT_TEST_BLOCK, FNAND_DEFAULT_CHIP_ADDRESS);

    if (ret != FT_SUCCESS)
    {
        /* code */
        FNAND_ECC_TESK_DEBUG_E("FNandEraseBlock is error");
        return -2;
    }
    FNAND_ECC_TESK_DEBUG_I("Step4: start to erase block");
    /* step5 start to test*/

    per_page_size = fnand_instance.nand_geometry[FNAND_DEFAULT_CHIP_ADDRESS].bytes_per_page;
    per_block_page_num = fnand_instance.nand_geometry[FNAND_DEFAULT_CHIP_ADDRESS].pages_per_block;

    /* step5.1 write page 1 */
    for (i = 0; i < per_page_size; i++)
    {
        test_page_buff[i] = (i % 2) ? 0xff : 0;
    }

    ret = FNandWritePage(&fnand_instance, 0, test_page_buff, 0, per_page_size, NULL, 0, 0, FNAND_DEFAULT_CHIP_ADDRESS);
    if (ret != FT_SUCCESS)
    {
        /* code */
        FNAND_ECC_TESK_DEBUG_E("Step5.1: FNandWritePage is error");
        return -2;
    }
    FNAND_ECC_TESK_DEBUG_I("Step5.1: Page 1 was successfully written");
    /* step5.2 read page 1 */
    memset(read_page_buff, 0, per_page_size);
    ret = FNandReadPage(&fnand_instance, 0, read_page_buff, 0, per_page_size, NULL, 0, 0, FNAND_DEFAULT_CHIP_ADDRESS);
    if (ret != FT_SUCCESS)
    {
        /* code */
        FNAND_ECC_TESK_DEBUG_E("Step5.2: FNandReadPage is error");
        return -2;
    }


    for (i = 0; i < per_page_size; i++)
    {
        if (read_page_buff[i] != test_page_buff[i])
        {
            FNAND_ECC_TESK_DEBUG_E("%s ,Step5.2: FNandReadPage is error", __func__);

            FNAND_ECC_TESK_DEBUG_E("Error: write page page");
            FtDumpHexWord((const u32 *)test_page_buff, per_page_size);

            FNAND_ECC_TESK_DEBUG_E("Error: read page display");
            FtDumpHexWord((const u32 *)read_page_buff, per_page_size);

            return ERR_GENERAL;
        }
    }

    FNAND_ECC_TESK_DEBUG_I("Step5.2: Page 1 was successfully read");

    /* step5.3 change page some bit */
    test_page_buff[3] = 0xf0;
    test_page_buff[3 + 512] = 0x0f;
    test_page_buff[1024 + 1] = 0x0f;
    test_page_buff[1536 + 1] = 0xf0;


    /* step5.4 write page data to page  */
    FNandWritePageRaw(&fnand_instance, 0, test_page_buff, 0, per_page_size, NULL, 0, 0, FNAND_DEFAULT_CHIP_ADDRESS);
    if (ret != FT_SUCCESS)
    {
        /* code */
        FNAND_ECC_TESK_DEBUG_E("Step5.4: FNandWritePageRaw is error");
        return -2;
    }

    FNAND_ECC_TESK_DEBUG_I("Step5.4: write page data to page is ok");
    test_page_buff[3] = 0xff;
    test_page_buff[3 + 512] = 0xff;
    test_page_buff[1024 + 1] = 0xff;
    test_page_buff[1536 + 1] = 0xff;

    /*step5.5 read raw page 1*/

    memset(read_page_buff, 0, per_page_size);
    ret = FNandReadPageRaw(&fnand_instance, 0, read_page_buff, 0, per_page_size, NULL, 0, 0, FNAND_DEFAULT_CHIP_ADDRESS);
    if (ret != FT_SUCCESS)
    {
        /* code */
        FNAND_ECC_TESK_DEBUG_E("Step5.5: FNandReadPage is error");
        return -2;
    }
    FNAND_ECC_TESK_DEBUG_I("Step5.5: read raw page 1 ok");
    FNAND_ECC_TESK_DEBUG_W("Read raw page display");


    /* step5.6 read page 1 */
    memset(read_page_buff, 0, per_page_size);
    ret = FNandReadPage(&fnand_instance, 0, read_page_buff, 0, per_page_size, NULL, 0, 0, FNAND_DEFAULT_CHIP_ADDRESS);
    if (ret != FT_SUCCESS)
    {
        /* code */
        FNAND_ECC_TESK_DEBUG_E("Step5.6: FNandReadPage is error");
        return -2;
    }
    FNAND_ECC_TESK_DEBUG_I("Step5.6: Page 1 was successfully read");

    for (i = 0; i < per_page_size; i++)
    {
        if (read_page_buff[i] != test_page_buff[i])
        {
            FNAND_ECC_TESK_DEBUG_E("%s ,step5.6: FNandReadPage is error", __func__);

            FNAND_ECC_TESK_DEBUG_E("Error: write page page");
            FtDumpHexWord((const u32 *)test_page_buff, per_page_size);

            FNAND_ECC_TESK_DEBUG_E("Error: read page display");
            FtDumpHexWord((const u32 *)read_page_buff, per_page_size);

            return ERR_GENERAL;
        }
    }

    FNAND_ECC_TESK_DEBUG_I("Ecc test is correct");

    return FT_SUCCESS;
}



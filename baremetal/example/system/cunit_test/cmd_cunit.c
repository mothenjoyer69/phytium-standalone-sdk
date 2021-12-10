/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-11-03 11:12:53
 * @LastEditTime: 2021-11-08 16:28:20
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#include <string.h>
#include <stdio.h>
#include <assert.h>
#include "strto.h"
#include "ft_types.h"
#include "ft_debug.h"
#include "fcunit_example.h"
#include "fcunit_fatfs.h"
#include "../src/shell.h"
#include "frtc_cunit.h"
#include "CUnit.h"
#include "Console.h"
#include "Basic.h"
#include "TestDB.h"
#include "Automated.h"

extern void list_tests(CU_pSuite pSuite);
extern CU_ErrorCode select_suite(CU_pTestRegistry pRegistry, CU_pSuite *ppSuite);

static void FCunitCmdUsage(void)
{
	printf("usage:\r\n");
	printf("    cu probe\r\n");
    printf("        -- init cunit\r\n");
    printf("    cu runtest\r\n");
    printf("        -- add cunit test demo suite \r\n");
    printf("    cu uy filename\r\n");
    printf("        --upload ymodem transmit file\r\n");
    printf("    cu ls\r\n");
    printf("        -- ls fatfs file list\r\n");
    printf("    cu rtc\r\n");
    printf("        -- add cunit rtc demo suite\r\n");
    printf("    cu xml\r\n");
    printf("        -- run cunit and generate xml file\r\n");
    printf("    cu lssuite\r\n");
    printf("        -- ls cunit suite list\r\n");
}

static int FCunitCmdEntry(int argc, char *argv[])
{
    int ret = 0;
    CU_pSuite pSuite = NULL;

    if (argc < 2)
	{
		FCunitCmdUsage();
        return -1;
	} 

    if (!strcmp(argv[1], "probe"))
    {
        if(0 != FCunitInit())
        {
            printf("FCunitInit failed\r\n");
            return 1;
        }       
    }
    else if (!strcmp(argv[1], "runtest"))
    {
        /*调用测试模块完成测试用例*/   
        if (0 != AddTestMainModule())  
        {  
            CU_cleanup_registry();  
            printf("AddTestMainModule failed\r\n");
            return 1;
        }
    }
    else if (!strcmp(argv[1], "uy"))
    {
        if (argc < 3)
        {
            FCunitCmdUsage();
            return -2;            
        }
        const char *file_name = (const char *)(argv[2]);
        printf("ymodem file = %s\r\n", file_name);

        FCunitYmodemTransmit(file_name);
    }
    else if (!strcmp(argv[1], "ls"))
    {
        FCunitFatfsScanFile("0:/"); 
    }
    else if (!strcmp(argv[1], "rtc"))
    {
        /*调用RTC测试模块完成测试用例*/   
        if (0 != FRtcCunitRegisterFun())  
        {  
            CU_cleanup_registry();  
            printf("FRtcCunitRegisterFun failed\r\n");
            return 1;  
        }
    }
    else if (!strcmp(argv[1], "xml"))
    {
        FCunitGenerateXml();
    }
    else if (!strcmp(argv[1], "lssuite"))
    {
        select_suite(NULL, &pSuite);
    }
    else
    {
        /* others */

    }

    return ret;
}
SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), cu, FCunitCmdEntry, test cunit fatfs ymodem);
/*
 * Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-07-09 08:08:39
 * @LastEditTime: 2021-10-15 18:29:13
 * @Description:  This files is for phytium baremetal hello world
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <assert.h>
#include "CUnit.h"
#include "Console.h"
#include "Basic.h"
#include "TestDB.h"
#include "Automated.h"

#include "fcunit_fatfs.h"
#include "fcunit_example.h"
#include "ymodem.h"


/*计算两个数之和*/   
int CalNum(int a, int b)  
{  
    int c;  
  
    c = a + b;  
  
    return c;  
}  

int InitSuite(void)  
{  
    return 0;  
}   
  
int EndSuite(void)  
{  
    return 0;  
}  
  
int TestIsEqual(int a, int b, int real)  
{  
    int result;  
  
    result = CalNum(a, b);  
    if(result == real)  
    {  
        return 1;  
    }  
    return 0;  
}  
  
int TestIsNotEqual(int a, int b, int real)  
{  
    int result;  
  
    result = CalNum(a, b); 
    if(result != real)  
    {  
        return 1;  
    }  
    return 0;  
}  
  
void Test1(void)  
{  
    CU_ASSERT(TestIsEqual(3, 4, 7));  
}  
  
void Test2(void)  
{  
    CU_ASSERT(TestIsEqual(4, 5, 10));  
}  

void Test3(void)  
{  
    CU_ASSERT(TestIsEqual(3, 1, 4));  
}  
  
void Test4(void)  
{  
    CU_ASSERT(TestIsEqual(1, 2, 5));  
} 
  
/*0 表示成功，1表示失败*/  
int AddTestMainModule(void)  
{  
    CU_pSuite pSuite = NULL;  
  
    /*************** 
    * 1. CU_add_suite 增加一个Suite  
    * 2. Suite名字 : testSuite 
    * 3. InitSuite EndSuite：分别是测试单元初始和释放函数，如不需要则NULL传递 
    ****************/  
    pSuite = CU_add_suite("testSuite", InitSuite, EndSuite);    
  
    /*检测注册Suite情况*/   
    if(NULL == pSuite)  
    {  
        return 1;   
    }  
      
    /*************** 
    * 1. 注册当前Suite下的测试用例　 
    * 2. pSuite：用例指针 
    * 3. "Test1"： 测试单元名称  
    * 4. Test1：测试函数 
    ***************/  
    if( NULL == CU_add_test(pSuite, "Test1", Test1) ||  
        NULL == CU_add_test(pSuite, "Test2", Test2) || 
        NULL == CU_add_test(pSuite, "Test3", Test3) ||  
        NULL == CU_add_test(pSuite, "Test4", Test4))
    {  
        return 1;  
    }  
  
    return 0;  
}  

int FCunitGenerateXml(void) 
{
    
    FCunitFatfsSetup("0:/");

    /***使用自动产生XML文件的模式********/ 
    CU_set_output_filename("f"); 
    CU_list_tests_to_file(); 
    CU_automated_run_tests();

    /*调用完毕清除注册信息*/    
    CU_cleanup_registry();  
      
    return 0; 
}

int FCunitInit(void)
{
    if(CU_initialize_registry())
    {
        printf(" Initialization of Test Registry failed. \n");
        return 1;
    }

    /*CU_get_registry 返回注册到用例指针 */   
    assert(NULL != CU_get_registry());  
      
    /*检测是否在执行*/    
    assert(!CU_is_test_running());

    return 0;
}



int FCunitYmodemTransmit(const char *file_name)
{
    int ret = 0;
    int size = 0; 
    u8 data_buf[FCUNIT_FATFS_FILE_SIZE];

    ret = FCunitFatfsReadFile(file_name, sizeof(data_buf), data_buf);
    if(ret != 0)
    {
        FCUNIT_ERROR("FCunitFatfsReadFile fail");
        return ret;
    }

    size = FCunitFatfsReadFileSize(file_name);
    if(size < 0)
    {
        FCUNIT_ERROR("FCunitFatfsReadFileSize fail");
        return -1;
    }
    
    ret = YmodemTransmit(data_buf, file_name, size);
    if(ret != 0)
    {
        FCUNIT_ERROR("YmodemTransmit fail");
        return ret;
    }
    
    return ret;
}

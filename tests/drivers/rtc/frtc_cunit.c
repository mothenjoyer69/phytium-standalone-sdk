/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc.
 *
 * SPDX-License-Identifier: Apache-2.0.
 *
 * @Date: 2021-11-05 09:53:07
 * @LastEditTime: 2021-11-05 20:01:45
 * @Description:  This files is for rtc register function
 *
 * @Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

/***************************** Include Files *********************************/
#include "frtc.h"
#include "frtc_cunit.h"
#include "CUnit.h"
#include "Console.h"
#include "Basic.h"
#include "TestDB.h"
#include "Automated.h"

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/
static FRtcCtrl rtc_ctrl;

static int FRtcInitSuite(void)
{
    FRtcCtrl *pctrl = &rtc_ctrl;
    FError err = FRtcCfgInitialize(pctrl, FRtcLookupConfig());
    if (FRTC_SUCCESS != err)
    {
        printf("init rtc ctrl failed 0x%x\r\n", err);
        return 1;
    } 
    return 0;  
}
  
static int FRtcEndSuite(void)
{
    FRtcCtrl *pctrl = &rtc_ctrl;
    FRtcCfgDeInitialize(pctrl);
    return 0;  
}

static FError FRtcTestSetDateTimeIsValid(FRtcCtrl *pctrl, FRtcDateTime *date_time, FError real)  
{  
    FError result;  
    result = FRtcSetDateTime(pctrl, date_time);
    if(result == real)  
    {  
        return 1;  
    }  
    return 0;  
}

static void FRtcTestSetDateTime1(void)
{
    FRtcDateTime date_time =  {2021, 11, 22, 15, 10, 5};
    CU_ASSERT(FRtcTestSetDateTimeIsValid(&rtc_ctrl, &date_time, FRTC_SUCCESS)); 
}

static void FRtcTestSetDateTime2(void)
{
    FRtcDateTime date_time =  {2021, 11, 32, 15, 10, 5};
    CU_ASSERT(FRtcTestSetDateTimeIsValid(&rtc_ctrl, &date_time, FRTC_SUCCESS)); 
}  

FError FRtcCunitRegisterFun(void)
{
    CU_pSuite pSuite = NULL;  
  
    /*************** 
    * 1. CU_add_suite 增加一个Suite  
    * 2. Suite名字 : testSuite 
    * 3. InitSuite EndSuite：分别是测试单元初始和释放函数，如不需要则NULL传递 
    ****************/  
    pSuite = CU_add_suite("RtcTestSuite", FRtcInitSuite, FRtcEndSuite);    
  
    /*检测注册Suite情况*/   
    if(NULL == pSuite)  
    {  
        return ERR_GENERAL; 
    }  
      
    /*************** 
    * 1. 注册当前Suite下的测试用例　 
    * 2. pSuite：用例指针 
    * 3. "Test1"： 测试单元名称  
    * 4. Test1：测试函数 
    ***************/  
    if( NULL == CU_add_test(pSuite, "FRtcTestSetDateTime1", FRtcTestSetDateTime1) ||  
        NULL == CU_add_test(pSuite, "FRtcTestSetDateTime2", FRtcTestSetDateTime2)  
        )
    {  
        return ERR_GENERAL;  
    }

    return FT_SUCCESS;
}
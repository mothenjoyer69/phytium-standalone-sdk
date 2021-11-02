/*
 * @Author: your name
 * @Date: 2021-10-14 16:41:58
 * @LastEditTime: 2021-10-15 16:13:56
 * @LastEditors: Please set LastEditors
 * @Description: In User Settings Edit
 * @FilePath: \phytium-standalone-sdk\baremetal\example\sdk_test\main.c
 */

#include <stdio.h>

extern void TestFloatInIsrInit(void) ;
extern void TestLibRandInit(void) ;

void main(void)
{
    printf("sdk test is start \r\n") ;
    TestFloatInIsrInit() ;
    TestLibRandInit() ;
}

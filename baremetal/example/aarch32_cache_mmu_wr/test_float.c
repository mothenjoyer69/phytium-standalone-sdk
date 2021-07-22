/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-07-08 18:16:44
 * @LastEditTime: 2021-07-16 17:08:30
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#include <stdio.h>

void FloatTest()
{
    printf("Testing float \r\n");
    float a = 1.0;
    float b = 2.45;
    float c = 19.8234;

    printf("a: %f, b: %f, c: %f\r\n", a, b, c);
    float res = 0.0 / 0.0; //cause div 0 exception
    printf("res: %f \r\n", res);
}
/*
 * Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-07-09 08:08:39
 * @LastEditTime: 2021-10-15 15:22:22
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#include "parameters.h"
#include "interrupt.h"
#include "ft_types.h"
#include "ft_assert.h"
#include "math.h"
#include <stdio.h>
#include "generic_timer.h"
#include "aarch32.h"

static u32 isr_over_flg = 0 ;

#define UNITY_NAN_CHECK isnan(expected) && isnan(actual)

#define UNITY_FLOAT_OR_DOUBLE_WITHIN(delta, expected, actual, diff)                           \
    if (isinf(expected) && isinf(actual) && (((expected) < 0) == ((actual) < 0))) return 1;   \
    if (UNITY_NAN_CHECK) return 1;                                                            \
    (diff) = (actual) - (expected);                                                           \
    if ((diff) < 0) (diff) = -(diff);                                                         \
    if ((delta) < 0) (delta) = -(delta);                                                      \
    return !(isnan(diff) || isinf(diff) || ((diff) > (delta)))


static int UnityFloatsWithin(float delta, float expected, float actual)
{
    float diff;
    UNITY_FLOAT_OR_DOUBLE_WITHIN(delta, expected, actual, diff);
}

static void TestFloatInIsr(s32 vector, void *param)
{   
    float *expected_p ;
    expected_p = (float *)param ;
    for (int i = 0; i < 16; i++)
    {
        *expected_p = *expected_p*2.0f*cosf(0.0f) ;
    }
    isr_over_flg = 1;
    GenericTimerInterruptDisable() ;
}

void TestFloatInIsrInit(void)
{
    float expected = 1.0f;
    float fp_math_operation_result = 0.0f;
    u32 cntFrq;

    /* disable timer and get system frequency */
    GenericTimerStop();
    cntFrq = GenericTimerFrequecy();

    /* set tick rate */
    GenericTimerCompare(cntFrq / 1);
    GenericTimerInterruptEnable();

    InterruptSetPriority(GENERIC_TIMER_NS_IRQ_NUM, 0);
    InterruptInstall(GENERIC_TIMER_NS_IRQ_NUM, (IrqHandler)TestFloatInIsr, &expected, "timer_isr");
    InterruptUmask(GENERIC_TIMER_NS_IRQ_NUM);
    
    fp_math_operation_result = cosf(0.0f) ;
    GenericTimerStart();
    while(isr_over_flg == 0)
    {
    }
    printf("FP math isr result: %f \r\n", expected) ;
    FT_ASSERTVOID(UnityFloatsWithin(0.1f,expected,(fp_math_operation_result * 65536.0f)) );

}

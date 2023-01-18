/*
 * Copyright : (C) 2022 Phytium Information Technology, Inc.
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
 * FilePath: gic_value_test.c
 * Date: 2022-04-08 13:31:07
 * LastEditTime: 2022-04-10 13:31:08
 * Description:  This file is for setting gic priority range.
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   huanghe  2022/4/10   init commit
 */

#include "finterrupt.h"
#include "fdebug.h"
#include "fparameters.h"

#define FGIC_VALUE_TEST_DEBUG_TAG "FGIC_VALUE_TEST"

#define FGIC_VALUE_TEST_DEBUG_I(format, ...) FT_DEBUG_PRINT_I(FGIC_VALUE_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGIC_VALUE_TEST_DEBUG_W(format, ...) FT_DEBUG_PRINT_W(FGIC_VALUE_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGIC_VALUE_TEST_DEBUG_E(format, ...) FT_DEBUG_PRINT_E(FGIC_VALUE_TEST_DEBUG_TAG, format, ##__VA_ARGS__)

#define FGIC_MAX_PRIORITY_MASK IRQ_PRIORITY_MASK_15
#define FGIC_MAX_BINARY_POINT 0x8

#define FGIC_TEST_PRIORITY_VECT 38

void FGicPriorityMaskRange(void)
{
    int i;
    unsigned int value;
    unsigned int old_value = FGIC_MAX_PRIORITY_MASK;
    for (i = 0; i <= FGIC_MAX_PRIORITY_MASK; i++)
    {
        InterruptSetPriorityMask(i);
        value = InterruptGetPriorityMask();

        if (value != old_value)
        {
            old_value = value;
            FGIC_VALUE_TEST_DEBUG_I("Support priority mask is 0x%x", value);
        }
    }
}


void FGicPriorityGroupRange(void)
{
    int i;
    unsigned int value;
    unsigned int old_value = FGIC_MAX_BINARY_POINT;

    for (i = 0; i < FGIC_MAX_BINARY_POINT; i++)
    {
        InterruptSetPriorityGroupBits(i);
        value = InterruptGetPriorityGroupBits();
        if (value != old_value)
        {
            old_value = value;
            FGIC_VALUE_TEST_DEBUG_I("Support group point is 0x%x", value);
        }
    }
}


void FGicPriorityRange(void)
{
    int i;
    unsigned int value;
    unsigned int old_value = FGIC_MAX_PRIORITY_MASK;

    for (i = 0; i < FGIC_MAX_PRIORITY_MASK; i++)
    {
        InterruptSetPriority(FGIC_TEST_PRIORITY_VECT, i);
        value = InterruptGetPriority(FGIC_TEST_PRIORITY_VECT);
        if (value != old_value)
        {
            old_value = value;
            FGIC_VALUE_TEST_DEBUG_I("Set priority is 0x%x", (i << IRQ_PRIORITY_OFFSET) & 0xff);
            FGIC_VALUE_TEST_DEBUG_I("Support priority is 0x%x", value);
        }
    }
}




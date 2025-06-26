/*
 * Copyright (C) 2022, Phytium Technology Co., Ltd.   All Rights Reserved.
 *
 * Licensed under the BSD 3-Clause License (the "License"); you may not use
 * this file except in compliance with the License. You may obtain a copy of
 * the License at
 *
 *     https://opensource.org/licenses/BSD-3-Clause
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 *
 * FilePath: pwm_common.h
 * Date: 2022-02-25 14:53:42
 * LastEditTime: 2022-02-28 17:46:03
 * Description:  This file is for pwm common definition
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhangyan   2023/3/14   first release
 * 1.1   wangxiaodong   2024/7/1   modify PWM_TEST_ID
 */
#ifndef  PWM_COMMON_H
#define  PWM_COMMON_H

#include "fdebug.h"
#include "ferror_code.h"

#ifdef __cplusplus
extern "C"
{
#endif

#define FPWM_DEBUG_TAG "PWM_TEST"
#define FPWM_ERROR(format, ...)     FT_DEBUG_PRINT_E(FPWM_DEBUG_TAG, format, ##__VA_ARGS__)
#define FPWM_WARN(format, ...)     FT_DEBUG_PRINT_W(FPWM_DEBUG_TAG, format, ##__VA_ARGS__)
#define FPWM_INFO(format, ...)      FT_DEBUG_PRINT_I(FPWM_DEBUG_TAG, format, ##__VA_ARGS__)
#define FPWM_DEBUG(format, ...)     FT_DEBUG_PRINT_D(FPWM_DEBUG_TAG, format, ##__VA_ARGS__)

/* pwm pulse change times */
#define PWM_PULSE_CHANGE_TIME   5

/* pwm pulse amplitude of periodic variation */
#define PWM_PULSE_CHANGE    1000

#ifdef  CONFIG_PHYTIUMPI_FIREFLY_BOARD
#define PWM_TEST_ID FPWM1_ID
#define PWM_TEST_CHANNEL FPWM_CHANNEL_0
#elif defined (CONFIG_PD2308_DEMO_BOARD)  || defined(CONFIG_PD2408_TEST_A_BOARD) || defined(CONFIG_PD2408_TEST_B_BOARD)
#define PWM_TEST_ID FPWM0_ID
#define PWM_TEST_CHANNEL FPWM_CHANNEL_0
#else
#endif

#ifdef __cplusplus
}
#endif

#endif
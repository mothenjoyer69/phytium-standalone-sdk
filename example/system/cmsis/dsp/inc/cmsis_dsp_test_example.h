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
 * FilePath: cmsis_dsp_test_example.h
 * Date: 2022-03-01 16:58:44
 * LastEditTime: 2022-03-05 12:46:07
 * Description:  This file is for cmsis test example functions definition.
 * Modify History:
 *  Ver      Who        Date         Changes
 * -----   -------    --------     --------------------------------------
 *  1.0    zhangyan  2024/10/11   first commit
 */

#ifndef  CMSIS_DSP_TEST_EXAMPLE
#define  CMSIS_DSP_TEST_EXAMPLE
#include <math.h>
#include <stdio.h>
#include "fdebug.h"

#ifdef __cplusplus
extern "C"
{
#endif

#define FCMSIS_DSP_DEBUG_TAG "FCMSIS_DSP_TEST"
#define FCMSIS_DSP_ERROR(format, ...)    FT_DEBUG_PRINT_E(FCMSIS_DSP_DEBUG_TAG, format, ##__VA_ARGS__)
#define FCMSIS_DSP_WARN(format, ...)     FT_DEBUG_PRINT_W(FCMSIS_DSP_DEBUG_TAG, format, ##__VA_ARGS__)
#define FCMSIS_DSP_INFO(format, ...)     FT_DEBUG_PRINT_I(FCMSIS_DSP_DEBUG_TAG, format, ##__VA_ARGS__)
#define FCMSIS_DSP_DEBUG(format, ...)    FT_DEBUG_PRINT_D(FCMSIS_DSP_DEBUG_TAG, format, ##__VA_ARGS__)

FError FCmsisDspExample();
int32_t ArmBayesExample(void);
int32_t ArmClassMarksExample();
int32_t ArmConvolutionExample(void);
int32_t ArmDotproductExample(void);
int32_t ArmFftBinExample(void);
int32_t ArmFirExample(void);
int32_t ArmGraphicEqualizerQ31Example(void);
int32_t ArmLinearInterpF32Example(void);
int32_t ArmMatrixF32Example(void);
int32_t ArmSignalConvergeF32Example(void);
int32_t ArmSinCosF32Example(void);
int32_t ArmSvmF32Example(void);
int32_t ArmVarianceF32Example(void);

#ifdef __cplusplus
}
#endif

#endif

/*
 * Copyright : (C) 2023 Phytium Information Technology, Inc.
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

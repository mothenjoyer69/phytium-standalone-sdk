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
 * FilePath: cmsis_dsp_test_example.c
 * Date: 2022-06-23 17:14:36
 * LastEditTime: 2022-06-23 17:14:36
 * Description:  This file is an example function implementation for the cmsis test
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0  zhangyan    2024/10/11     first commit
 */

#include <string.h>
#include <stdio.h>
#include "ftypes.h"
#include "fdebug.h"
#include "cmsis_dsp_test_example.h"

FError FCmsisDspExample()
{
    FError ret = FT_SUCCESS;

    ret = ArmBayesExample();
    if (ret != FT_SUCCESS)
    {
        FCMSIS_DSP_ERROR("ArmBayesExample test failed");
        goto err;
    }
    
    ret = ArmClassMarksExample();
    if (ret != FT_SUCCESS)
    {
        FCMSIS_DSP_ERROR("ArmClassMarksExample test failed");
        goto err;
    }
    
    ret = ArmConvolutionExample();
    if (ret != FT_SUCCESS)
    {
        FCMSIS_DSP_ERROR("ArmConvolutionExample test failed");
        goto err;
    }
    
    ret = ArmDotproductExample();
    if (ret != FT_SUCCESS)
    {
        FCMSIS_DSP_ERROR("ArmDotproductExample test failed");
        goto err;
    }
    
    ret = ArmFftBinExample();
    if (ret != FT_SUCCESS)
    {
        FCMSIS_DSP_ERROR("ArmFftBinExample test failed");
        goto err;
    }
    
    ret = ArmFirExample();
    if (ret != FT_SUCCESS)
    {
        FCMSIS_DSP_ERROR("ArmFirExample test failed");
        goto err;
    }
    
    ret = ArmGraphicEqualizerQ31Example();
    if (ret != FT_SUCCESS)
    {
        FCMSIS_DSP_ERROR("ArmGraphicEqualizerQ31Example test failed");
        goto err;
    }
    
    ret = ArmLinearInterpF32Example();
    if (ret != FT_SUCCESS)
    {
        FCMSIS_DSP_ERROR("ArmLinearInterpF32Example test failed");
        goto err;
    }
    
    ret = ArmMatrixF32Example();
    if (ret != FT_SUCCESS)
    {
        FCMSIS_DSP_ERROR("ArmMatrixF32Example test failed");
        goto err;
    }
    
    ret = ArmSignalConvergeF32Example();
    if (ret != FT_SUCCESS)
    {
        FCMSIS_DSP_ERROR("ArmSignalConvergeF32Example test failed");
        goto err;
    }
    
    ret = ArmSinCosF32Example();
    if (ret != FT_SUCCESS)
    {
        FCMSIS_DSP_ERROR("ArmSinCosF32Example test failed");
        goto err;
    }
    
    ret = ArmSvmF32Example();
    if (ret != FT_SUCCESS)
    {
        FCMSIS_DSP_ERROR("ArmSvmF32Example test failed");
        goto err;
    }
    
    ret = ArmVarianceF32Example();
    if (ret != FT_SUCCESS)
    {
        FCMSIS_DSP_ERROR("ArmVarianceF32Example test failed");
        goto err;
    }
    

err:
    if (0 == ret)
    {
        printf("%s@%d: CMSIS test example [success].\r\n", __func__, __LINE__);
    }
    else
    {
        printf("%s@%d: CMSIS test example [failure].\r\n", __func__, __LINE__);
    }

    return 0;
}
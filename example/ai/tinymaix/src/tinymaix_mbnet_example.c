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
 * FilePath: tinymaix_mbnet_example.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:46:03
 * Description:  This file is for TinyMaix mbnet example function implmentation
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0  zhangyan    2024/03/10     init
 */

#include "stdio.h"
#include "ftypes.h"
#include "sdkconfig.h"
#include "tm_port.h"
#include "tinymaix.h"

#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#define IMG_L 128

#if IMG_L==128
    #if TM_MDL_TYPE==TM_MDL_FP32
        #include "mbnet128_0.25_f.h"
    #else
        #error "wrong mdl type!"
    #endif
#elif IMG_L==96
    #if TM_MDL_TYPE==TM_MDL_FP32
        #include "mbnet96_0.25_f.h"
    #elif TM_MDL_TYPE==TM_MDL_INT8
        #include "mbnet96_0.25_q.h"
    #else
        #error "wrong mdl type!"
    #endif
#else
    #error "err pic size"
#endif


#include "mbnet_test_pic.h"
#include "tinymaix_mbnet_example.h"

static tm_err_t layer_cb(tm_mdl_t *mdl, tml_head_t *lh)
{
    //dump middle result
    int h = lh->out_dims[1];
    int w = lh->out_dims[2];
    int ch = lh->out_dims[3];
    mtype_t *output = TML_GET_OUTPUT(mdl, lh);
    TM_DBG("Layer %d callback ========\n", mdl->layer_i);
    for (int y = 0; y < h; y++)
    {
        TM_DBG("[");
        for (int x = 0; x < w; x++)
        {
            TM_DBG("[");
            for (int c = 0; c < ch; c++)
            {
#if TM_MDL_TYPE == TM_MDL_FP32
                TM_DBG("%.3f,", output[(y * w + x)*ch + c]);
#else
                TM_DBG("%.4f,", TML_DEQUANT(lh, output[(y * w + x)*ch + c]));
#endif
            }
            TM_DBG("],");
        }
        TM_DBG("],\n");
    }
    TM_DBG("\n");

    return TM_OK;
}

static void parse_output(tm_mat_t *outs)
{
    tm_mat_t out = outs[0];
    float *data  = out.dataf;
    float maxp = 0.0f;
    int maxi = -1;
    for (int i = 0; i < 1000; i++)
    {
        if (data[i] > maxp)
        {
            maxi = i;
            maxp = data[i];
        }
    }
    printf("### Predict output is: Class %d (%s), Prob %.3f\n", maxi, labels[maxi], maxp);

    return;
}

int FTinyMaixMbnetExample()
{
    TM_DBGT_INIT();
    TM_PRINTF("mbnet demo\n");
    tm_mdl_t mdl;
    tm_err_t res;
    tm_stat((tm_mdlbin_t *)mbnet_mdl_data);

    for (u32 i = 0; i < 3; i++)
    {
        tm_mat_t in_uint8 = {3, IMG_L, IMG_L, 3, {(mtype_t *)mbnet_pic[i]}};
        tm_mat_t in = {3, IMG_L, IMG_L, 3, {NULL}};
        tm_mat_t outs[1];
        res = tm_load(&mdl, mbnet_mdl_data, NULL, layer_cb, &in);
        if (res != TM_OK)
        {
            TM_PRINTF("tm model load err %d\n", res);
            return -1;
        }

#if (TM_MDL_TYPE == TM_MDL_INT8)||(TM_MDL_TYPE == TM_MDL_INT16)
        res = tm_preprocess(&mdl, TMPP_UINT2INT, &in_uint8, &in);
#else
        res = tm_preprocess(&mdl, TMPP_UINT2FP01, &in_uint8, &in);
#endif

        TM_DBGT_START();
        res = tm_run(&mdl, &in, outs);
        TM_DBGT("tm_run");
        if (res == TM_OK)
        {
            parse_output(outs);
        }
        else
        {
            printf("tm run error: %d\n", res);
        }
        tm_unload(&mdl);
    }


    if (res == TM_OK)
    {
        printf("%s@%d: TinyMaix mbnet example [success].\r\n", __func__, __LINE__);
    }
    else
    {
        printf("%s@%d: TinyMaix mbnet example [failure], ret = %d \r\n", __func__, __LINE__, res);
    }

    return res;
}
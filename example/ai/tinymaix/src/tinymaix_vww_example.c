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
 * FilePath: tinymaix_vww_example.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:46:03
 * Description:  This file is for TinyMaix vww example function implmentation
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0  zhangyan    2024/03/10     init
 */

/***************************** Include Files *********************************/
#include <stdio.h>
#include <string.h>
#include "sdkconfig.h"
#include "ftypes.h"
#include "tm_port.h"
#include "tinymaix.h"

#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#if TM_MDL_TYPE == TM_MDL_INT8
    #include "vww96_q.h"
#elif TM_MDL_TYPE == TM_MDL_FP32
    #include "vww96_f.h"
#else
    #error "fill your modl path here"
#endif

#include "tinymaix_vww_example.h"
#include "vww_test_pic.h"

#define IMG_L 96
#define IMG_CH 3
#define CLASS_NUM 2
/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/
char *labels[CLASS_NUM] = {"no-person", "person"};
/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/************************** Function *****************************************/

static tm_err_t layer_cb(tm_mdl_t *mdl, tml_head_t *lh)
{
    //dump middle result
    int h = lh->out_dims[1];
    int w = lh->out_dims[2];
    int ch = lh->out_dims[3];
    mtype_t *output = TML_GET_OUTPUT(mdl, lh);
    return TM_OK;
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
                TM_DBG("%.3f,", TML_DEQUANT(lh, output[(y * w + x)*ch + c]));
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
    for (int i = 0; i < CLASS_NUM; i++)
    {
        printf("%d: %.3f\n", i, data[i]);
        if (data[i] > maxp)
        {
            maxi = i;
            maxp = data[i];
        }
    }
    printf("### Predict output is: Class %d, %s, prob %.3f\n", maxi, labels[maxi], maxp);

    return;
}

int FTinyMaixVwwExample()
{
    TM_DBGT_INIT();
    printf("vww demo\n");
    tm_mdl_t mdl;
    tm_err_t res;
    tm_stat((tm_mdlbin_t *)vww_mdl_data);

    for (u32 i = 0; i < 2; i++)
    {
        tm_mat_t in_uint8 = {3, IMG_L, IMG_L, IMG_CH, {(mtype_t *)vww_pic[i]}};
        tm_mat_t outs[1];
        tm_mat_t in = {3, IMG_L, IMG_L, IMG_CH, {NULL}};
        res = tm_load(&mdl, vww_mdl_data, NULL, layer_cb, &in);
        if (res != TM_OK)
        {
            TM_PRINTF("tm model load err %d\n", res);
            return -1;
        }
#if (TM_MDL_TYPE == TM_MDL_INT8) || (TM_MDL_TYPE == TM_MDL_INT16)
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
        printf("%s@%d: TinyMaix vww example [success].\r\n", __func__, __LINE__);
    }
    else
    {
        printf("%s@%d: TinyMaix vww example [failure], ret = %d \r\n", __func__, __LINE__, res);
    }

    return res;
}
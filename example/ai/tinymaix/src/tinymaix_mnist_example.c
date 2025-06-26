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
 * FilePath: tinymaix_mnist_example.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:46:03
 * Description:  This file is for TinyMaix mnist example function implmentation
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0  zhangyan    2024/03/10     init
 */

/***************************** Include Files *********************************/
#include <stdio.h>
#include <string.h>

#include "ftypes.h"
#include "sdkconfig.h"
#include "tm_port.h"
#include "tinymaix.h"

#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#if TM_MDL_TYPE == TM_MDL_INT8
    #include "mnist_valid_q.h"
#elif TM_MDL_TYPE == TM_MDL_FP32
    #include "mnist_valid_f.h"
#endif

#include "tinymaix_mnist_example.h"
#include "mnist_test_pic.h"
/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/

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
    for (int i = 0; i < 10; i++)
    {
        TM_DBG("%d: %.3f\n", i, data[i]);
        if (data[i] > maxp)
        {
            maxi = i;
            maxp = data[i];
        }
    }
    printf("### Predict output is: Number %d, prob %.3f\n", maxi, maxp);

    return;
}

/* function of TinyMaix mnist example */
int FTinyMaixMnistExample()
{
    TM_DBGT_INIT();
    printf("mnist demo\n");
    tm_mdl_t mdl;
    tm_err_t res;

    /*打印TinyMaix模型的统计信息，包括模型的各种参数和层级信息
    layer：
    Conv2d：二维卷积层，使用卷积核(权值矩阵)来工作，提取特征或进行特征映射。
    GAP: 对每个特征图（feature map）进行平均池化，将每个特征图的所有元素求平均值，最终每个特征图转换成一个单独的数值
    FC: 每个输入节点都与每个输出节点相连。这种层会对输入进行加权。将之前层学习到的特征表示进行整合
    Softmax: 将FC层的输出转换成概率分布，即每个类别的预测概率

    outshape: 输出形状，二维卷积层中，输出形状表示为 (height, width, channels)
    inoft： 输入偏移量。这是模型当前层级输入数据在模型输入数据中的偏移量。当前层级的输入数据从模型输入数据中的哪个位置开始
    outoft: 输出偏移量。类似于输入偏移量，输出偏移量表示当前层级的输出数据在模型输出数据中的偏移量
    PARAM: 参数大小。这表示当前层级的参数大小
    OPS: 操作数。这表示当前层级的操作数量，通常以乘加操作（MACs）为单位给出。操作数表示了当前层级执行推理时所需的计算量

    */
    tm_stat((tm_mdlbin_t *)mnist_mdl_data);

    for (u32 j = 0; j < 10; j++)
    {
        for (int i = 0; i < 28 * 28; i++)
        {
            TM_DBG("%3d,", mnist_pic[j][i]);
            if (i % 28 == 27)
            {
                TM_DBG("\n");
            }
        }
        tm_mat_t in_uint8 = {3, 28, 28, 1, {(mtype_t *)mnist_pic[j]}};
        tm_mat_t in = {3, 28, 28, 1, {NULL}};
        tm_mat_t outs[1];
        /*加载模型，*/
        res = tm_load(&mdl, mnist_mdl_data, NULL, layer_cb, &in);
        if (res != TM_OK)
        {
            printf("tm model load err %d\n", res);
            return -1;
        }

#if (TM_MDL_TYPE == TM_MDL_INT8)
        res = tm_preprocess(&mdl, TMPP_UINT2INT, &in_uint8, &in);
#else
        /*将输入图片按照预设的精度值进行数据处理*/
        res = tm_preprocess(&mdl, TMPP_UINT2FP01, &in_uint8, &in);
#endif
        TM_DBGT_START();
        /*运行模型*/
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
        printf("%s@%d: TinyMaix mnist example [success].\r\n", __func__, __LINE__);
    }
    else
    {
        printf("%s@%d: TinyMaix mnist example [failure], ret = %d \r\n", __func__, __LINE__, res);
    }

    return res;
}
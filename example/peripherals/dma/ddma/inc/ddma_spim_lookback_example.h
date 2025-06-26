/*
 * Copyright (C) 2024, Phytium Technology Co., Ltd.   All Rights Reserved.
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
 * FilePath: ddma_spim_lookback_example.h
 * Date: 2024-01-25 14:53:41
 * LastEditTime: 2024-03-01 17:36:17
 * Description:  This file is for ddma spim example main functions.
 *
 * Modify History:
 *  Ver     Who          Date             Changes
 * -----   ------      --------    --------------------------------------
 *  1.0   liyilun   2024/1/25      first release
 */

#ifndef DDMA_SPIM_LOOKBACK_EXAMPLE_H
#define DDMA_SPIM_LOOKBACK_EXAMPLE_H
#ifdef __cplusplus
extern "C"
{
#endif


/* entry function for spi transfer under control of DDMA example */
int FDdmaSpimLookbackExample(void);

#ifdef __cplusplus
}
#endif

#endif /* DDMA_SPIM_LOOKBACK_EXAMPLE_H */

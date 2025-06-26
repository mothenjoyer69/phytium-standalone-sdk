/*
 * Copyright : (C) 2023 Phytium Information Technology, Inc.
 * All Rights Reserved.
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
 * FilePath: sdif_tf_cyclic_bench_example.h
 * Date: 2023-04-05 15:22:56
 * LastEditTime: 2023-04-07 13:49:25
 * Description:  This file is for tf cyclic bench.
 *
 * Modify History:
 *  Ver      Who        Date         Changes
 * -----    ------     --------    --------------------------------------
 *  1.0   zhugengyu   2024/12/23    first commit
 */

 #ifndef  SDIF_TF_CYCLIC_BENCH_EXAMPLE_H
 #define  SDIF_TF_CYCLIC_BENCH_EXAMPLE_H
 
 /***************************** Include Files *********************************/
 #include "ftypes.h"
 
 #ifdef __cplusplus
 extern "C"
 {
 #endif
 
 /************************** Constant Definitions *****************************/
 
 /**************************** Type Definitions *******************************/
 
 /************************** Variable Definitions *****************************/
 
 /***************** Macros (Inline Functions) Definitions *********************/
 
 /************************** Function Prototypes ******************************/
int FSdifSDHCTfCyclicBenchExample(u64 start_mb);
int FSdifUHSITfCyclicBenchExample(u64 start_mb);
 
 #ifdef __cplusplus
 }
 #endif
 
 #endif
 
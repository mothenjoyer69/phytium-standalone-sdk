/*
 * Copyright (C) 2023, Phytium Technology Co., Ltd.   All Rights Reserved.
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
 * FilePath: apu_running.h
 * Date: 2023-03-06 15:04:16
 * LastEditTime: 2023-03-06 15:04:16
 * Description:  This file is for define apu_running function
 * 
 * Modify History: 
 *  Ver   Who           Date         Changes
 * ----- ------         --------    --------------------------------------
 * 1.0  liushengming    2023/03/06  init
 */

#ifndef APU_RUNNING_H
#define APU_RUNNING_H

#ifdef __cplusplus
extern "C"
{
#endif

int shmem_demo() ;
int atomic_shmem_demo(u32 core_mask) ;
int ipi_shmem_demo(u32 core_mask) ;
int ipi_latency_demo(u32 core_mask) ;
int shmem_latency_demo(u32 core_mask) ;
int shmem_throughput_demo(u32 core_mask) ;
int ipi_waking_up_demo(u32 core_mask);

#ifdef __cplusplus
}
#endif

#endif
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
 * FilePath: example.h
 * Created Date: 2023-12-04 16:42:39
 * Last Modified: 2023-12-04 17:36:38
 * Description:  This file is for
 * 
 * Modify History:
 *  Ver      Who        Date               Changes
 * -----  ----------  --------  ---------------------------------
 */

#ifndef FUNWIND_EXAMPLE_H
#define FUNWIND_EXAMPLE_H


#ifdef __cplusplus
extern "C"
{
#endif

void FUnwindtestA(void) ;
void FUnwindUndefTest(void) ;
void FUnwindIrqTest(void) ;

#ifdef __cplusplus
}
#endif

#endif // !
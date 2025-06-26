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
 * FilePath: cpp_test_example.h
 * Date: 2022-02-25 14:53:42
 * LastEditTime: 2022-02-28 17:46:03
 * Description:  This file is for c++ example definition
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhugengyu  2023/6/2   first release
 */

#ifndef CPP_TEST_EXAMPLE_H
#define CPP_TEST_EXAMPLE_H

/* use C linkage to support use C++ method in C */
#ifdef __cplusplus
extern "C" {
#endif

#define RUN_CASE(func, label) \
        if (0 != (ret = func())) { \
            goto label; \
        }

/* C++ Features over C */
int FDefaultArgumentsExample(void);
int FSmartPointerExample(void);
int FFunctorsExample(void);
int FRttiExample(void);
int FNamespaceExample(void);
int FFunctionOverloadingExample(void);
int FOperatorOverloadingExample(void);
int FPassByReferenceExample(void);
int FAutoTypeExample(void);
int FNullptrExample(void);

/* C++ OOP */
int FAbstractionExample(void);
int FInheritanceExample(void);
int FPolymorphismExample(void);
int FDynamicBindingExample(void);
int FStaticObjectsExample(void);
int FFriendFunctionExample(void);
int FStaticMemberExample(void);

/* C++ STL */
int FStlVectorExample(void);
int FStlListExample(void);
int FStlDequeueExample(void);
int FStlQueueExample(void);
int FStlPriorityQueueExample(void);
int FStlStackExample(void);
int FStlSetExample(void);
int FStlMapExample(void);
int FStlHeapExample(void);
int FStlStringExample(void);
int FStlSortExample(void);

#ifdef __cplusplus
}
#endif

#endif
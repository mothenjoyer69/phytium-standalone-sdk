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
 * FilePath: main.c
 * Date: 2023-05-25 14:53:41
 * LastEditTime: 2023-05-27 17:36:39
 * Description:  This file is for the c++ test example functions
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhugengyu  2023/5/27  first release
 */

#include <iostream>
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

#ifdef CONFIG_USE_LETTER_SHELL
#include "shell_port.h"
#endif

#include "cpp_test_example.h"

using namespace std;

int main()
{
    int ret = 0;
#ifdef CONFIG_USE_LETTER_SHELL
    /* if shell command is enabled, register example entry as shell command */
    LSUserShellLoop();    
#else
    /* if shell command is not enabled, run example one by one */
    cout << "Hello baremetal C++" << endl;

    /* C++ basic features */
    RUN_CASE(FDefaultArgumentsExample, failed);
    RUN_CASE(FSmartPointerExample, failed);
    RUN_CASE(FFunctorsExample, failed);
    RUN_CASE(FRttiExample, failed);
    RUN_CASE(FNamespaceExample, failed);
    RUN_CASE(FFunctionOverloadingExample, failed);
    RUN_CASE(FOperatorOverloadingExample, failed);
    RUN_CASE(FPassByReferenceExample, failed);
    RUN_CASE(FAutoTypeExample, failed);
    RUN_CASE(FNullptrExample, failed);

    /* C++ OOP features */
    RUN_CASE(FAbstractionExample, failed);
    RUN_CASE(FInheritanceExample, failed);
    RUN_CASE(FPolymorphismExample, failed);
    RUN_CASE(FDynamicBindingExample, failed);
    RUN_CASE(FStaticObjectsExample, failed);
    RUN_CASE(FFriendFunctionExample, failed);
    RUN_CASE(FStaticMemberExample, failed);

    /* C++ STL features */
    RUN_CASE(FStlVectorExample, failed);
    RUN_CASE(FStlListExample, failed);
    RUN_CASE(FStlDequeueExample, failed);
    RUN_CASE(FStlQueueExample, failed);
    RUN_CASE(FStlPriorityQueueExample, failed);
    RUN_CASE(FStlStackExample, failed);
    RUN_CASE(FStlSetExample, failed);
    RUN_CASE(FStlMapExample, failed);
    RUN_CASE(FStlHeapExample, failed);
    RUN_CASE(FStlStringExample, failed);
    RUN_CASE(FStlSortExample, failed);

    cout << "C++ test [success]." << endl;
failed:
#endif

    return ret;
}
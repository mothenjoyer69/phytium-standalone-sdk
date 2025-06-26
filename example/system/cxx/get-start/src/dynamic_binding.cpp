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
 * FilePath: dynamic_binding.cpp
 * Date: 2022-02-25 14:53:42
 * LastEditTime: 2022-02-28 17:46:03
 * Description:  This file is for c++ feature test
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhugengyu  2023/6/2   first release
 */

/* C++ Program to Demonstrate the Concept of Dynamic binding
   with the help of virtual function */
#include <iostream>
using namespace std;
 
class GFG {
public:
    void call_Function() /* function that call print */
    {
        print();
    }
    void print() /* the display function */
    {
        cout << "Printing the Base class Content" << endl;
    }
};
class GFG2 : public GFG /* GFG2 inherit a publicly */
{
public:
    void print() /* GFG2's display */
    {
        cout << "Printing the Derived class Content"
             << endl;
    }
};

extern "C" int FDynamicBindingExample(void)
{
    GFG geeksforgeeks; /* Creating GFG's pbject */
    geeksforgeeks.call_Function(); /* Calling call_Function */ 
    GFG2 geeksforgeeks2; /*creating GFG2 object */ 
    geeksforgeeks2.call_Function(); /* calling call_Function */
                                    /* for GFG2 object */ 
    return 0;
}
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
 * FilePath: smart_pointer.cpp
 * Date: 2022-02-25 14:53:42
 * LastEditTime: 2022-02-28 17:46:03
 * Description:  This file is for c++ feature test
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhugengyu  2023/6/2   first release
 */

/* C++ program to demonstrate the working of Smart Pointer */
#include <iostream>
using namespace std;

class SmartPtr {
	int* ptr; /* Actual pointer */
public:
	/* Constructor: Refer https: www.geeksforgeeks.org/g-fact-93/ */
	/* for use of explicit keyword */
	explicit SmartPtr(int* p = NULL) 
    { 
        ptr = p; 
        cout << "allocate ptr " << ptr << endl;
    }

	/* Destructor */
	~SmartPtr() 
    { 
        delete (ptr); 
        cout << "free ptr " << ptr << endl;
    }

	/* Overloading dereferencing operator */
	int& operator*() { return *ptr; }
};

extern "C" int FSmartPointerExample(void)
{
	SmartPtr ptr(new int());
	*ptr = 20;
	cout << "smart ptr 0x" << &ptr << " = " << *ptr << endl;

	/* We don't need to call delete ptr: when the object */
	/* ptr goes out of scope, the destructor for it is automatically */
	/* called and destructor does delete ptr. */

	return 0;
}

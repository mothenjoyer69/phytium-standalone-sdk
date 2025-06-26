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
 * FilePath: polymorphism.cpp
 * Date: 2022-02-25 14:53:42
 * LastEditTime: 2022-02-28 17:46:03
 * Description:  This file is for c++ feature test
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhugengyu  2023/6/2   first release
 */

/* C++ program to demonstrate */
/* function overloading or */
/* Compile-time Polymorphism */
#include <bits/stdc++.h>

using namespace std;
class Geeks {
public:
	/* Function with 1 int parameter */
	void func(int x)
	{
		cout << "value of x is " << x << endl;
	}

	/* Function with same name but */
	/* 1 double parameter */
	void func(double x)
	{
		cout << "value of x is " << x << endl;
	}

	/* Function with same name and */
	/* 2 int parameters */
	void func(int x, int y)
	{
		cout << "value of x and y is " << x << ", " << y
			<< endl;
	}
};

/* Driver code */
extern "C" int FPolymorphismExample(void)
{
	Geeks obj1;

	/* Function being called depends */
	/* on the parameters passed */
	/* func() is called with int value */
	obj1.func(7);

	/* func() is called with double value */
	obj1.func(9.132);

	/* func() is called with 2 int values */
	obj1.func(85, 64);
	return 0;
}

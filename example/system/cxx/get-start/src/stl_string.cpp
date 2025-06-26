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
 * FilePath: stl_string.cpp
 * Date: 2022-02-25 14:53:42
 * LastEditTime: 2022-02-28 17:46:03
 * Description:  This file is for c++ feature test
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhugengyu  2023/6/2   first release
 */

/* C++ program to print all permutations with */
/* duplicates allowed using rotate() in STL */
#include <bits/stdc++.h>
using namespace std;

/* Function to print permutations of string str, */
/* out is used to store permutations one by one */
void permute(string str, string out)
{
	/* When size of str becomes 0, out has a */
	/* permutation (length of out is n) */
	if (str.size() == 0)
	{
		cout << out << endl;
		return;
	}

	/* One be one move all characters at */
	/* the beginning of out (or result) */
	for (int i = 0; i < str.size(); i++)
	{
		/* Remove first character from str and */
		/* add it to out */
		permute(str.substr(1), out + str[0]);

		/* Rotate string in a way second character */
		/* moves to the beginning. */
		rotate(str.begin(), str.begin() + 1, str.end());
	}
}

/* Driver code */
extern "C" int FStlStringExample(void)
{
	string str = "ABC";
	permute(str, "");
	return 0;
}

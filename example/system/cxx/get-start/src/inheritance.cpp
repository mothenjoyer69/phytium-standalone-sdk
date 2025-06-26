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
 * FilePath: inheritance.cpp
 * Date: 2022-02-25 14:53:42
 * LastEditTime: 2022-02-28 17:46:03
 * Description:  This file is for c++ feature test
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhugengyu  2023/6/2   first release
 */

/* Example: define member function without argument within the class */

#include<iostream>
#include<cstring>

using namespace std;

class Person
{
	int id;
	char name[20];
	
	public:
		void set_p()
		{
			cout<<"Enter the Id:"<<endl;
			id = 1;
			cout<<"Enter the Name:"<<endl;
			memcpy(name, "David", strlen("David") + 1);;
		}
	
		void display_p()
		{
			cout<<endl<<id<<"\t"<<name<<"\t";
		}
};

class Student: private Person
{
	char course[20];
	int fee;
	
	public:
	void set_s()
	{
		set_p();
		cout<<"Enter the Course Name:"<<endl;
		memcpy(course, "Programming", strlen("Programming") + 1);
		cout<<"Enter the Course Fee:"<<endl;
		fee = 50;
	}
		
	void display_s()
	{
		display_p();
		cout<<course<<"\t"<<fee<<endl;
	}
};

extern "C" int FInheritanceExample(void)
{
	Student s;
	s.set_s();
	s.display_s();
	return 0;
}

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
 * FilePath: static_objects.cpp
 * Date: 2022-02-25 14:53:42
 * LastEditTime: 2022-02-28 17:46:03
 * Description:  This file is for c++ feature test
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhugengyu  2023/6/2   first release
 */

#include <string>
#include <iostream>

using namespace std;

class Object {
public:
    int id;
    string name;
    Object(Object &obj)
    {
        id = obj.id + 1;
        name = obj.name;
        cout << "[" << name << "]-" << id << ":Constructor is executed" << endl;
    }
    Object(const char *s, int v)
    {
        name = s;
        id = v;
        cout << "[" << name << "]-" << id << ":Constructor is executed" << endl;
    }
    ~Object() 
    { 
        cout << "[" << name << "]-" << id << ":Destructor is executed" << endl; 
    }
    void Print() const 
    {
        cout << "[" << name << "]-" << id << endl;
    }
};

static Object global_obj_1("global-obj", 1);
static Object global_obj_2(global_obj_1);
extern "C" int FStaticObjectsExample(void)
{
    static Object local_obj_1("local-obj", 1);
    static Object local_obj_2(local_obj_1);

    Object temp_obj("temp-obj", 1);

    global_obj_1.Print();
    global_obj_2.Print();
    local_obj_1.Print();
    local_obj_2.Print();
    temp_obj.Print();
    return 0;
}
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
 * FilePath: jtag_walk_through_cxx_example.cpp
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:46:03
 * Description:  This file is for jtag cxx debug
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhugengyu  2023/10/30   first release
 */

/***************************** Include Files *********************************/
#include <iostream>
#include <vector>

static void bubbleSortCXX(std::vector<int> &array)
{
    int size = array.size();

    for (int i = 0; i < size - 1; i++)
    {
        for (int j = 0; j < size - i - 1; j++)
        {
            if (array[j] > array[j + 1])
            {
                std::swap(array[j], array[j + 1]);
            }
        }
    }
}

static void printArrayCXX(const std::vector<int> &array)
{
    for (int i = 0; i < array.size(); i++)
    {
        std::cout << array[i] << " ";
    }
    std::cout << std::endl;
}

extern "C" int JtagWalkThroughCXXExample()
{
    std::vector<int> array = {5, 2, 8, 1, 9, 3, 7, 4, 6};

    std::cout << "Original Array: " << std::endl;
    printArrayCXX(array);

    bubbleSortCXX(array);

    std::cout << "Sorted Array: " << std::endl;
    printArrayCXX(array);

    return 0;
}
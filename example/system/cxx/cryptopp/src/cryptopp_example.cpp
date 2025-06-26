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
 * FilePath: cryptopp_example.cpp
 * Date: 2022-02-25 14:53:42
 * LastEditTime: 2022-02-28 17:46:03
 * Description:  This file is for crypto++ example implmentation
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhugengyu  2023/6/2   first release
 */

#include "validate.h"
#include "bench.h"

#include "cryptopp_example.h"

extern "C" int FCryptoPPCrc32Example(void)
{
    return CryptoPP::Test::ValidateCRC32C() ? 0 : -1;
}

extern "C" int FCryptoPPMd5Example(void)
{
    return CryptoPP::Test::ValidateMD5()? 0 : -1;
}

extern "C" int FCryptoPPMd4Example(void)
{
    return CryptoPP::Test::ValidateMD4()? 0 : -1;
}

extern "C" int FCryptoPPAdler32Example(void)
{
    return CryptoPP::Test::ValidateAdler32()? 0 : -1;
}
/*
 * Copyright (C) 2025, Phytium Technology Co., Ltd.   All Rights Reserved.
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
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:56:49
 * Description:  This file is for running shell
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0  zhugengyu   2021/12/10  init
 */

 #include "sdkconfig.h"
 #ifndef SDK_CONFIG_H__
     #warning "Please include sdkconfig.h"
 #endif
 
 #ifdef CONFIG_USE_LETTER_SHELL
 #include "shell_port.h"
 #else
 #include "usb_device_mass_storage_example.h"
 #endif
 
 int main()
 {
 #ifdef CONFIG_USE_LETTER_SHELL
     LSUserShellLoop();
     return 0;
 #else
     return UsbDeviceMassStorageExample(0);
 #endif
 }
 
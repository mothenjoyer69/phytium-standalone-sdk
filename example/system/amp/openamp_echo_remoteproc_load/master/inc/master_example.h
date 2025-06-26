/*
 * Copyright (C) 2024, Phytium Technology Co., Ltd.   All Rights Reserved.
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
 * FilePath: master_example.h
 * Created Date: 2024-04-29 13:48:22
 * Last Modified: 2024-05-27 15:56:37
 * Description:  This file is for
 * 
 * Modify History:
 *  Ver      Who        Date               Changes
 * -----  ----------  --------  ---------------------------------
 */
#ifndef RPMSG_ECHO_H
#define RPMSG_ECHO_H

#include "ftypes.h"


int master_00_rpmsg_echo_process(void);
void master_00_destroy_remoteproc(char *remoteproc_name);
int master_00_ept_create(void);
int master_00_init(void);

int master_01_rpmsg_echo_process(void);
void master_01_destroy_remoteproc(char *remoteproc_name);
int master_01_ept_create(void);
int master_01_init(void);

#endif /* RPMSG_ECHO_H */
/*
 * Copyright : (C) 2024 Phytium Information Technology, Inc.
 * All Rights Reserved.
 * 
 * This program is OPEN SOURCE software: you can redistribute it and/or modify it
 * under the terms of the Phytium Public License as published by the Phytium Technology Co.,Ltd,
 * either version 1.0 of the License, or (at your option) any later version.
 * 
 * This program is distributed in the hope that it will be useful,but WITHOUT ANY WARRANTY;
 * without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the Phytium Public License for more details.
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
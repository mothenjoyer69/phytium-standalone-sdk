/*
 * Copyright : (C) 2024 Phytium Information Technology, Inc.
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
 * FilePath: fdcdp_edid.h
 * Date: 2024-09-19 14:53:42
 * LastEditTime: 2024-09-19 08:29:10
 * Description:  This file is for providing some hardware register and function definition
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 *  1.0  Wangzq     2024/09/19   Modify the format and establish the version
 */

#ifndef FDCDP_EDID_H
#define FDCDP_EDID_H

#include "ftypes.h"
#include "ferror_code.h"
#include "fdrivers_port.h"


typedef struct
{
    u32 pixel_clock;    /* pixel clock frequence in megahertz unit */
    u32 hor_pixel;      /* Horizontal total  lines. */
    u32 ver_pixel;      /* Vertical total lines. */
    u32 hor_blanking;    /* Horizontal Blanking in pixels minus*/
    u32 ver_blanking;     /* Vertical Blanking in pixels minus*/
    u32 hor_sync_front;   /*Horizontal Front Proch in pixels.  */
    u32 ver_sync_front;   /*vertical Front Proch in pixels. */
    u32 hor_sync_width;    /* Horizontal Sync Pulse Width in pixels. */
    u32 ver_sync_width;    /* Vertical Sync Pulse Width in lines. */
    u8 hor_polarity;      /*0 - active high , 1 - active low  */
    u8 ver_polarity;      /*0 - active high , 1 - active low   */
} Auxtable;

FError FDpGetEdid(FDpCtrl *instance_p, u8 *buffer);

#endif /* FDCDP_EDID_H */

/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc.
 *
 * SPDX-License-Identifier: Apache-2.0.
 *
 * @Date: 2022-01-24 16:06:37
 * LastEditTime: 2022-04-20 16:20:13
 * @Description:  This files is for
 *
 * @Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#ifndef FXMAC_FORMAT_H
#define FXMAC_FORMAT_H

#include "fxmac.h"

typedef char EthFrame[FXMAC_MTU_JUMBO] __attribute__((aligned(64)));
typedef char EthMac[6];

void FXmacFormatMAC(EthFrame *frame_p, char *dest_addr);
void FXmacFormatType(EthFrame *frame_p, u16 frame_type);
void FXmacSetPayloadData(EthFrame *frame_p, u32 payload_size);
void FXmacFrameMemClear(EthFrame *frame_p);

#endif

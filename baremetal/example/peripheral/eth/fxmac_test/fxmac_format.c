/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc.
 *
 * SPDX-License-Identifier: Apache-2.0.
 *
 * @Date: 2022-01-24 16:06:27
 * LastEditTime: 2022-03-11 18:07:50
 * @Description:  This files is for
 *
 * @Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include "fxmac_format.h"
#include "ft_io.h"

/**
 * @name: FxmacFormatMAC
 * @msg:  Set the MAC addresses in the frame.
 * @param {EthFrame} *frame_p
 * @param {EthMac} *mac_addr_p
 * @param {char} *dest_addr
 * @return {*}
 */
void FXmacFormatMAC(EthFrame *frame_p, char *dest_addr)
{
    char *frame = (char *)frame_p;
    char *source_address = dest_addr;
    s32 index;

    /* Destination address */
    for (index = 0; index < 6; index++)
    {
        *frame++ = *dest_addr++;
    }

    /* Source address */
    for (index = 0; index < 6; index++)
    {
        *frame++ = *source_address++;
    }
}

/**
 * @name:
 * @msg:
 * @param {EthFrame} *frame_p
 * @param {u16} frame_type
 * @return {*}
 */
void FXmacFormatType(EthFrame *frame_p, u16 frame_type)
{
    char *frame = (char *)frame_p;

    /*
     * Increment to type field
     */
    frame = frame + 12;
    /*
     * Do endian swap from little to big-endian.
     */
    frame_type = FtEndianSwap16(frame_type);
    /*
     * Set the type
     */
    *(u16 *)frame = frame_type;
}

void FXmacSetPayloadData(EthFrame *frame_p, u32 payload_size)
{
    u32 bytes_left = payload_size;
    u8 *frame;
    u16 counter = 0x5a;

    frame = (u8 *)frame_p + FXMAC_HDR_SIZE;

    while (bytes_left && (counter < 256))
    {
        *frame++ = (u8)counter++;
        bytes_left--;
    }

    while (bytes_left)
    {
        *frame++ = (u8)(counter >> 8);
        bytes_left--;
        if (!bytes_left)
        {
            break;
        }

        *frame++ = (u8)counter++;
        bytes_left--;
    }
}

/**
 * @name: FXmacFrameMemClear
 * @msg:  This function sets all bytes of a frame to 0.
 * @param {EthFrame} *frame_p is a pointer to the frame itself.
 * @return {*}
 */
void FXmacFrameMemClear(EthFrame *frame_p)
{
    u32 *data32_p = (u32 *)frame_p;
    u32 words_left = sizeof(EthFrame) / sizeof(u32);

    /* frame should be an integral number of words */
    while (words_left--)
    {
        *data32_p++ = 0xDEADBEEF;
    }
}

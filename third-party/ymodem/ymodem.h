/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-11-12 15:18:07
 * @LastEditTime: 2021-11-12 16:09:51
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#ifndef  _YMODEM_H
#define  _YMODEM_H

#ifdef __cplusplus
extern "C"
{
#endif

#include "ft_types.h"

/* The word "FYM" is stand for "YModem". */

typedef enum
{
    FYM_CODE_NONE = 0x00,
    FYM_CODE_SOH  = 0x01,
    FYM_CODE_STX  = 0x02,
    FYM_CODE_EOT  = 0x04,
    FYM_CODE_ACK  = 0x06,
    FYM_CODE_NAK  = 0x15,
    FYM_CODE_CAN  = 0x18,
    FYM_CODE_C    = 0x43,
}FtYmodemCode;

/* FYM error code
 *
 * We use the rt_err_t to return error values. We take use of current error
 * codes available in RTT and append ourselves.
 */
/* timeout on handshake */
#define FYM_ERR_TMO  0x70
/* wrong code, wrong SOH, STX etc. */
#define FYM_ERR_CODE 0x71
/* wrong sequence number */
#define FYM_ERR_SEQ  0x72
/* wrong CRC checksum */
#define FYM_ERR_CRC  0x73
/* not enough data received */
#define FYM_ERR_DSZ  0x74
/* the transmission is aborted by user */
#define FYM_ERR_CAN  0x75
/* wrong answer, wrong ACK or C */
#define FYM_ERR_ACK  0x76
/* transmit file invalid */
#define FYM_ERR_FILE 0x77

#define FILE_NAME_LENGTH        64
#define FILE_SIZE_LENGTH        16

/* Packet structure defines */
#define PACKET_HEADER_SIZE      3
#define PACKET_DATA_INDEX       3
#define PACKET_START_INDEX      0
#define PACKET_NUMBER_INDEX     1
#define PACKET_CNUMBER_INDEX    2
#define PACKET_TRAILER_SIZE     ((uint32_t)2)
#define PACKET_OVERHEAD_SIZE    (PACKET_HEADER_SIZE + PACKET_TRAILER_SIZE - 1)
#define PACKET_SIZE             ((uint32_t)128)
#define PACKET_1K_SIZE          ((uint32_t)1024)

int YmodemTransmit(u8 *p_buf, const u8 *p_file_name, u32 file_size);

#ifdef __cplusplus
}
#endif

#endif
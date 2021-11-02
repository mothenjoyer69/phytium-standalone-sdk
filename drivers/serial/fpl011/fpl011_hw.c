/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc.
 *
 * SPDX-License-Identifier: Apache-2.0.
 *
 * @Date: 2021-04-07 09:53:07
 * @LastEditTime: 2021-10-27 20:01:45
 * @Description:  This files is for uart register function
 *
 * @Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

/***************************** Include Files *********************************/

#include "fpl011_hw.h"


/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/**
 * @name: FPl011SendByte
 * @msg:  This function sends one byte using the device.This function operates in polled mode and  blocks
 *          until the data has been put into the TX FIFO register.
 * @param  addr contains the base address of the device.
 * @param  Byte contains the byte to be sent.
 */
void FPl011SendByte(u32 addr, u8 byte)
{

    while (FUART_ISTRANSMITFULL(addr))
    {
        ;
    }
    FUART_WRITEREG32(addr, FPL011DR_OFFSET, (u32)byte);
}

/**
 * @name: FPl011RecvByte
 * @msg:  This function receives a byte from the device. It operates in polled mode
 * and blocks until a byte has received.
 * @param  addr contains the base address of the device.
 */
u8 FPl011RecvByte(u32 addr)
{
    u32 recieved_byte;
    
    while (FUART_ISRECEIVEDATA(addr))
    {
        ;
    }
    recieved_byte = FUART_READREG32(addr, FPL011DR_OFFSET);
    return recieved_byte;
}


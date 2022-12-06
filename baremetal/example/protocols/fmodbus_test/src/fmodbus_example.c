/*
 * Copyright : (C) 2022 Phytium Information Technology, Inc. 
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
 * FilePath: fmodbus_example.c
 * Date: 2022-10-13 18:04:06
 * LastEditTime: 2022-10-13 18:04:06
 * Description:  This file is for modbus example
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

/* ----------------------- Modbus includes ----------------------------------*/
#include "mb.h"
#include "mbport.h"
#include "fsleep.h"
#include "mbutils.h"
#include "stdio.h"
#include "fsleep.h"
#include "fdebug.h"
/* ----------------------- Defines ------------------------------------------*/
/*输入寄存器定义*/
#define REG_INPUT_START     0x0000
#define REG_INPUT_NREGS     8
/*保持寄存器定义*/
#define REG_HOLDING_START   0x0000
#define REG_HOLDING_NREGS   58
/*线圈定义*/
#define REG_COILS_START     0x0000
#define REG_COILS_SIZE      16
/*开关寄存器定义*/
#define REG_DISC_START      0x0000
#define REG_DISC_SIZE       16
/* ----------------------- define -------------------------------------------*/
#define MODBUS_DEBUG_TAG "MODBUS_EXP"

#define MODBUS_DEBUG_I(format, ...) FT_DEBUG_PRINT_I(MODBUS_DEBUG_TAG, format, ##__VA_ARGS__)
#define MODBUS_DEBUG_W(format, ...) FT_DEBUG_PRINT_W(MODBUS_DEBUG_TAG, format, ##__VA_ARGS__)
#define MODBUS_DEBUG_E(format, ...) FT_DEBUG_PRINT_E(MODBUS_DEBUG_TAG, format, ##__VA_ARGS__)

/* ----------------------- Static variables ---------------------------------*/
static USHORT   usRegInputStart = REG_INPUT_START;
static USHORT   usRegInputBuf[REG_INPUT_NREGS] = {0x1000,0x1001,0x1002,0x1003,0x1004,0x1005,0x1006,0x1007};

static USHORT   usRegHoldingStart = REG_HOLDING_START;
static USHORT   usRegHoldingBuf[REG_HOLDING_NREGS] = {0x1234,0x1235,0x1236,0x1237,0x1238,0x1239,0x123a,0x123b};

static unsigned char ucRegCoilsBuf[REG_COILS_SIZE / 8] = {0x01,0x02};

static unsigned char ucRegDiscBuf[REG_DISC_SIZE / 8] = {0x01,0x02};
/* ----------------------- Start implementation -----------------------------*/
void FModbusRun( u8 id ,u32 baudrate)
{
    eMBErrorCode    eStatus;
    eStatus = eMBInit( MB_RTU, 0x0A, id, baudrate, MB_PAR_EVEN );
    for (size_t i = 0; i < REG_HOLDING_NREGS; i++)
    {
        usRegHoldingBuf[i] = ( u16 )i;
    }
    
    for (size_t i = 0; i < REG_INPUT_NREGS; i++)
    {
        usRegInputBuf[i] = ( u16 )i;
    }
    
    /* Enable the Modbus Protocol Stack. */
    eStatus = eMBEnable(  );
    for (;;)
    {
        ( void )eMBPoll(  );
    }
}

/**
 * @name: 输入寄存器处理函数
 * @msg: 输入寄存器只读
 * @return {eMBErrorCode} eStatus
 * @param {UCHAR *} pucRegBuffer
 * @param {USHORT} usAddress
 * @param {USHORT} usNRegs
 */
eMBErrorCode eMBRegInputCB( UCHAR * pucRegBuffer, USHORT usAddress, USHORT usNRegs )
{
    MODBUS_DEBUG_I("***eMBRegInputCB***\r\n");
    eMBErrorCode eStatus = MB_ENOERR;
    int16_t             iRegIndex;

    if( ((int16_t)usAddress  >= REG_INPUT_START )
        && ( usAddress + usNRegs <= REG_INPUT_START + REG_INPUT_NREGS ) )
    {
        iRegIndex = ( int16_t )( usAddress - usRegInputStart );
        while( usNRegs > 0 )
        {
            *pucRegBuffer++ =
                ( unsigned char )( usRegInputBuf[iRegIndex] >> 8 );
            *pucRegBuffer++ =
                ( unsigned char )( usRegInputBuf[iRegIndex] & 0xFF );
            iRegIndex++;
            usNRegs--;
        }
    }
    else
    {
        eStatus = MB_ENOREG;
    }

    return eStatus;
}

/**
 * @name: 保持寄存器处理函数
 * @msg: 保持寄存器可读，可读可写
 * @return {eMBErrorCode} eStatus
 * @param {UCHAR *} pucRegBuffer
 * @param {USHORT} usAddress
 * @param {USHORT} usNRegs
 * @param {eMBRegisterMode} eMode
 */
eMBErrorCode eMBRegHoldingCB( UCHAR * pucRegBuffer, USHORT usAddress, USHORT usNRegs,
                 eMBRegisterMode eMode )
{
    MODBUS_DEBUG_I("***eMBRegHoldingCB***\r\n");
    eMBErrorCode    eStatus = MB_ENOERR;
    int             iRegIndex;

    if( ( (int16_t)usAddress >= REG_HOLDING_START ) &&
        ( usAddress + usNRegs <= REG_HOLDING_START + REG_HOLDING_NREGS ) )
    {
        iRegIndex = ( int )( usAddress - usRegHoldingStart );
        switch ( eMode )
        {
            /* Pass current register values to the protocol stack. */
        case MB_REG_READ:
            while( usNRegs > 0 )
            {
                *pucRegBuffer++ = ( unsigned char )( usRegHoldingBuf[iRegIndex] >> 8 );
                *pucRegBuffer++ = ( unsigned char )( usRegHoldingBuf[iRegIndex] & 0xFF );
                iRegIndex++;
                usNRegs--;
            }
            break;

            /* Update current register values with new values from the
             * protocol stack. */
        case MB_REG_WRITE:
            while( usNRegs > 0 )
            {
                usRegHoldingBuf[iRegIndex] = *pucRegBuffer++ << 8;
                usRegHoldingBuf[iRegIndex] |= *pucRegBuffer++;
                iRegIndex++;
                usNRegs--;
            }
        }
    }
    else
    {
        eStatus = MB_ENOREG;
    }
    return eStatus;
}


/**
 * @name: 线圈寄存器处理函数
 * @msg: 线圈寄存器可读可写
 * @return {eMBErrorCode} eStatus
 * @param {UCHAR *} pucRegBuffer
 * @param {USHORT} usAddress
 * @param {USHORT} usNCoils
 * @param {eMBRegisterMode} eMode
 */
eMBErrorCode eMBRegCoilsCB( UCHAR * pucRegBuffer, USHORT usAddress, USHORT usNCoils,
               eMBRegisterMode eMode )
{
    MODBUS_DEBUG_I("***eMBRegCoilsCB***\r\n");
    eMBErrorCode    eStatus = MB_ENOERR;
    s16           iNCoils = ( s16 )usNCoils;
    u16  usBitOffset;

    /* Check if we have registers mapped at this block. */
    if( ( (int16_t)usAddress >= REG_COILS_START ) &&
        ( usAddress + usNCoils <= REG_COILS_START + REG_COILS_SIZE ) )
    {
        usBitOffset = ( u16 )( usAddress - REG_COILS_START );
        switch ( eMode )
        {
                /* Read current values and pass to protocol stack. */
            case MB_REG_READ:
                while( iNCoils > 0 )
                {
                    *pucRegBuffer++ =
                        xMBUtilGetBits( ucRegCoilsBuf, usBitOffset,
                                        ( unsigned char )( iNCoils >
                                                           8 ? 8 :
                                                           iNCoils ) );
                    iNCoils -= 8;
                    usBitOffset += 8;
                }
                break;

                /* Update current register values. */
            case MB_REG_WRITE:
                while( iNCoils > 0 )
                {
                    xMBUtilSetBits( ucRegCoilsBuf, usBitOffset,
                                    ( unsigned char )( iNCoils > 8 ? 8 : iNCoils ),
                                    *pucRegBuffer++ );
                    iNCoils -= 8;
                }
                break;
        }

    }
    else
    {
        eStatus = MB_ENOREG;
    }
    return eStatus;
}

/**
 * @name: 离散输入线圈
 * @msg: 只读
 * @return {eMBErrorCode} eStatus
 * @param {UCHAR *} pucRegBuffer
 * @param {USHORT} usAddress
 * @param {USHORT} usNDiscrete
 */
eMBErrorCode eMBRegDiscreteCB( UCHAR * pucRegBuffer, USHORT usAddress, USHORT usNDiscrete )
{
    MODBUS_DEBUG_I("***eMBRegDiscreteCB***\r\n");
    eMBErrorCode    eStatus = MB_ENOERR;
    s16           iNDiscrete = ( s16 )usNDiscrete;
    u16  usBitOffset;

    /* Check if we have registers mapped at this block. */
    if( ( (int16_t)usAddress >= REG_DISC_START ) &&
        ( usAddress + usNDiscrete <= REG_DISC_START + REG_DISC_SIZE ) )
    {
        usBitOffset = ( u16 )( usAddress - REG_DISC_START );
        while( iNDiscrete > 0 )
        {
            *pucRegBuffer++ =
                xMBUtilGetBits( ucRegDiscBuf, usBitOffset,
                                ( unsigned char )( iNDiscrete >
                                                   8 ? 8 : iNDiscrete ) );
            iNDiscrete -= 8;
            usBitOffset += 8;
        }
    }
    else
    {
        eStatus = MB_ENOREG;
    }
    return eStatus;
}

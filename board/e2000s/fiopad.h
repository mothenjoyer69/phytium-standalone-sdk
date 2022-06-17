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
 * FilePath: fiopad.h
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 08:25:35
 * Description:  This files is for io-pad function definition
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   huanghe    2021/11/5    init commit
 * 1.1   zhugengyu  2022/3/21    adopt to lastest tech spec.
 */


#ifndef  BOARD_E2000D_FIOPAD_H
#define  BOARD_E2000D_FIOPAD_H

#ifdef __cplusplus
extern "C"
{
#endif

/***************************** Include Files *********************************/
#include "ft_types.h"

/**************************** Type Definitions *******************************/

/************************** Constant Definitions *****************************/

/************************** Variable Definitions *****************************/

/***************** Macros (Inline Functions) Definitions *********************/
#define FIOPAD_INDEX(offset) \
   { \
        /* reg_off */   (offset),  \
        /* reg_bit */   (0) \
   }

/************************** Function Prototypes ******************************/
#define FIOPAD_R47_PAD      (FPinIndex)FIOPAD_INDEX(0x210)
#define FIOPAD_R45_PAD      (FPinIndex)FIOPAD_INDEX(0x214)

#define FIOPAD_W51_PAD      (FPinIndex)FIOPAD_INDEX(0x134)  /* spim0_sclk, func 0 */
#define FIOPAD_W49_PAD      (FPinIndex)FIOPAD_INDEX(0x138)  /* spim0_tx, func 1 */
#define FIOPAD_U51_PAD      (FPinIndex)FIOPAD_INDEX(0x13c)  /* spim0_rx, func 1 */
#define FIOPAD_U49_PAD      (FPinIndex)FIOPAD_INDEX(0x140)  /* spim0_cs, func 0 */
/*使用pmb与smb的IIC功能*/
#define FIOPAD_N49_PAD      (FPinIndex)FIOPAD_INDEX(0x248)  /*PMB0CLK*/
#define FIOPAD_J49_PAD      (FPinIndex)FIOPAD_INDEX(0x24C)  /*PMB0DAT*/
#define FIOPAD_J31_PAD      (FPinIndex)FIOPAD_INDEX(0x204)  /*PMB1CLK*/
#define FIOPAD_L33_PAD      (FPinIndex)FIOPAD_INDEX(0x208)  /*PMB1DAT*/
#define FIOPAD_N23_PAD      (FPinIndex)FIOPAD_INDEX(0x1C4)  /*SMB0CLK*/
#define FIOPAD_L25_PAD      (FPinIndex)FIOPAD_INDEX(0x1C8)  /*SMB0DAT*/

#define FIOPAD_AN53_PAD     (FPinIndex)FIOPAD_INDEX(0x4C)   /*TACHO 0*/
#define FIOPAD_AJ55_PAD     (FPinIndex)FIOPAD_INDEX(0x54)   /*TACHO 1*/
#define FIOPAD_AG55_PAD     (FPinIndex)FIOPAD_INDEX(0x5C)   /*TACHO 2*/
#define FIOPAD_AE55_PAD     (FPinIndex)FIOPAD_INDEX(0x64)   /*TACHO 3*/
#define FIOPAD_AC53_PAD     (FPinIndex)FIOPAD_INDEX(0x6C)   /*TACHO 4*/
#define FIOPAD_BA49_PAD     (FPinIndex)FIOPAD_INDEX(0x78)   /*TACHO 5*/
#define FIOPAD_C33_PAD      (FPinIndex)FIOPAD_INDEX(0xC0)   /*TACHO 6*/
#define FIOPAD_A37_PAD      (FPinIndex)FIOPAD_INDEX(0xC8)   /*TACHO 7*/
#define FIOPAD_A41_PAD      (FPinIndex)FIOPAD_INDEX(0xD0)   /*TACHO 8*/
#define FIOPAD_A43_PAD      (FPinIndex)FIOPAD_INDEX(0xD8)   /*TACHO 9*/
#define FIOPAD_C45_PAD      (FPinIndex)FIOPAD_INDEX(0xE0)   /*TACHO 10*/
#define FIOPAD_A29_PAD      (FPinIndex)FIOPAD_INDEX(0xE8)   /*TACHO 11*/
#define FIOPAD_C27_PAD      (FPinIndex)FIOPAD_INDEX(0xF0)   /*TACHO 12*/
#define FIOPAD_AA45_PAD     (FPinIndex)FIOPAD_INDEX(0x154)  /*TACHO 13*/
#define FIOPAD_AA47_PAD     (FPinIndex)FIOPAD_INDEX(0x15C)  /*TACHO 14*/
#define FIOPAD_G55_PAD      (FPinIndex)FIOPAD_INDEX(0x164)  /*TACHO 15*/

#ifdef __cplusplus
}

#endif

#endif

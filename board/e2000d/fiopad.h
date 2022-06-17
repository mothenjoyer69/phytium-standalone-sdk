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

#define FIOCTRL_AL43_PAD   (FPinIndex)FIOPAD_INDEX(0x100) /* nand flash dqs func1 */                 
#define FIOCTRL_AL45_PAD   (FPinIndex)FIOPAD_INDEX(0xFC) /* nand flash wp_n func1 */                 
#define FIOPAD_AR55_PAD      (FPinIndex)FIOPAD_INDEX(0x7C)  /*SMBCLK*/
#define FIOPAD_AU55_PAD      (FPinIndex)FIOPAD_INDEX(0x80)  /*SMBDAT*/

#define FIOPAD_AN53_PAD      (FPinIndex)FIOPAD_INDEX(0x4C)  /*TACHO 0*/
#define FIOPAD_AJ55_PAD      (FPinIndex)FIOPAD_INDEX(0x54)  /*TACHO 1*/
#define FIOPAD_AG55_PAD      (FPinIndex)FIOPAD_INDEX(0x5C)  /*TACHO 2*/
#define FIOPAD_AE55_PAD      (FPinIndex)FIOPAD_INDEX(0x64)  /*TACHO 3*/

#ifdef __cplusplus
}
#endif

#endif

/*
 * Copyright : (C) 2022 Phytium Information Technology, Inc. 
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
 * Date: 2022-04-02 17:53:57
 * LastEditTime: 2022-04-02 17:53:57
 * Description:  This file is for 
 * 
 * Modify History: 
 *  Ver Who      Date        Changes
 * ----- ------     --------    --------------------------------------
 */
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

#define FIOPAD_A33_PAD      (FPinIndex)FIOPAD_INDEX(0xc4)   /* SPIM2_SCLK func0 */
#define FIOPAD_C33_PAD      (FPinIndex)FIOPAD_INDEX(0xc0)   /* SPIM2_TXD func0 */ 
#define FIOPAD_C31_PAD      (FPinIndex)FIOPAD_INDEX(0xf0)   /* SPIM2_RXD func0 */
#define FIOPAD_A31_PAD      (FPinIndex)FIOPAD_INDEX(0Xf4)   /* SPIM2_CSN0 func0 */

#define FIOPAD_A41_PAD      (FPinIndex)FIOPAD_INDEX(0xC8)   /* CAN0_TX func0 */
#define FIOPAD_A43_PAD      (FPinIndex)FIOPAD_INDEX(0xCC)   /* CAN0_RX func0 */

#define FIOPAD_A45_PAD      (FPinIndex)FIOPAD_INDEX(0xD0)   /* CAN1_TX func0 */
#define FIOPAD_C45_PAD      (FPinIndex)FIOPAD_INDEX(0xD4)   /* CAN1_RX func0 */
#define FIOPAD_AR59_PAD      (FPinIndex)FIOPAD_INDEX(0x7C)  /*SMBCLK*/
#define FIOPAD_AU59_PAD      (FPinIndex)FIOPAD_INDEX(0x80)  /*SMBDAT*/

#define FIOPAD_AN57_PAD      (FPinIndex)FIOPAD_INDEX(0x4C)  /*TACHO 0*/
#define FIOPAD_AJ59_PAD      (FPinIndex)FIOPAD_INDEX(0x54)  /*TACHO 1*/
#define FIOPAD_AG59_PAD      (FPinIndex)FIOPAD_INDEX(0x5C)  /*TACHO 2*/
#define FIOPAD_AE59_PAD      (FPinIndex)FIOPAD_INDEX(0x64)  /*TACHO 3*/

#ifdef __cplusplus
}
#endif

#endif

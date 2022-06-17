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
 * FilePath: ftrace.c
 * Date: 2022-06-09 16:36:09
 * LastEditTime: 2022-06-09 16:36:09
 * Description:  This files is for stub trace function implementation
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhugengyu  2022/6/13    init commit
 */
/***************************** Include Files *********************************/
#include "ftrace.h"

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/************************** Variable Definitions *****************************/

/*****************************************************************************/

/* stub functions if bootup trace not enabled */
/**
 * @name: FTraceUartInit
 * @msg: init uart for trace
 * @return {None}
 * @note stub function if do not define this symbol in .S
 *       DO NOT CALL this function in C since no stack opertions provided !!!
 */
_WEAK void FTraceUartInit(void)
{
    
}

/**
 * @name: FTraceBootup
 * @msg: print trace information when system bootup
 * @return {None}
 * @note stub function if do not define this symbol in .S
 *       DO NOT CALL this function in C since no stack opertions provided !!!
 */
_WEAK void FTraceBootup(void)
{

}

#ifdef __aarch64__
/**
 * @name: FTraceEL3
 * @msg: print trace information when system in EL3
 * @return {None}
 * @note stub function if do not define this symbol in .S
 *       DO NOT CALL this function in C since no stack opertions provided !!!
 */
_WEAK void FTraceEL3(void)
{

}

/**
 * @name: FTraceEL2
 * @msg: print trace information when system in EL2
 * @return {None}
 * @note stub function if do not define this symbol in .S
 *       DO NOT CALL this function in C since no stack opertions provided !!!
 */
_WEAK void FTraceEL2(void)
{

}

/**
 * @name: FTraceEL1
 * @msg: print trace information when system in EL1 
 * @return {None}
 * @note stub function if do not define this symbol in .S
 *       DO NOT CALL this function in C since no stack opertions provided !!!
 */
_WEAK void FTraceEL1(void)
{

}
#endif

/**
 * @name: FTraceCEntry
 * @msg: print trace information when C environment setup done
 * @return {None}
 * @note stub function if do not define this symbol in .S
 *       DO NOT CALL this function in C since no stack opertions provided !!!
 */
_WEAK void FTraceCEntry(void)
{

}
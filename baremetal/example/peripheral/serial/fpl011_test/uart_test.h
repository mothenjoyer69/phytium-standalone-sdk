/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-10-26 13:45:50
 * @LastEditTime: 2021-10-26 13:49:51
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#ifndef BAREMETAL_EXAMPLE_UART_TEST
#define BAREMETAL_EXAMPLE_UART_TEST


#ifdef __cplusplus
extern "C"
{
#endif

#include "ft_error_code.h"
#include "fpl011.h"


extern FPl011 uart_p;
extern FError TestUartInit(void);
extern FError UartIntr(FPl011 *uart_p);
extern FError UartPolled(FPl011 *uart_p);
extern void UartHelloWorld(FPl011 *uart_p);

#ifdef __cplusplus
}
#endif

#endif

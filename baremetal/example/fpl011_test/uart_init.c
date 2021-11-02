/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-10-18 19:32:46
 * @LastEditTime: 2021-10-26 09:16:12
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include "fpl011.h"
#include "ft_error_code.h"
#include "ft_debug.h"
#include "parameters.h"
#include <string.h>

#define UART_INIT_TEST_DEBUG_TAG "UART_INIT_TEST"

#define UART_INIT_TEST_DEBUG_I(format, ...) FT_DEBUG_PRINT_I(UART_INIT_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define UART_INIT_TEST_DEBUG_W(format, ...) FT_DEBUG_PRINT_W(UART_INIT_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define UART_INIT_TEST_DEBUG_E(format, ...) FT_DEBUG_PRINT_E(UART_INIT_TEST_DEBUG_TAG, format, ##__VA_ARGS__)

#ifdef CONFIG_TARGET_UART1_ID
#define UART_SELECT_TARGET FUART1_ID 
#endif

#ifdef CONFIG_TARGET_UART0_ID
#define UART_SELECT_TARGET FUART0_ID
#endif

FPl011 uart_p;
FPl011Format format;

FError TestUartInit(void)
{
    FPl011Config config_value;
    const FPl011Config *config_p;
    FError ret;
    config_p = FPl011LookupConfig(UART_SELECT_TARGET);
    if (NULL == config_p)
    {
        UART_INIT_TEST_DEBUG_E("Lookup ID is error ");
        return ERR_GENERAL;
    }
    memcpy(&config_value,config_p,sizeof(FPl011Config)) ;

    ret = FPl011CfgInitialize(&uart_p,&config_value);
    if(ret != FT_SUCCESS)
    {
        UART_INIT_TEST_DEBUG_E("Uart initialize is error ");
        return ERR_GENERAL;
    }
    
    format.baudrate = CONFIG_TEST_UART_BAUDRATE;      /* In bps, ie 1200 */
    
    switch(CONFIG_TEST_UART_DATA_BIT_LENGTH)
    {
        case 8:
            format.data_bits = FPL011_FORMAT_WORDLENGTH_8BIT;     
        break;
        case 7:
            format.data_bits = FPL011_FORMAT_WORDLENGTH_7BIT;     
        break;
        case 6:
            format.data_bits = FPL011_FORMAT_WORDLENGTH_6BIT;     
        break;
        case 5:
            format.data_bits = FPL011_FORMAT_WORDLENGTH_5BIT;     
        break;
        default:
            format.data_bits = FPL011_FORMAT_WORDLENGTH_8BIT;     
        break;
    }
    
    #if defined(CONFIG_TARGET_UART_NO_PARITY)
        format.parity = FPL011_FORMAT_NO_PARITY;        
    #elif defined(CONFIG_TARGET_UART_EVEN_PARITY)
        format.parity = (FPL011_FORMAT_EN_PARITY | FPL011_FORMAT_EVEN_PARITY);
    #elif defined(CONFIG_TARGET_UART_ODD_PARITY)
        format.parity = (FPL011_FORMAT_EN_PARITY | FPL011_FORMAT_ODD_PARITY);
    #else
        format.parity = FPL011_FORMAT_NO_PARITY;        
    #endif

    switch(CONFIG_TEST_UART_STOP_BIT_LENGTH)
    {
        case 1:            
            format.stopbits = FPL011_FORMAT_1_STOP_BIT;      
        break;
        case 2:
            format.stopbits = FPL011_FORMAT_2_STOP_BIT;
        break;
        default:
            format.stopbits = FPL011_FORMAT_1_STOP_BIT;
        break;

    }

    ret = FPl011SetDataFormat(&uart_p,&format);
    if(ret != FT_SUCCESS)
    {
        UART_INIT_TEST_DEBUG_E("Pl011SetDataFormat is error ");
        return ERR_GENERAL;
    }

    /* Start Uart */
    FPl011SetOptions(&uart_p,FPL011_OPTION_UARTEN|FPL011_OPTION_RXEN|FPL011_OPTION_TXEN|FPL011_OPTION_DTR|FPL011_OPTION_RTS);

    UART_INIT_TEST_DEBUG_I("TestUartInit is ok");
    return FT_SUCCESS;
}

#include <stdio.h>
#include "f_printk.h"
#include "sdkconfig.h"
#ifdef CONFIG_USE_BACKTRACE
#include "backtrace.h"
#endif
#include "parameters.h"
#include "early_uart.h"


void SyncDoubleIn(void)
{
    f_printk("SyncDoubleIn \r\n") ;
    
#ifdef CONFIG_USE_BACKTRACE
    backtrace(__func__);
#endif
    
    while (1)
    {
        /* code */
    }

}

void FloatSave(void)
{
    
}


void HangPrint(void)
{
    OutByte('h') ;
    OutByte('a') ;
    OutByte('n') ;
    OutByte('g') ;
    while (1);
}
#include "early_uart.h"

void OutByte(s8 byte)
{
    // FtOut32(0x28001000, (u32)byte);
    while ((FtIn32(0x28001018) & 0x20) == 0x20)
    {
        /* code */
    }

    FtOut32(0x28001000, (u32)byte);
}

char GetByte(void)
{
    while ((FtIn32(0x28001018) & 0x10) == 0x10)
        ;

    return (char)FtIn32(0x28001000);
}

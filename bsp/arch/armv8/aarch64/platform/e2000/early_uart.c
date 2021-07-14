#include "early_uart.h"

void OutByte(s8 byte)
{
    // FtOut32(0x28001000, (u32)byte);
    while ((FtIn32(0x2800d018) & 0x20) == 0x20)
    {
        /* code */
    }

    FtOut32(0x2800d000, (u32)byte);
}
       
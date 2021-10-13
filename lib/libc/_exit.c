/*
 * @Author: your name
 * @Date: 2021-10-12 21:37:01
 * @LastEditTime: 2021-10-12 22:05:26
 * @LastEditors: Please set LastEditors
 * @Description: In User Settings Edit
 * @FilePath: \phytium-standalone-sdk\lib\libc\_exit.c
 */


#include <unistd.h>
#include "ft_types.h"

/* _exit - Simple implementation. Does not return.
*/
void _exit(int return_value)
{
    (void)return_value;
    asm("dsb sy");
    while (1)
    {
        asm("wfi");
    }
}
/*
 * @Author: your name
 * @Date: 2021-10-12 21:37:00
 * @LastEditTime: 2021-10-12 22:04:06
 * @LastEditors: your name
 * @Description: In User Settings Edit
 * @FilePath: \phytium-standalone-sdk\lib\libc\isatty.c
 */

#include <unistd.h>
#include "ft_types.h"

#ifdef __cplusplus
extern "C" {
	__attribute__((weak)) s32 _isatty(s32 fd);
}
#endif



__attribute__((weak)) s32 _isatty(s32 fd)
{
  (void)fd;
  return (1);
}

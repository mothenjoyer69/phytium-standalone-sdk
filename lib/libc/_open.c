/*
 * @Author: your name
 * @Date: 2021-10-12 21:37:01
 * @LastEditTime: 2021-10-12 21:40:39
 * @LastEditors: your name
 * @Description: In User Settings Edit
 * @FilePath: \phytium-standalone-sdk\lib\libc\_open.c
 */

#ifndef UNDEFINE_FILE_OPS
#include <errno.h>
#include "ft_types.h"

#ifdef __cplusplus
extern "C" {
	__attribute__((weak)) s32 _open(const char *buf, s32 flags, s32 mode);
}
#endif

/*
 * _open -- open a file descriptor. We don't have a filesystem, so
 *         we return an error.
 */
__attribute__((weak)) s32 _open(const char *buf, s32 flags, s32 mode)
{
  (void)buf;
  (void)flags;
  (void)mode;
  errno = EIO;
  return (-1);
}
#endif

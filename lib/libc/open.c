
#ifndef UNDEFINE_FILE_OPS
#include <errno.h>
#include "ft_types.h"

#ifdef __cplusplus
extern "C" {
	__attribute__((weak)) s32 open(char *buf, s32 flags, s32 mode);
}
#endif
/*
 * open -- open a file descriptor. We don't have a filesystem, so
 *         we return an error.
 */
__attribute__((weak)) s32 open(char *buf, s32 flags, s32 mode)
{
  (void)buf;
  (void)flags;
  (void)mode;
  errno = EIO;
  return (-1);
}
#endif

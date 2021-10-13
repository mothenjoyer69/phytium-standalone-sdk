

#include <stdio.h>
#include "ft_types.h"

/*
 * fcntl -- Manipulate a file descriptor.
 *          We don't have a filesystem, so we do nothing.
 */
__attribute__((weak)) s32 fcntl (s32 fd, s32 cmd, long arg)
{
  (void)fd;
  (void)cmd;
  (void)arg;
  return 0;
}

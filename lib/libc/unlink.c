

#include <errno.h>
#include "ft_types.h"

#ifdef __cplusplus
extern "C" {
	__attribute__((weak)) s32 unlink(char *path);
}
#endif
/*
 * unlink -- since we have no file system,
 *           we just return an error.
 */
__attribute__((weak)) s32 unlink(char *path)
{
  (void) path;
  errno = EIO;
  return (-1);
}

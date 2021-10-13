

#include <errno.h>
#include "ft_types.h"
#ifdef __cplusplus
extern "C" {
	__attribute__((weak)) char *sbrk (s32 nbytes);
}
#endif

extern u8 _heap_start[];
extern u8 _heap_end[];
extern char HeapBase[];
extern char HeapLimit[];



__attribute__((weak)) char *sbrk (s32 nbytes)
{
  char *base;
  static char *heap_ptr = HeapBase;

  base = heap_ptr;
	if((heap_ptr != NULL) && (heap_ptr + nbytes <= (char *)&HeapLimit + 1)) {
	heap_ptr += nbytes;
    return base;
  }	else {
    errno = ENOMEM;
    return ((char *)-1);
  }
}



#include <stdlib.h>
#include <unistd.h>

/*
 * abort -- go out via exit...
 */
__attribute__((weak)) void abort(void)
{
  _exit(1);
}

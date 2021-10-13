/*
 * @Author: your name
 * @Date: 2021-10-12 21:37:00
 * @LastEditTime: 2021-10-12 22:06:22
 * @LastEditors: Please set LastEditors
 * @Description: In User Settings Edit
 * @FilePath: \phytium-standalone-sdk\lib\libc\errno.c
 */


/* The errno variable is stored in the reentrancy structure.  This
   function returns its address for use by the macro errno defined in
   errno.h.  */

#include <errno.h>
#include <reent.h>
#include "ft_types.h"

#ifdef __cplusplus
extern "C" {
	__attribute__((weak)) int * __errno (void);
}
#endif

__attribute__((weak)) int * __errno (void)
{
  return &_REENT->_errno;
}

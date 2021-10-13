/*
 * @Author: your name
 * @Date: 2021-06-23 15:20:52
 * @LastEditTime: 2021-10-13 14:26:22
 * @LastEditors: Please set LastEditors
 * @Description: In User Settings Edit
 * @FilePath: \embeddedsw\lib\bsp\standalone\src\arm\common\gcc\write.c
 */


/* write.c -- write bytes to an output device.
 */
#ifndef UNDEFINE_FILE_OPS
#include "early_uart.h"
#include "sdkconfig.h"
#include "smp.h"
#ifdef __cplusplus
extern "C" {
	__attribute__((weak)) s32 _write (s32 fd, char* buf, s32 nbytes);
}
#endif

/*
 * write -- write bytes to the serial port. Ignore fd, since
 *          stdout and stderr are the same. Since we have no filesystem,
 *          open will only return an error.
 */
__attribute__((weak)) s32
write (s32 fd, char* buf, s32 nbytes)

{
#ifdef STDOUT_BASEADDRESS
  s32 i;
  char* LocalBuf = buf;

  (void)fd;
  for (i = 0; i < nbytes; i++) {
	if(LocalBuf != NULL) {
		LocalBuf += i;
	}
	if(LocalBuf != NULL) {
	    if (*LocalBuf == '\n') {
	      OutByte ('\r');
	    }
	    OutByte (*LocalBuf);
	}
	if(LocalBuf != NULL) {
		LocalBuf -= i;
	}
  }
  return (nbytes);
#else
  (void)fd;
  (void)buf;
  (void)nbytes;
  return 0;
#endif
}

__attribute__((weak)) s32
_write (s32 fd, char* buf, s32 nbytes)
{
#if HYP_GUEST && EL1_NONSECURE && XEN_USE_PV_CONSOLE
	s32 length;

	(void)fd;
	(void)nbytes;
	length = XPVXenConsole_Write(buf);
	return length;
#else
#ifdef STDOUT_BASEADDRESS
  s32 i;
  char* LocalBuf = buf;
  (void)fd;
#ifdef CONFIG_USE_AMP
    SpinLock() ;
#endif
  for (i = 0; i < nbytes; i++) {
	if(LocalBuf != NULL) {
		LocalBuf += i;
	}
	if(LocalBuf != NULL) {
	    if (*LocalBuf == '\n') {

	      OutByte ('\r');

	    }
	    OutByte (*LocalBuf);
	}
	if(LocalBuf != NULL) {
		LocalBuf -= i;
	}
  }

#ifdef CONFIG_USE_AMP
    SpinUnlock() ;
#endif
  return (nbytes);
#else
  (void)fd;
  (void)buf;
  (void)nbytes;
  return 0;
#endif
#endif
}
#endif

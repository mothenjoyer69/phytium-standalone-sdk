
#include "sdkconfig.h"

#ifdef CONFIG_TARGET_ARMV8_AARCH64
// ------------------------------------------------------------
  .global GetAffinity
  //uint32_t GetAffinity(void);
  .type GetAffinity, @function
GetAffinity:
  MRS      x0, MPIDR_EL1
  UBFX     x1, x0, #32, #8
  BFI      w0, w1, #24, #8
  RET

#else

.globl GetAffinity
GetAffinity:
    mrc     p15, #0, r0, c0, c0, #5         @ read multiprocessor affinity register
    bx      lr

#endif
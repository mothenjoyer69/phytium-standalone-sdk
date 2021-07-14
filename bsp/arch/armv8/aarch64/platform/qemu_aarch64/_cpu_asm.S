
// ------------------------------------------------------------
  .global GetAffinity
  //uint32_t GetAffinity(void);
  .type GetAffinity, @function
GetAffinity:
  MRS      x0, MPIDR_EL1
  UBFX     x1, x0, #32, #8
  BFI      w0, w1, #24, #8
  RET

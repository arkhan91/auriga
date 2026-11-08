#ifndef AURIGA_RVMODEL_MACROS_H
#define AURIGA_RVMODEL_MACROS_H

#define RVMODEL_DATA_SECTION \
  .pushsection .tohost,"aw",@progbits; \
  .balign 4; .global tohost; tohost: .word 0; \
  .popsection;

#define RVMODEL_HALT_PASS \
  li x1, 1; \
  la t0, tohost; \
  sw x1, 0(t0); \
1: j 1b;

#define RVMODEL_HALT_FAIL \
  li x1, 3; \
  la t0, tohost; \
  sw x1, 0(t0); \
1: j 1b;

#define RVMODEL_IO_INIT(_R1, _R2, _R3)
#define RVMODEL_IO_WRITE_STR(_R1, _R2, _R3, _STR_PTR)

#endif

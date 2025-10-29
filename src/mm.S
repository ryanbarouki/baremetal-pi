.globl memzero
memzero:
  // x0: u64 base address
  // x1: u32 size
  str xzr, [x0], #8 // put 0 in address at x0 and add 8 (64 bits) to x0 after
  subs x1, x1, #8
  b.gt memzero
  ret

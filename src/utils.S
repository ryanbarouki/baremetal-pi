// Straight up assembly written functions that are callable from C
// (see include/utils.h)
// because they follow the appropriate calling convention

.globl delay
delay:
  subs x0, x0, #1 // subs is a sub that also sets the cpsr register
  bne delay // can look at the cpsr reg
  ret

.globl put32
put32:
  // address will be in x0 and value in w1
  // as per the calling convention
  str w1, [x0]
  ret

.globl get32
get32:
  // put return value in w0
  ldr w0, [x0]
  ret

.globl get_el 
get_el:
  mrs x0, CurrentEL
  lsr x0, x0, #2
  ret

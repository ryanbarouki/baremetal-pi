.globl _start
_start:
  ldr w0, kernel_entry32
  br x0

.ltorg
.org 0xf0 // .org directive used to put objects in specific locations in memory
// The firmware needs this lol
.globl stub_magic
stub_magic:
  .word 0x5afe570b // "safestub"? haha

.org 0xf4
.globl stub_version
stub_version:
  .word 0

.org 0xfc
.globl kernel_entry32
// start right at the top of the image
kernel_entry32:
  .word 0x0


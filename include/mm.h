#pragma once

// Memory management stuff
// Actually taken from the linux source code!
#define PAGE_SHIFT 12
#define TABLE_SHIFT 9
#define SECTION_SHIFT (PAGE_SHIFT + TABLE_SHIFT)
#define PAGE_SIZE (1 << PAGE_SHIFT) // 2^12 = 4096 bytes ~ 4 Kb
#define SECTION_SIZE (1 << SECTION_SHIFT) // 2^21 = 2,097,152 bytes ~ 2 Mb

#define LOW_MEMORY (2 * SECTION_SIZE) // 4194304 (0x400000) 

// We need to include this in some assembly files so we guard against
// including C-like declarations in there
#ifndef __ASSEMBLER__

// see src/mm.S for assembly implementation
void memzero(unsigned long src, unsigned int n);

#endif

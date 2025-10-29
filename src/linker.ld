SECTIONS
{
    /* This linker script lays out the memory sections of our kernel */
	.text.boot : { *(.text.boot) } /* put the .text.boot section right at the top of kernel8.img */
	.text : { *(.text) } 
	.rodata : { *(.rodata) } /* read only data section */
	.data : { *(.data) }
	. = ALIGN(0x8); /* aligned on 8bits */
	bss_begin = .; 
	.bss : { *(.bss*) } /* More info on this section: https://en.wikipedia.org/wiki/.bss */
	bss_end = .;        /* Used for static variables in C/C++ for example */
}

#include <asm.h>
#include <kernel_call.inc>

	.set	noreorder
	.text
	.globl	format
format:
	KERNEL_JUMP(0xb0, 65)

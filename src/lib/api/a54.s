#include <asm.h>
#include <kernel_call.inc>

	.set	noreorder
	.text
	.globl	close
close:
	KERNEL_JUMP(0xb0, 54)

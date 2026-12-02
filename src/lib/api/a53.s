#include <asm.h>
#include <kernel_call.inc>

	.set	noreorder
	.text
	.globl	write
write:
	KERNEL_JUMP(0xb0, 53)

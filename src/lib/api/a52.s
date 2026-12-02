#include <asm.h>
#include <kernel_call.inc>

	.set	noreorder
	.text
	.globl	read
read:
	KERNEL_JUMP(0xb0, 52)

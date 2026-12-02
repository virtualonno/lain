#include <asm.h>
#include <kernel_call.inc>

	.set	noreorder
	.text
	.globl	StartPAD2
StartPAD2:
	KERNEL_JUMP(0xb0, 19)

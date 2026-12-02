#include <asm.h>
#include <kernel_call.inc>

	.set	noreorder
	.text
	.globl	ChangeClearPAD
ChangeClearPAD:
	KERNEL_JUMP(0xb0, 91)

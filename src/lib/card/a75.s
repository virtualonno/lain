#include <asm.h>
#include <kernel_call.inc>

	.set	noreorder
	.text
	.globl	StartCARD2
StartCARD2:
	KERNEL_JUMP(0xb0, 75)

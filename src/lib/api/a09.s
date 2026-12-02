#include <asm.h>
#include <kernel_call.inc>

	.set	noreorder
	.text
	.globl	CloseEvent
CloseEvent:
	KERNEL_JUMP(0xb0, 9)

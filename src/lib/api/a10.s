#include <asm.h>
#include <kernel_call.inc>

	.set	noreorder
	.text
	.globl	WaitEvent
WaitEvent:
	KERNEL_JUMP(0xb0, 10)

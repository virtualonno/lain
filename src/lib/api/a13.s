#include <asm.h>
#include <kernel_call.inc>

	.set	noreorder
	.text
	.globl	DisableEvent
DisableEvent:
	KERNEL_JUMP(0xb0, 13)

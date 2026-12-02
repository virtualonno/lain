#include <asm.h>
#include <kernel_call.inc>

	.set	noreorder
	.text
	.globl	DeliverEvent
DeliverEvent:
	KERNEL_JUMP(0xb0, 7)

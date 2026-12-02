#include <asm.h>
#include <kernel_call.inc>

	.set	noreorder
	.text
	.globl	TestEvent
TestEvent:
	KERNEL_JUMP(0xb0, 11)
